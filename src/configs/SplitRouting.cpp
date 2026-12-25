#include "include/configs/SplitRouting.h"

#include <QHash>
#include <QHostAddress>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <QSet>
#include <QUrl>

#include <utility>

namespace Configs::Split {
    namespace {
        constexpr auto splitDirectTag = "direct";

        QString pathName(Path path) {
            return path == Path::Vpn ? QStringLiteral("vpn") : path == Path::Block ? QStringLiteral("block") : QStringLiteral("direct");
        }

        bool isAddressRange(const QString &text) {
            if (!QHostAddress(text).isNull()) return true;
            return text.contains(u'/') && QHostAddress::parseSubnet(text).second >= 0;
        }

        QJsonObject find(const QJsonArray &outbounds, const QString &tag) {
            for (const auto &item : outbounds) {
                if (item.toObject().value("tag").toString() == tag) return item.toObject();
            }
            return {};
        }

        // A second copy of the proxy whose first hop leaves through `adapter`. Empty when the proxy cannot be copied:
        // groups and endpoints share state, and an Xray proxy is only a loopback bridge here.
        QJsonArray pinnedCopy(const QJsonArray &outbounds, const QString &vpnTag, const QString &adapter, const QString &suffix) {
            QJsonArray chain;
            QSet<QString> seen;
            QString tag = vpnTag;
            while (!tag.isEmpty()) {
                if (seen.contains(tag)) return {};
                seen.insert(tag);
                auto hop = find(outbounds, tag);
                if (hop.isEmpty() || hop.contains("outbounds")) return {};
                const auto server = QHostAddress(hop.value("server").toString());
                if (server.isLoopback()) return {};
                const auto detour = hop.value("detour").toString();
                hop["tag"] = tag + suffix;
                if (detour.isEmpty()) {
                    hop["bind_interface"] = adapter;
                } else {
                    hop["detour"] = detour + suffix;
                }
                chain.append(hop);
                tag = detour;
            }
            return chain;
        }
    } // namespace

    QList<Rule> Parse(const QString &json) {
        QList<Rule> rules;
        for (const auto &item : QJsonDocument::fromJson(json.toUtf8()).array()) {
            const auto object = item.toObject();
            Rule rule;
            rule.name = object.value("name").toString();
            rule.enabled = object.value("enabled").toBool(true);
            rule.match = object.value("match").toString() == "apps" ? Match::Apps : Match::Sites;
            for (const auto &value : object.value("values").toArray()) {
                if (const auto text = value.toString().trimmed(); !text.isEmpty()) rule.values << text;
            }
            const auto path = object.value("path").toString();
            rule.path = path == "vpn" ? Path::Vpn : path == "block" ? Path::Block : Path::Direct;
            rule.adapter = object.value("adapter").toString();
            rules << rule;
        }
        return rules;
    }

    QString Serialize(const QList<Rule> &rules) {
        QJsonArray array;
        for (const auto &rule : rules) {
            array.append(QJsonObject{
                {"name", rule.name},
                {"enabled", rule.enabled},
                {"match", rule.match == Match::Apps ? "apps" : "sites"},
                {"values", QJsonArray::fromStringList(rule.values)},
                {"path", pathName(rule.path)},
                {"adapter", rule.adapter},
            });
        }
        return QString::fromUtf8(QJsonDocument(array).toJson(QJsonDocument::Compact));
    }

    QString NormalizeSite(const QString &text) {
        auto value = text.trimmed();
        if (value.isEmpty()) return {};
        if (isAddressRange(value)) return value;
        if (value.startsWith(QLatin1String("*."))) value.remove(0, 2);
        while (value.startsWith(u'.')) value.remove(0, 1);
        const auto url = QUrl::fromUserInput(value);
        const auto host = url.host().toLower();
        if (host.isEmpty() || host.contains(u' ')) return {};
        return host;
    }

    int Add(QList<Rule> &rules, const Addition &addition) {
        QStringList values;
        for (const auto &raw : addition.values) {
            const auto value = addition.match == Match::Sites ? NormalizeSite(raw) : raw.trimmed();
            if (!value.isEmpty() && !values.contains(value, Qt::CaseInsensitive)) values << value;
        }
        if (values.isEmpty()) return -1;

        int card = addition.card >= 0 && addition.card < rules.size() && rules[addition.card].match == addition.match ? addition.card : -1;
        for (int i = int(rules.size()) - 1; i >= 0; --i) {
            if (i == card || rules[i].match != addition.match) continue;
            const auto moved = rules[i].values.removeIf([&](const QString &v) { return values.contains(v, Qt::CaseInsensitive); });
            if (moved > 0 && rules[i].values.isEmpty()) {
                rules.removeAt(i);
                if (card > i) --card;
            }
        }

        if (card < 0) {
            auto name = addition.name.trimmed();
            if (name.isEmpty()) {
                name = DisplayValue(values.first());
                if (values.size() > 1) name += QStringLiteral(" +%1").arg(values.size() - 1);
            }
            rules.append({name, true, addition.match, values, addition.path, addition.adapter});
            return int(rules.size()) - 1;
        }
        for (const auto &value : std::as_const(values)) {
            if (!rules[card].values.contains(value, Qt::CaseInsensitive)) rules[card].values << value;
        }
        return card;
    }

    QString BaseDomain(const QString &host) {
        const auto lower = host.toLower();
        if (!QHostAddress(lower).isNull()) return lower;
        const auto labels = lower.split(u'.', Qt::SkipEmptyParts);
        // "co.uk", "com.au", "ac.ir": a short label before a country code is part of the suffix.
        const qsizetype n = labels.size();
        const qsizetype keep = n > 2 && labels[n - 1].size() == 2 && labels[n - 2].size() <= 3 ? 3 : 2;
        return n <= keep ? lower : QStringList(labels.mid(n - keep)).join(u'.');
    }

    QString DisplayValue(const QString &value) {
        if (!value.startsWith(u'^')) return value;
        auto folder = value.mid(1);
        folder.remove(u'\\');
        while (folder.endsWith(u'/')) folder.chop(1);
        return folder.section(u'/', -1);
    }

    Plan Build(const QList<Rule> &rules, const QJsonArray &outbounds, const QString &vpnTag) {
        Plan plan;
        QHash<QString, QString> directByAdapter;
        QHash<QString, QString> vpnByAdapter;
        for (const auto &rule : rules) {
            if (!rule.enabled || rule.values.isEmpty()) continue;

            // One entry per rule the card turns into.
            QList<QJsonObject> matches;
            if (rule.match == Match::Apps) {
                QJsonArray names, paths, folders;
                for (const auto &value : rule.values) {
                    // The picker's "app folder" choice is a path pattern, anchored at the start.
                    if (value.startsWith(u'^')) folders.append(value);
                    else if (value.contains(u'/') || value.contains(u'\\')) paths.append(value);
                    else names.append(value);
                }
                // Different kinds in one rule would have to match together, so each gets its own.
                if (!names.isEmpty()) matches.append({{"process_name", names}});
                if (!paths.isEmpty()) matches.append({{"process_path", paths}});
                if (!folders.isEmpty()) matches.append({{"process_path_regex", folders}});
                plan.needsProcessLookup = true;
            } else {
                QJsonObject destination;
                QJsonArray suffixes, ranges;
                for (const auto &value : rule.values) {
                    const auto site = NormalizeSite(value);
                    if (site.isEmpty()) continue;
                    if (isAddressRange(site)) ranges.append(site);
                    else suffixes.append(site);
                }
                // Domains and addresses are one destination group in the core: either matches.
                if (!suffixes.isEmpty()) destination["domain_suffix"] = suffixes;
                if (!ranges.isEmpty()) destination["ip_cidr"] = ranges;
                if (destination.isEmpty()) continue;
                matches.append(destination);
            }

            QJsonObject out;
            if (rule.path == Path::Block) {
                out["action"] = "reject";
            } else {
                QString target = rule.path == Path::Vpn ? vpnTag : QString(splitDirectTag);
                if (!rule.adapter.isEmpty()) {
                    if (rule.path == Path::Direct) {
                        auto &tag = directByAdapter[rule.adapter];
                        if (tag.isEmpty()) {
                            tag = QStringLiteral("split-direct-%1").arg(directByAdapter.size());
                            plan.outbounds.append(QJsonObject{{"type", "direct"}, {"tag", tag}, {"bind_interface", rule.adapter}});
                        }
                        target = tag;
                    } else {
                        if (!vpnByAdapter.contains(rule.adapter)) {
                            const auto suffix = QStringLiteral("-split-%1").arg(vpnByAdapter.size() + 1);
                            const auto copy = pinnedCopy(outbounds, vpnTag, rule.adapter, suffix);
                            for (const auto &hop : copy) plan.outbounds.append(hop);
                            vpnByAdapter.insert(rule.adapter, copy.isEmpty() ? QString() : vpnTag + suffix);
                        }
                        if (const auto tag = vpnByAdapter.value(rule.adapter); !tag.isEmpty()) {
                            target = tag;
                        } else {
                            plan.warnings << QObject::tr("Traffic map: \"%1\" uses the VPN, but this kind of profile cannot be tied to one adapter.").arg(rule.name);
                        }
                    }
                }
                out["action"] = "route";
                out["outbound"] = target;
            }

            for (auto match : std::as_const(matches)) {
                for (auto it = out.constBegin(); it != out.constEnd(); ++it) match.insert(it.key(), it.value());
                plan.rules.append(match);
            }
        }
        return plan;
    }
}
