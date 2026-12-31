// Tests for the two import parsers: subscription documents and links (SubscriptionParser), and VPN config files (vpnFileImport).
// Built only with -DREBCONNECT_BUILD_TESTS=ON; see CMakeLists.txt.

#include <QtTest>

#include "include/configs/SplitRouting.h"
#include "include/configs/outbounds/custom.h"
#include "include/configs/outbounds/openconnect.h"
#include "include/configs/outbounds/openvpn.h"
#include "include/configs/sub/SubscriptionParser.hpp"
#include "include/configs/sub/vpnFileImport.hpp"
#include "include/database/entities/Profile.h"
#include "include/global/Configs.hpp"
#include "include/ui/profile/JsonFields.h"
#include "include/engine/services/ProfileService.h"

namespace {
    struct Parsed {
        QList<std::shared_ptr<Configs::Profile>> profiles;
        QList<Subscription::ParseReport> reports;

        [[nodiscard]] int failed() const {
            int n = 0;
            for (const auto &r : reports) {
                if (!r.document && !r.imported) n++;
            }
            return n;
        }

        [[nodiscard]] bool documentProblem() const {
            for (const auto &r : reports) {
                if (r.document) return true;
            }
            return false;
        }
    };

    Parsed parseDocument(const QByteArray &body, const QString &fileName = {}) {
        Parsed out;
        Subscription::ParseSink sink;
        sink.profile = [&out](std::shared_ptr<Configs::Profile> p) { out.profiles << p; };
        sink.report = [&out](const Subscription::ParseReport &r) { out.reports << r; };
        Subscription::ParseDocument(body, sink, fileName);
        return out;
    }

    Parsed parseText(const QString &text) {
        Parsed out;
        Subscription::ParseSink sink;
        sink.profile = [&out](std::shared_ptr<Configs::Profile> p) { out.profiles << p; };
        sink.report = [&out](const Subscription::ParseReport &r) { out.reports << r; };
        // As for text the user pasted.
        sink.offerAddresses = true;
        Subscription::ParseDocument(text.toUtf8(), sink);
        return out;
    }

    QString outboundType(const std::shared_ptr<Configs::Profile> &p) {
        return p->type;
    }
}

class ParserTests : public QObject {
    Q_OBJECT

    // The parsers read a few settings (such as the Xray VLESS preference), so they need a database; this one lives in a temp folder.
    QTemporaryDir dataDir;

private slots:
    void initTestCase() {
        QVERIFY(dataDir.isValid());
        Configs::initDB(dataDir.filePath(QStringLiteral("test.db")).toStdString());
        QVERIFY(Configs::dataManager != nullptr);
    }

    void json_convertOutboundInPlace() {
        for (const bool xray : {false, true}) {
            auto profile = Configs::ProfilesRepo::NewProfile(xray ? "xrayvless" : "vless");
            profile->outbound->name = profile->name = "Original";
            profile->outbound->SetAddress("example.org");
            profile->outbound->SetPort(443);
            const auto uuid = QStringLiteral("12345678-1234-1234-1234-123456789abc");
            if (xray) {
                profile->XrayVLESS()->uuid = uuid;
                profile->XrayVLESS()->encryption = "none";
            } else {
                profile->VLESS()->uuid = uuid;
            }
            profile->SetLatency(123, 456);
            profile->traffic_downlink = 789;
            const int gid = Configs::dataManager->settingsRepo->current_group;
            const auto repo = Configs::dataManager->profilesRepo.get();
            QVERIFY(repo->AddProfile(profile, gid));
            const int id = profile->id;
            const auto generated = JsonFields::build(*profile);
            QVERIFY2(generated.error.isEmpty(), qPrintable(generated.error));
            QCOMPARE(generated.object.value(xray ? "protocol" : "type").toString(), QStringLiteral("vless"));
            QVERIFY(!generated.object.contains("outbounds"));
            auto object = generated.object;
            object["extension"] = true;
            const auto draft = JsonFields::customDraft(*profile, object);
            QVERIFY(!profile->Custom());
            QVERIFY(!Engine::ProfileService::Commit(draft));
            const auto saved = repo->GetProfile(id);
            QVERIFY(saved && saved->Custom());
            QCOMPARE(saved->Custom()->type, QString(xray ? Configs::Custom::CustomXrayOutbound : Configs::Custom::CustomOutbound));
            QCOMPARE(QJsonDocument::fromJson(saved->Custom()->config.toUtf8()).object(), object);
            QCOMPARE(saved->name, QStringLiteral("Original"));
            QCOMPARE(saved->gid, gid);
            QCOMPARE(saved->latency, 123);
            QCOMPARE(saved->latency_at, 456);
            QCOMPARE(saved->traffic_downlink, 789);
        }
        for (const auto &type : {"chain", "autoselector", "extracore", "custom"}) QVERIFY(!JsonFields::canBuild(type));
    }

    void json_nativeXrayEditorPreservesNestedPeers() {
        const auto text = QByteArray(R"({
            "protocol":"vless","tag":"proxy","settings":{"vnext":[
                {"address":"example.org","port":443,"users":[{"id":"first","extra":false},{"id":"second"}]},
                {"address":"other.example","port":80}
            ]},"streamSettings":{"network":"tcp","security":"tls","tlsSettings":{"serverName":"a.org","extra":1}}
        })");
        const auto item = QJsonDocument::fromJson(text).object();
        auto profile = JsonFields::draft(item, true);
        QVERIFY(profile && profile->type == "xrayvless");
        const auto before = JsonFields::snapshot(*profile, item);
        profile->outbound->name = "New name";
        profile->outbound->SetPort(8443);
        profile->XrayVLESS()->uuid = "changed";
        profile->XrayVLESS()->streamSetting->TLS->serverName = "b.org";
        const auto after = JsonFields::snapshot(*profile, item);
        const auto expected = QByteArray(text).replace("443", "8443").replace("first", "changed").replace("a.org", "b.org");
        QCOMPARE(JsonFields::patch(item, before, after).toObject(), QJsonDocument::fromJson(expected).object());
    }

    void json_nativeSingBoxEditorPreservesExtensions() {
        const auto text = QByteArray(R"({"type":"vless","server":"example.org","server_port":80,
            "uuid":"one","tls":{"enabled":true,"server_name":"a.org","extra":true},"custom":[1,null]})");
        const auto item = QJsonDocument::fromJson(text).object();
        auto profile = JsonFields::draft(item, false);
        QVERIFY(profile && profile->type == "vless");
        const auto before = JsonFields::snapshot(*profile, item);
        QCOMPARE(JsonFields::patch(item, before, before).toObject(), item);
        profile->outbound->SetAddress("new.example");
        profile->outbound->GetTLS()->server_name = "b.org";
        const auto after = JsonFields::snapshot(*profile, item);
        const auto expected = QByteArray(text).replace("example.org", "new.example").replace("a.org", "b.org");
        QCOMPARE(JsonFields::patch(item, before, after).toObject(), QJsonDocument::fromJson(expected).object());
        QVERIFY(!JsonFields::draft({{"type", "unsupported"}}, false));
    }

    void json_fullXrayDisplaysProxyInsteadOfListener() {
        const auto result = parseDocument(R"([{
            "inbounds":[{"listen":"127.0.0.1","port":1080,"protocol":"socks"}],
            "outbounds":[{"protocol":"freedom"},{"protocol":"vless","settings":{
                "vnext":[{"address":"192.0.2.1","port":443,"users":[{"id":"12345678-1234-1234-1234-123456789abc"}]}]
            }}]
        }])");
        QCOMPARE(result.profiles.size(), 1);
        QCOMPARE(result.profiles.first()->outbound->DisplayAddress(), QStringLiteral("192.0.2.1:443"));
    }

    void json_customAddresses() {
        Configs::Custom profile;
        profile.type = Configs::Custom::CustomXrayFullConfig;
        profile.config = R"({"outbounds":[{"protocol":"trojan","settings":{"servers":[{"address":"2001:db8::1","port":"8443"}]}}]})";
        QCOMPARE(profile.DisplayAddress(), QStringLiteral("[2001:db8::1]:8443"));
        profile.config = R"({"outbounds":[{"protocol":"vless","settings":{"address":"example.org","port":443}}]})";
        QCOMPARE(profile.DisplayAddress(), QStringLiteral("example.org:443"));
        profile.config = R"({"outbounds":[{"protocol":"blackhole"}]})";
        QVERIFY(profile.DisplayAddress().isEmpty());

        profile.type = Configs::Custom::CustomFullConfig;
        profile.config = R"({"route":{"final":"pick"},"outbounds":[
            {"type":"socks","tag":"a","server":"192.0.2.2","server_port":1080},
            {"type":"selector","tag":"pick","outbounds":["a","b"],"default":"b"},
            {"type":"trojan","tag":"b","server":"example.net","server_port":443}
        ]})";
        QCOMPARE(profile.DisplayAddress(), QStringLiteral("example.net:443"));
    }

    // ---- vpnFileImport: OpenVPN --------------------------------------------------------------------------------------

    void ovpn_minimalClient() {
        const QString body = QStringLiteral(
            "client\n"
            "dev tun\n"
            "proto udp\n"
            "remote vpn.example.com 1194\n"
            "cipher AES-256-CBC\n"
            "<ca>\n-----BEGIN CERTIFICATE-----\nMIIBfake\n-----END CERTIFICATE-----\n</ca>\n");
        Configs::openvpn out;
        QStringList problems;
        QVERIFY2(Configs::ParseOvpnConfig(body, out, &problems), qPrintable(problems.join('\n')));
        QCOMPARE(out.server, QStringLiteral("vpn.example.com"));
        QCOMPARE(out.server_port, 1194);
        QVERIFY(!out.tls->certificate.isEmpty());
    }

    void ovpn_emptyIsRejected() {
        Configs::openvpn out;
        QStringList problems;
        QVERIFY(!Configs::ParseOvpnConfig(QString(), out, &problems));
        QVERIFY(!problems.isEmpty());
    }

    void ovpn_withoutRemoteIsRejected() {
        Configs::openvpn out;
        QStringList problems;
        QVERIFY(!Configs::ParseOvpnConfig(QStringLiteral("client\ndev tun\nproto udp\n"), out, &problems));
        QVERIFY(!problems.isEmpty());
    }

    void ovpn_serverConfigIsRejected() {
        Configs::openvpn out;
        QStringList problems;
        const QString body = QStringLiteral("mode server\nport 1194\nproto udp\ndev tun\nserver 10.8.0.0 255.255.255.0\n");
        QVERIFY(!Configs::ParseOvpnConfig(body, out, &problems));
        QVERIFY(!problems.isEmpty());
    }

    void ovpn_tapIsRejected() {
        Configs::openvpn out;
        QStringList problems;
        const QString body = QStringLiteral("client\ndev tap\nproto udp\nremote vpn.example.com 1194\n");
        QVERIFY(!Configs::ParseOvpnConfig(body, out, &problems));
        QVERIFY(!problems.isEmpty());
    }

    void ovpn_unknownDirectiveIsNotFatal() {
        Configs::openvpn out;
        QStringList problems;
        const QString body = QStringLiteral("client\ndev tun\nproto tcp\nremote vpn.example.com 443\nthis-is-not-a-directive 1\n");
        QVERIFY(Configs::ParseOvpnConfig(body, out, &problems));
        QCOMPARE(out.server_port, 443);
        QVERIFY(!problems.isEmpty());
    }

    void ovpn_credentialsFileIsNotRead() {
        Configs::openvpn out;
        QStringList problems;
        const QString body = QStringLiteral("client\ndev tun\nremote vpn.example.com 1194\nauth-user-pass /etc/openvpn/pass.txt\n");
        QVERIFY(Configs::ParseOvpnConfig(body, out, &problems));
        QVERIFY(out.username.isEmpty());
        QVERIFY(out.password.isEmpty());
    }

    // ---- vpnFileImport: OpenConnect / AnyConnect -----------------------------------------------------------------------

    void anyconnect_twoHosts() {
        const QString xml = QStringLiteral(
            "<?xml version=\"1.0\"?>\n"
            "<AnyConnectProfile><ServerList>"
            "<HostEntry><HostName>Office</HostName><HostAddress>vpn.example.com</HostAddress></HostEntry>"
            "<HostEntry><HostName>Lab</HostName><HostAddress>lab.example.com</HostAddress><UserGroup>staff</UserGroup></HostEntry>"
            "</ServerList></AnyConnectProfile>");
        QList<std::shared_ptr<Configs::openconnect>> hosts;
        QStringList problems;
        QVERIFY2(Configs::ParseAnyConnectXml(xml, hosts, &problems), qPrintable(problems.join('\n')));
        QCOMPARE(hosts.size(), 2);
        QCOMPARE(hosts[0]->name, QStringLiteral("Office"));
        QCOMPARE(hosts[0]->server, QStringLiteral("vpn.example.com"));
        QCOMPARE(hosts[1]->name, QStringLiteral("Lab"));
        QCOMPARE(hosts[1]->server_path, QStringLiteral("staff"));
    }

    void anyconnect_dtdIsRefused() {
        const QString xml = QStringLiteral(
            "<?xml version=\"1.0\"?>\n"
            "<!DOCTYPE AnyConnectProfile [<!ENTITY x \"boom\">]>\n"
            "<AnyConnectProfile><ServerList><HostEntry><HostName>&x;</HostName><HostAddress>vpn.example.com</HostAddress>"
            "</HostEntry></ServerList></AnyConnectProfile>");
        QList<std::shared_ptr<Configs::openconnect>> hosts;
        QStringList problems;
        QVERIFY(!Configs::ParseAnyConnectXml(xml, hosts, &problems));
        QVERIFY(hosts.isEmpty());
        QVERIFY(!problems.isEmpty());
    }

    void anyconnect_malformedXml() {
        QList<std::shared_ptr<Configs::openconnect>> hosts;
        QStringList problems;
        QVERIFY(!Configs::ParseAnyConnectXml(QStringLiteral("<AnyConnectProfile><ServerList><HostEntry>"), hosts, &problems));
        QVERIFY(hosts.isEmpty());
    }

    void anyconnect_ipsecHostIsSkipped() {
        const QString xml = QStringLiteral(
            "<AnyConnectProfile><ServerList>"
            "<HostEntry><HostName>Sec</HostName><HostAddress>ipsec.example.com</HostAddress><PrimaryProtocol>IPsec</PrimaryProtocol></HostEntry>"
            "<HostEntry><HostName>Ssl</HostName><HostAddress>ssl.example.com</HostAddress></HostEntry>"
            "</ServerList></AnyConnectProfile>");
        QList<std::shared_ptr<Configs::openconnect>> hosts;
        QStringList problems;
        QVERIFY(Configs::ParseAnyConnectXml(xml, hosts, &problems));
        QCOMPARE(hosts.size(), 1);
        QCOMPARE(hosts[0]->server, QStringLiteral("ssl.example.com"));
        QVERIFY(!problems.isEmpty());
    }

    void openconnect_configFile() {
        Configs::openconnect out;
        QStringList problems;
        const QString body = QStringLiteral("protocol=gp\nserver=vpn.example.com\nuser=alice\n");
        QVERIFY2(Configs::ParseOpenConnectProfile(body, out, &problems), qPrintable(problems.join('\n')));
        QCOMPARE(out.server, QStringLiteral("vpn.example.com"));
        QCOMPARE(out.username, QStringLiteral("alice"));
        QCOMPARE(out.flavor, QStringLiteral("gp"));
    }

    void openconnect_commandLine() {
        Configs::openconnect out;
        QStringList problems;
        const QString body = QStringLiteral("openconnect --protocol=nc --user=bob https://vpn.example.com:8443/realm\n");
        QVERIFY2(Configs::ParseOpenConnectProfile(body, out, &problems), qPrintable(problems.join('\n')));
        QCOMPARE(out.server, QStringLiteral("vpn.example.com"));
        QCOMPARE(out.server_port, 8443);
        QCOMPARE(out.username, QStringLiteral("bob"));
    }

    void openconnect_emptyIsRejected() {
        Configs::openconnect out;
        QStringList problems;
        QVERIFY(!Configs::ParseOpenConnectProfile(QStringLiteral("  \n"), out, &problems));
        QVERIFY(!problems.isEmpty());
    }

    void openconnect_withoutServerIsRejected() {
        Configs::openconnect out;
        QStringList problems;
        QVERIFY(!Configs::ParseOpenConnectProfile(QStringLiteral("protocol=gp\nuser=alice\n"), out, &problems));
        QVERIFY(!problems.isEmpty());
    }

    // ---- SubscriptionParser: links -----------------------------------------------------------------------------------

    void links_vlessWithTls() {
        const auto parsed = parseText(QStringLiteral(
            "vless://11111111-2222-3333-4444-555555555555@example.com:443?security=tls&sni=example.com&type=ws&path=%2Fws#My%20Node"));
        QCOMPARE(parsed.profiles.size(), 1);
        QVERIFY(parsed.profiles[0]->outbound != nullptr);
        QCOMPARE(parsed.profiles[0]->outbound->server, QStringLiteral("example.com"));
        QCOMPARE(parsed.profiles[0]->outbound->server_port, 443);
        QCOMPARE(parsed.profiles[0]->outbound->name, QStringLiteral("My Node"));
    }

    void links_shadowsocksSip002() {
        // method:password = aes-256-gcm:secret
        const auto parsed = parseText(QStringLiteral("ss://YWVzLTI1Ni1nY206c2VjcmV0@ss.example.com:8388#SS"));
        QCOMPARE(parsed.profiles.size(), 1);
        QCOMPARE(parsed.profiles[0]->outbound->server, QStringLiteral("ss.example.com"));
        QCOMPARE(parsed.profiles[0]->outbound->server_port, 8388);
    }

    void links_trojan() {
        const auto parsed = parseText(QStringLiteral("trojan://password@trojan.example.com:443?sni=trojan.example.com#T"));
        QCOMPARE(parsed.profiles.size(), 1);
        QCOMPARE(parsed.profiles[0]->outbound->server, QStringLiteral("trojan.example.com"));
    }

    void links_oneProfilePerLineInOrder() {
        const auto parsed = parseText(QStringLiteral(
            "trojan://p@a.example.com:443#A\n"
            "trojan://p@b.example.com:443#B\n"
            "trojan://p@c.example.com:443#C\n"));
        QCOMPARE(parsed.profiles.size(), 3);
        QCOMPARE(parsed.profiles[0]->outbound->server, QStringLiteral("a.example.com"));
        QCOMPARE(parsed.profiles[1]->outbound->server, QStringLiteral("b.example.com"));
        QCOMPARE(parsed.profiles[2]->outbound->server, QStringLiteral("c.example.com"));
    }

    void links_garbageProducesNoProfile() {
        const auto parsed = parseText(QStringLiteral("this is not a link at all"));
        QVERIFY(parsed.profiles.isEmpty());
    }

    void links_reportNeverCarriesTheRawLink() {
        const QString secret = QStringLiteral("SuperSecretPassword123");
        const auto parsed = parseText(QStringLiteral("vless://%1@:0?security=bogus#broken").arg(secret));
        for (const auto &r : parsed.reports) {
            QVERIFY2(!r.source.contains(secret), "a report's source must never hold the raw link");
        }
    }

    // ---- SubscriptionParser: documents ---------------------------------------------------------------------------------

    void document_base64Body() {
        const QByteArray plain =
            "trojan://p@a.example.com:443#A\n"
            "trojan://p@b.example.com:443#B\n";
        const auto parsed = parseDocument(plain.toBase64());
        QCOMPARE(parsed.profiles.size(), 2);
    }

    void document_plainBody() {
        const auto parsed = parseDocument(QByteArray("trojan://p@a.example.com:443#A\n"));
        QCOMPARE(parsed.profiles.size(), 1);
    }

    void document_emptyBody() {
        const auto parsed = parseDocument(QByteArray());
        QVERIFY(parsed.profiles.isEmpty());
    }

    void document_wireguardConfig() {
        const QByteArray conf =
            "[Interface]\n"
            "PrivateKey = YEocP0Zl0t2QZ7ryaPaq7N7Lf2HYy4Z5r1uXn3Ow2Gs=\n"
            "Address = 10.0.0.2/32\n"
            "[Peer]\n"
            "PublicKey = xTIBA5rboUvnH4htodjb6e697QjLERt1NAB4mZqp8Dg=\n"
            "Endpoint = wg.example.com:51820\n"
            "AllowedIPs = 0.0.0.0/0\n";
        const auto parsed = parseDocument(conf, QStringLiteral("home.conf"));
        QCOMPARE(parsed.profiles.size(), 1);
        QCOMPARE(parsed.profiles[0]->outbound->server, QStringLiteral("wg.example.com"));
        QCOMPARE(parsed.profiles[0]->outbound->server_port, 51820);
    }

    void document_wireguardWithoutPeerKeyIsRefused() {
        const QByteArray conf =
            "[Interface]\n"
            "PrivateKey = YEocP0Zl0t2QZ7ryaPaq7N7Lf2HYy4Z5r1uXn3Ow2Gs=\n"
            "Address = 10.0.0.2/32\n"
            "[Peer]\n"
            "Endpoint = wg.example.com:51820\n";
        const auto parsed = parseDocument(conf, QStringLiteral("broken.conf"));
        QVERIFY(parsed.profiles.isEmpty());
        QVERIFY(!parsed.reports.isEmpty());
    }

    void document_openvpnFileBecomesOneProfile() {
        const QByteArray ovpn =
            "client\ndev tun\nproto udp\nremote vpn.example.com 1194\n"
            "<ca>\n-----BEGIN CERTIFICATE-----\nMIIBfake\n-----END CERTIFICATE-----\n</ca>\n";
        const auto parsed = parseDocument(ovpn, QStringLiteral("work.ovpn"));
        QCOMPARE(parsed.profiles.size(), 1);
        QCOMPARE(parsed.profiles[0]->outbound->server, QStringLiteral("vpn.example.com"));
    }

    void document_singBoxOutbounds() {
        const QByteArray json = R"({"outbounds":[{"type":"socks","tag":"s","server":"socks.example.com","server_port":1080}]})";
        const auto parsed = parseDocument(json);
        QCOMPARE(parsed.profiles.size(), 1);
        QCOMPARE(parsed.profiles[0]->outbound->server, QStringLiteral("socks.example.com"));
        QCOMPARE(parsed.profiles[0]->outbound->server_port, 1080);
    }

    void document_brokenJsonIsReportedNotCrashed() {
        const auto parsed = parseDocument(QByteArray("{\"outbounds\": [ {\"type\": "));
        QVERIFY(parsed.profiles.isEmpty());
        QVERIFY(parsed.documentProblem());
    }

    void document_clashProxies() {
        const QByteArray yaml =
            "proxies:\n"
            "  - name: hk\n"
            "    type: ss\n"
            "    server: hk.example.com\n"
            "    port: 8388\n"
            "    cipher: aes-256-gcm\n"
            "    password: secret\n"
            "  - name: jp\n"
            "    type: trojan\n"
            "    server: jp.example.com\n"
            "    port: 443\n"
            "    password: secret\n";
        const auto parsed = parseDocument(yaml);
        QCOMPARE(parsed.profiles.size(), 2);
        QCOMPARE(parsed.profiles[0]->outbound->server, QStringLiteral("hk.example.com"));
        QCOMPARE(parsed.profiles[1]->outbound->server, QStringLiteral("jp.example.com"));
    }

    void document_clashWithoutProxiesIsADocumentProblem() {
        const auto parsed = parseDocument(QByteArray("mixed-port: 7890\nmode: rule\nproxies: []\n"));
        QVERIFY(parsed.profiles.isEmpty());
        QVERIFY(parsed.documentProblem());
    }

    void document_clashProviderIsLinkedNotFetched() {
        const QByteArray yaml =
            "proxy-providers:\n"
            "  p1:\n"
            "    type: http\n"
            "    url: https://provider.example.com/sub\n"
            "    interval: 3600\n";
        const auto parsed = parseDocument(yaml);
        QVERIFY(parsed.profiles.isEmpty());
        bool linked = false;
        for (const auto &r : parsed.reports) {
            for (const auto &s : r.subscriptions) {
                if (s.url == QStringLiteral("https://provider.example.com/sub")) linked = true;
            }
        }
        QVERIFY(linked);
    }

    // ---- SubscriptionParser: wrapper links ---------------------------------------------------------------------------

    void unwrap_plainUrlIsNotAWrapper() {
        QVERIFY(Subscription::UnwrapSubscriptionLink(QStringLiteral("https://example.com/sub")).none());
    }

    void unwrap_singBoxImportRemoteProfile() {
        const auto w = Subscription::UnwrapSubscriptionLink(
            QStringLiteral("sing-box://import-remote-profile?url=https%3A%2F%2Fexample.com%2Fsub#My%20Sub"));
        QCOMPARE(w.url, QStringLiteral("https://example.com/sub"));
        QCOMPARE(w.name, QStringLiteral("My Sub"));
    }

    void unwrap_installConfig() {
        const auto w = Subscription::UnwrapSubscriptionLink(QStringLiteral("clash://install-config?url=https%3A%2F%2Fexample.com%2Fc"));
        QCOMPARE(w.url, QStringLiteral("https://example.com/c"));
    }

    void unwrap_nonHttpUrlIsRefused() {
        const auto w = Subscription::UnwrapSubscriptionLink(QStringLiteral("clash://install-config?url=file%3A%2F%2F%2Fetc%2Fpasswd"));
        QVERIFY(w.url.isEmpty());
        QVERIFY(!w.refusal.isEmpty());
    }

    void shippedRoutingLink_absentInAPlainList() {
        QVERIFY(Subscription::ShippedRoutingLink(QByteArray("trojan://p@a.example.com:443#A\n")).isEmpty());
    }

    void split_sitesAreNormalized() {
        using Configs::Split::NormalizeSite;
        QCOMPARE(NormalizeSite("https://www.Example.com:443/a?b"), QStringLiteral("www.example.com"));
        QCOMPARE(NormalizeSite("*.youtube.com"), QStringLiteral("youtube.com"));
        QCOMPARE(NormalizeSite("10.0.0.0/8"), QStringLiteral("10.0.0.0/8"));
        QVERIFY(NormalizeSite("   ").isEmpty());
    }

    void split_rulesRoundTrip() {
        using namespace Configs::Split;
        const QList<Rule> rules{{"a", false, Match::Apps, {"x.exe"}, Path::Block, {}}, {"b", true, Match::Sites, {"c.com"}, Path::Vpn, "Ethernet"}};
        QCOMPARE(Parse(Serialize(rules)), rules);
        QVERIFY(Parse("not json").isEmpty());
    }

    void split_directAdaptersGetOneOutboundEach() {
        using namespace Configs::Split;
        const auto plan = Build({{"a", true, Match::Apps, {"game.exe", "C:/g/x.exe"}, Path::Direct, "Wi-Fi"},
                                 {"b", true, Match::Sites, {"c.com", "1.2.3.4"}, Path::Direct, "Wi-Fi"},
                                 {"off", false, Match::Sites, {"d.com"}, Path::Block, {}}},
                                QJsonArray{}, "proxy");
        QCOMPARE(plan.outbounds.size(), 1);
        QCOMPARE(plan.outbounds[0].toObject()["bind_interface"].toString(), QStringLiteral("Wi-Fi"));
        QCOMPARE(plan.rules.size(), 3);
        QVERIFY(plan.needsProcessLookup);
        QVERIFY(plan.rules[0].toObject().contains("process_name") && !plan.rules[0].toObject().contains("process_path"));
        QVERIFY(plan.rules[1].toObject().contains("process_path"));
        QVERIFY(plan.rules[2].toObject().contains("ip_cidr") && plan.rules[2].toObject().contains("domain_suffix"));
    }

    void split_addMovesValuesBetweenCards() {
        using namespace Configs::Split;
        QList<Rule> rules{{"old", true, Match::Sites, {"a.com"}, Path::Block, {}}, {"keep", true, Match::Sites, {"b.com"}, Path::Vpn, {}}};
        QCOMPARE(Add(rules, {Match::Sites, {"https://A.com/x", "c.com"}, 1, {}, Path::Direct, {}}), 0);
        QCOMPARE(rules.size(), 1);
        QCOMPARE(rules[0].values, (QStringList{"b.com", "a.com", "c.com"}));
        QCOMPARE(Add(rules, {Match::Apps, {"x.exe", "y.exe"}, -1, {}, Path::Direct, "Wi-Fi"}), 1);
        QCOMPARE(rules[1].name, QStringLiteral("x.exe +1"));
        QCOMPARE(Add(rules, {Match::Sites, {"  "}, -1, {}, Path::Direct, {}}), -1);
    }

    void split_namesAreShortened() {
        using namespace Configs::Split;
        QCOMPARE(BaseDomain("api.GitHub.com"), QStringLiteral("github.com"));
        QCOMPARE(BaseDomain("news.bbc.co.uk"), QStringLiteral("bbc.co.uk"));
        QCOMPARE(BaseDomain("10.1.2.3"), QStringLiteral("10.1.2.3"));
        QCOMPARE(DisplayValue("^/Applications/Google Chrome\\.app/"), QStringLiteral("Google Chrome.app"));
    }

    void split_balanceSharesDirectAndProxy() {
        using namespace Configs::Split;
        QJsonArray outbounds{QJsonObject{{"tag", "proxy"}, {"type", "vmess"}, {"server", "a.com"}},
                             QJsonObject{{"tag", "direct"}, {"type", "direct"}}};
        QJsonArray rules{QJsonObject{{"ip_is_private", true}, {"action", "route"}, {"outbound", "direct"}},
                         QJsonObject{{"domain", "b.ir"}, {"action", "route"}, {"outbound", "direct"}}};
        QString final = "proxy";
        QStringList warnings;
        Spread({"Wi-Fi", "Ethernet"}, {"Wi-Fi", "Ethernet"}, "proxy", outbounds, rules, final, warnings);
        QCOMPARE(final, QStringLiteral("balance-vpn"));
        QCOMPARE(rules[0].toObject()["outbound"].toString(), QStringLiteral("direct"));
        QCOMPARE(rules[1].toObject()["outbound"].toString(), QStringLiteral("balance-direct"));
        QCOMPARE(outbounds.size(), 2 + 2 + 2 + 2);
        QVERIFY(warnings.isEmpty());
        QCOMPARE(TagAdapter("proxy@Wi-Fi"), QStringLiteral("Wi-Fi"));
        QCOMPARE(TagBase("proxy@Wi-Fi"), QStringLiteral("proxy"));

        final = "direct";
        rules = {};
        QJsonArray plain{QJsonObject{{"tag", "proxy"}, {"type", "selector"}, {"outbounds", QJsonArray{"x"}}}};
        Spread({"Wi-Fi", "Ethernet"}, {"Wi-Fi", "Ethernet"}, "proxy", plain, rules, final, warnings);
        QCOMPARE(final, QStringLiteral("balance-direct"));
        QCOMPARE(rules.size(), 1);
        final = "proxy";
        Spread({"Wi-Fi", "Ethernet"}, {"Wi-Fi", "Ethernet"}, "proxy", plain, rules, final, warnings);
        QCOMPARE(final, QStringLiteral("proxy"));
        QCOMPARE(warnings.size(), 1);
    }

    void split_oneProgramCanSendTwoAddressesTwoWays() {
        using namespace Configs::Split;
        QList<Rule> rules;
        const QStringList game{QStringLiteral("game.exe")};
        QCOMPARE(Put(rules, Match::Sites, "1.2.3.4", Path::Direct, "Ethernet", game), 0);
        QCOMPARE(Put(rules, Match::Sites, "5.6.7.8", Path::Direct, "Wi-Fi", game), 0);
        QCOMPARE(rules.size(), 2);
        QCOMPARE(rules[0].name, QString("game"));
        QCOMPARE(MatchCard(rules, "game.exe", {}, "1.2.3.4"), 1);
        QCOMPARE(MatchCard(rules, "game.exe", {}, "5.6.7.8"), 0);
        QCOMPARE(MatchCard(rules, "browser.exe", {}, "1.2.3.4"), -1);
        QCOMPARE(Parse(Serialize(rules)), rules);
        const auto plan = Build(rules, {}, "proxy");
        QCOMPARE(plan.rules.size(), 2);
        QVERIFY(plan.needsProcessLookup);
        const auto first = plan.rules[1].toObject();
        QCOMPARE(first.value("process_name").toArray(), (QJsonArray{"game.exe"}));
        QCOMPARE(first.value("ip_cidr").toArray(), (QJsonArray{"1.2.3.4"}));
        QCOMPARE(first.value("outbound").toString(), QString("direct@Ethernet"));
        // Everyone else's card for the same address is left alone.
        QCOMPARE(Put(rules, Match::Sites, "1.2.3.4", Path::Block, {}), 0);
        QCOMPARE(rules.size(), 3);
    }

    void split_goingBackToTheUsualWayLeavesNoRule() {
        using namespace Configs::Split;
        QList<Rule> rules;
        const QStringList app{QStringLiteral("firefox.exe")};
        Put(rules, Match::Sites, "a.com", Path::Block, {}, app);
        QVERIFY(Unroute(rules, Match::Sites, "a.com", Path::Vpn, app));
        QVERIFY(rules.isEmpty());
        QVERIFY(!Unroute(rules, Match::Sites, "a.com", Path::Vpn, app));
    }

    void split_locationCardsUseTheirOwnOutbound() {
        using namespace Configs::Split;
        const QList<Rule> rules{{"a", true, Match::Sites, {"a.com"}, Path::Vpn, LocationKey(7)},
                                {"b", true, Match::Sites, {"b.com"}, Path::Vpn, LocationKey(9)}};
        QCOMPARE(Locations(rules, QStringLiteral("vpn\t#3\ndirect\tWi-Fi")), (QList<int>{7, 9, 3}));
        const auto plan = Build(rules, {}, "proxy", {{7, "route-0"}});
        QCOMPARE(plan.rules[0].toObject().value("outbound").toString(), QString("route-0"));
        // A location that could not be built stays behind the main VPN and says so.
        QCOMPARE(plan.rules[1].toObject().value("outbound").toString(), QString("proxy"));
        QCOMPARE(plan.warnings.size(), 1);
    }

    void split_oneAdapterPinsWithoutAGroup() {
        using namespace Configs::Split;
        QJsonArray outbounds{QJsonObject{{"tag", "direct"}, {"type", "direct"}}};
        QJsonArray rules;
        QString final = "direct";
        QStringList warnings;
        Spread({"Ethernet"}, {}, "proxy", outbounds, rules, final, warnings);
        QCOMPARE(final, QStringLiteral("direct@Ethernet"));
        QCOMPARE(outbounds.size(), 2);
        QList<Rule> cards;
        QCOMPARE(Put(cards, Match::Apps, "x.exe", Path::Direct, "Ethernet"), 0);
        QCOMPARE(Put(cards, Match::Apps, "y.exe", Path::Direct, "Ethernet"), 0);
        QCOMPARE(Put(cards, Match::Apps, "x.exe", Path::Direct, "Wi-Fi"), 1);
    }

    void split_oneClickRouting() {
        using namespace Configs::Split;
        QList<Rule> rules{{"games", true, Match::Apps, {"g.exe"}, Path::Direct, "Wi-Fi"}};
        QCOMPARE(Route(rules, Match::Sites, "a.com", Path::Block), 0);
        QCOMPARE(rules.size(), 2);
        QCOMPARE(Route(rules, Match::Sites, "b.com", Path::Block), 0);
        QCOMPARE(rules[0].values, (QStringList{"a.com", "b.com"}));
        QCOMPARE(Route(rules, Match::Sites, "a.com", Path::Direct), 0);
        QCOMPARE(rules[0].path, Path::Direct);
        QCOMPARE(Route(rules, Match::Sites, "a.com", Path::Direct), -1);
        QCOMPARE(rules.size(), 2);
        QCOMPARE(Route(rules, Match::Apps, "x.exe", Path::Direct), 2);
    }

    void split_connectionsFindTheirCard() {
        using namespace Configs::Split;
        const QList<Rule> rules{{"off", false, Match::Sites, {"a.com"}, Path::Vpn, {}},
                                {"s", true, Match::Sites, {"a.com", "10.0.0.0/8"}, Path::Vpn, {}},
                                {"p", true, Match::Apps, {"x.exe"}, Path::Direct, {}}};
        QCOMPARE(MatchCard(rules, "y.exe", {}, "api.A.com"), 1);
        QCOMPARE(MatchCard(rules, "y.exe", {}, "10.2.3.4"), 1);
        QCOMPARE(MatchCard(rules, "X.exe", {}, "b.com"), 2);
        QCOMPARE(MatchCard(rules, "y.exe", {}, "nota.com"), -1);
    }

    void split_appKindsGetARuleEach() {
        using namespace Configs::Split;
        const auto plan = Build({{"a", true, Match::Apps, {"firefox", "/usr/bin/curl", "^/Applications/Google Chrome\\.app/"}, Path::Block, {}}},
                                QJsonArray{}, "proxy");
        QCOMPARE(plan.rules.size(), 3);
        QVERIFY(plan.rules[0].toObject().contains("process_name"));
        QVERIFY(plan.rules[1].toObject().contains("process_path"));
        QVERIFY(plan.rules[2].toObject().contains("process_path_regex"));
        for (const auto &rule : plan.rules) QCOMPARE(rule.toObject()["action"].toString(), QStringLiteral("reject"));
    }

    void split_vpnAdapterCopiesTheChain() {
        using namespace Configs::Split;
        const QJsonArray outbounds{QJsonObject{{"tag", "proxy"}, {"type", "vmess"}, {"server", "a.com"}, {"detour", "hop"}},
                                   QJsonObject{{"tag", "hop"}, {"type", "ssh"}, {"server", "b.com"}}};
        const auto plan = Build({{"a", true, Match::Sites, {"c.com"}, Path::Vpn, "Ethernet"}}, outbounds, "proxy");
        QVERIFY(plan.warnings.isEmpty());
        QCOMPARE(plan.outbounds.size(), 2);
        const auto entry = plan.outbounds[0].toObject(), leaf = plan.outbounds[1].toObject();
        QCOMPARE(plan.rules[0].toObject()["outbound"].toString(), entry["tag"].toString());
        QCOMPARE(entry["detour"].toString(), leaf["tag"].toString());
        QCOMPARE(leaf["bind_interface"].toString(), QStringLiteral("Ethernet"));
        QVERIFY(!entry.contains("bind_interface"));
    }

    void split_vpnAdapterWarnsForGroups() {
        using namespace Configs::Split;
        const QJsonArray outbounds{QJsonObject{{"tag", "proxy"}, {"type", "selector"}, {"outbounds", QJsonArray{"x"}}}};
        const auto plan = Build({{"a", true, Match::Sites, {"c.com"}, Path::Vpn, "Ethernet"}}, outbounds, "proxy");
        QCOMPARE(plan.warnings.size(), 1);
        QVERIFY(plan.outbounds.isEmpty());
        QCOMPARE(plan.rules[0].toObject()["outbound"].toString(), QStringLiteral("proxy"));
    }

    void testFailureIsLabelled_data() {
        QTest::addColumn<QString>("error");
        QTest::addColumn<QString>("label");
        QTest::newRow("deadline") << "Get \"https://x\": context deadline exceeded" << "Timeout";
        QTest::newRow("dial timeout") << "dial tcp 1.2.3.4:443: i/o timeout" << "Timeout";
        QTest::newRow("eof") << "Get \"https://x\": EOF" << "EOF";
        QTest::newRow("unexpected eof") << "unexpected EOF" << "EOF";
        QTest::newRow("refused") << "dial tcp 1.2.3.4:443: connect: connection refused" << "Refused";
        QTest::newRow("refused, Windows") << "connectex: No connection could be made because the target machine actively refused it." << "Refused";
        QTest::newRow("reset, Windows") << "wsarecv: An existing connection was forcibly closed by the remote host." << "Reset";
        QTest::newRow("dns") << "lookup example.invalid: no such host" << "DNS";
        QTest::newRow("tls") << "remote error: tls: handshake failure" << "TLS";
        QTest::newRow("other") << "unexpected HTTP response status: 403" << "Failed";
        QTest::newRow("unknown") << "" << "Failed";
    }

    void testFailureIsLabelled() {
        QFETCH(QString, error);
        QFETCH(QString, label);
        QCOMPARE(Configs::Profile::FailureLabelOf(error), label);
    }
};

QTEST_GUILESS_MAIN(ParserTests)
#include "ParserTests.moc"
