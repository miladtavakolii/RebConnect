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

    // What "Add" asks for: values for an existing card, or a new one.
    struct Addition {
        Match match = Match::Sites;
        QStringList values;
        // Index of the card to grow; -1 makes a new one from name, path and adapter.
        int card = -1;
        QString name;
        Path path = Path::Direct;
        QString adapter;
    };

    // A value lives on one card only, so it moves off the others (a card emptied that way goes). Returns the card, or -1.
    int Add(QList<Rule> &rules, const Addition &addition);

    // The one-click VPN / Direct / Block of a live connection: puts the value on a card of that way, or takes it off
    // when it is already there. Site cards go to the top, so they win over an app card. Returns the card, or -1.
    int Route(QList<Rule> &rules, Match match, const QString &value, Path path);

    // The enabled card that claims a connection, the first one winning; -1 for none.
    int MatchCard(const QList<Rule> &rules, const QString &program, const QString &programPath, const QString &host);

    // "api.github.com" -> "github.com", "news.bbc.co.uk" -> "bbc.co.uk". IPs are returned as they are.
    QString BaseDomain(const QString &host);

    // An app folder pattern reads as the folder's name; everything else reads as itself.
    QString DisplayValue(const QString &value);

    struct Plan {
        QJsonArray rules;
        // Outbounds the rules name that the config does not have yet.
        QJsonArray outbounds;
        QStringList warnings;
        bool needsProcessLookup = false;
    };

    // Load balancing: whatever would leave by "direct" or the proxy with no adapter of its own now takes turns over
    // `adapters`. Rewrites `rules` and `finalTag`, appending the outbounds it needs. No-op under two adapters.
    void Balance(const QStringList &adapters, const QString &vpnTag, QJsonArray &outbounds, QJsonArray &rules,
                 QString &finalTag, QStringList &warnings);

    // Tags of per-adapter outbounds read "base@adapter"; the adapter is empty for any other tag.
    QString TagBase(const QString &tag);
    QString TagAdapter(const QString &tag);

    // outbounds: the generated config's list, vpnTag the one carrying the proxy.
    Plan Build(const QList<Rule> &rules, const QJsonArray &outbounds, const QString &vpnTag);
}
