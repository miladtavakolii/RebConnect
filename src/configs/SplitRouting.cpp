#include "include/configs/SplitRouting.h"

#include <QHash>
#include <QHostAddress>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <QRegularExpression>
#include <QSet>
#include <QUrl>

#include <algorithm>
#include <utility>

namespace Configs::Split {
    namespace {
        constexpr auto splitDirectTag = "direct";

        QString directFor(const QString &adapter, QJsonArray &added, const QJsonArray &existing) {
            const auto tag = QStringLiteral("%1@%2").arg(QLatin1String(splitDirectTag), adapter);
            const auto has = [&](const QJsonArray &list) {
                return std::any_of(list.begin(), list.end(), [&](const auto &o) { return o.toObject().value("tag").toString() == tag; });
            };
            if (!has(added) && !has(existing)) added.append(QJsonObject{{"type", "direct"}, {"tag", tag}, {"bind_interface", adapter}});
            return tag;
        }

        // Home networks, loopback and link-local: these belong to whichever adapter reaches them, not to a turn.
        bool isLocalOnly(const QJsonObject &rule) {
            if (rule.value("ip_is_private").toBool()) return true;
            const auto ranges = rule.value("ip_cidr").isString() ? QJsonArray{rule.value("ip_cidr")} : rule.value("ip_cidr").toArray();
            if (ranges.isEmpty()) return false;
            static const char *local[] = {"10.0.0.0/8", "172.16.0.0/12", "192.168.0.0/16", "127.0.0.0/8", "169.254.0.0/16", "fc00::/7", "fe80::/10"};
            return std::all_of(ranges.begin(), ranges.end(), [](const auto &range) {
                const auto address = QHostAddress(range.toString().section(u'/', 0, 0));
                return std::any_of(std::begin(local), std::end(local),
                                   [&](const char *net) { return address.isInSubnet(QHostAddress::parseSubnet(QLatin1String(net))); });
            });
        }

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

    QString TagBase(const QString &tag) {
        const auto at = tag.indexOf(u'@');
        return at < 0 ? tag : tag.left(at);
    }

    QString TagAdapter(const QString &tag) {
        const auto at = tag.indexOf(u'@');
        return at < 0 ? QString() : tag.mid(at + 1);
    }

    void Balance(const QStringList &adapters, const QString &vpnTag, QJsonArray &outbounds, QJsonArray &rules,
                 QString &finalTag, QStringList &warnings) {
        if (adapters.size() < 2) return;
        const auto names = QJsonArray::fromStringList(adapters);
        QString directGroup, vpnGroup;
        bool vpnTried = false;

        const auto group = [&](const QString &tag, const QJsonArray &members) {
            outbounds.append(QJsonObject{{"type", "balance"}, {"tag", tag}, {"outbounds", members}, {"interfaces", names}});
            return tag;
        };
        const auto balanced = [&](const QString &tag) {
            if (tag == QLatin1String(splitDirectTag)) {
                if (directGroup.isEmpty()) {
                    QJsonArray added, members;
                    for (const auto &adapter : adapters) members.append(directFor(adapter, added, outbounds));
                    for (const auto &item : std::as_const(added)) outbounds.append(item);
                    directGroup = group(QStringLiteral("balance-direct"), members);
                }
                return directGroup;
            }
            if (tag == vpnTag && !vpnTried) {
                vpnTried = true;
                QJsonArray added, members;
                for (const auto &adapter : adapters) {
                    const auto suffix = u'@' + adapter;
                    if (find(outbounds, vpnTag + suffix).isEmpty()) {
                        const auto copy = pinnedCopy(outbounds, vpnTag, adapter, suffix);
                        if (copy.isEmpty()) break;
                        for (const auto &hop : copy) added.append(hop);
                    }
                    members.append(vpnTag + suffix);
                }
                if (members.size() == adapters.size()) {
                    for (const auto &item : std::as_const(added)) outbounds.append(item);
                    vpnGroup = group(QStringLiteral("balance-vpn"), members);
                } else {
                    warnings << QObject::tr("Load balancing: this kind of profile cannot use two adapters at once, so only direct traffic is shared.");
                }
            }
            return tag == vpnTag && !vpnGroup.isEmpty() ? vpnGroup : tag;
        };

        for (int i = 0; i < rules.size(); ++i) {
            auto rule = rules[i].toObject();
            const auto target = rule.value("outbound").toString();
            if (target.isEmpty() || (target == QLatin1String(splitDirectTag) && isLocalOnly(rule))) continue;
            if (const auto next = balanced(target); next != target) {
                rule["outbound"] = next;
                rules[i] = rule;
            }
        }
        const auto last = balanced(finalTag);
        if (finalTag == QLatin1String(splitDirectTag)) {
            rules.append(QJsonObject{{"ip_is_private", true}, {"action", "route"}, {"outbound", QString(splitDirectTag)}});
        }
        finalTag = last;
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

    int Route(QList<Rule> &rules, Match match, const QString &value, Path path) {
        const auto wanted = match == Match::Sites ? NormalizeSite(value) : value.trimmed();
        if (wanted.isEmpty()) return -1;
        int target = -1;
        for (int i = 0; i < rules.size(); ++i) {
            auto &rule = rules[i];
            if (rule.match != match || rule.path != path || !rule.enabled) continue;
            if (rule.values.contains(wanted, Qt::CaseInsensitive)) {
                rule.values.removeIf([&](const QString &v) { return v.compare(wanted, Qt::CaseInsensitive) == 0; });
                if (rule.values.isEmpty()) rules.removeAt(i);
                return -1;
            }
            if (target < 0 && rule.adapter.isEmpty()) target = i;
        }
        int card = Add(rules, {match, {wanted}, target, {}, path, {}});
        if (card > 0 && match == Match::Sites) {
            rules.move(card, 0);
            card = 0;
        }
        return card;
    }

    int MatchCard(const QList<Rule> &rules, const QString &program, const QString &programPath, const QString &host) {
        const auto name = host.toLower();
        const QHostAddress address(name);
        const auto matches = [&](const Rule &rule, const QString &value) {
            if (rule.match == Match::Apps) {
                if (value.startsWith(u'^')) return QRegularExpression(value).match(programPath).hasMatch();
                const bool isPath = value.contains(u'/') || value.contains(u'\\');
                return value.compare(isPath ? programPath : program, Qt::CaseInsensitive) == 0;
            }
            const auto site = NormalizeSite(value);
            if (site.isEmpty()) return false;
            if (isAddressRange(site)) return site.contains(u'/') ? address.isInSubnet(QHostAddress::parseSubnet(site)) : address == QHostAddress(site);
            return name == site || name.endsWith(u'.' + site);
        };
        for (int i = 0; i < rules.size(); ++i) {
            if (!rules[i].enabled) continue;
            for (const auto &value : rules[i].values) {
                if (matches(rules[i], value)) return i;
            }
        }
        return -1;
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
                        target = directFor(rule.adapter, plan.outbounds, outbounds);
                    } else {
                        if (!vpnByAdapter.contains(rule.adapter)) {
                            const auto suffix = u'@' + rule.adapter;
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
