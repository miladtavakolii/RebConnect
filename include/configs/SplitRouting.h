#pragma once

#include <QJsonArray>
#include <QList>
#include <QString>
#include <QStringList>

// Per-site and per-app traffic split across network adapters, drawn as the Traffic Map page.
namespace Configs::Split {
    enum class Match { Sites, Apps };
    enum class Path { Vpn, Direct, Block };

    struct Rule {
        QString name;
        bool enabled = true;
        Match match = Match::Sites;
        // Sites: domains (subdomains included) and IP ranges. Apps: executable names, full paths, or "^..." app folder patterns.
        QStringList values;
        Path path = Path::Direct;
        // Friendly interface name; empty follows the system.
        QString adapter;

        bool operator==(const Rule &) const = default;
    };

    QList<Rule> Parse(const QString &json);
    QString Serialize(const QList<Rule> &rules);

    // "https://www.Example.com:443/a" -> "www.example.com"; IPs and CIDRs are kept. Empty when unusable.
    QString NormalizeSite(const QString &text);

    struct Plan {
        QJsonArray rules;
        // Outbounds the rules name that the config does not have yet.
        QJsonArray outbounds;
        QStringList warnings;
        bool needsProcessLookup = false;
    };

    // outbounds: the generated config's list, vpnTag the one carrying the proxy.
    Plan Build(const QList<Rule> &rules, const QJsonArray &outbounds, const QString &vpnTag);
}
