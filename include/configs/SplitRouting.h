#pragma once

#include <QHash>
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
        // Friendly interface name; empty follows the system. On a VPN card "#<id>" is a location: that profile instead.
        QString adapter;
        // Sites only: the card counts for these programs alone, written like an app card's values. Empty is everyone.
        QStringList apps;

        bool operator==(const Rule &) const = default;
    };

    QString LocationKey(int profile);
    // The profile a "#<id>" adapter names, or -1.
    int LocationOf(const QString &adapter);
    // Every profile the cards and the hand-added ways ("path<TAB>adapter" lines) send traffic through.
    QList<int> Locations(const QList<Rule> &rules, const QString &ways);

    // Outbound tag to profile, for the locations of the config generated last. Thread safe.
    void SetLiveLocations(const QHash<QString, int> &tags);
    QHash<QString, int> LiveLocations();

    // Everything about the map that a running config is built from; card names are not part of it.
    QString Signature(bool enabled, const QString &rules, const QString &directAdapter, const QString &vpnAdapter,
                      const QString &ways, bool balance, const QString &balanceAdapters);
    // The signature of the config generated last, so the page knows when a restart is still owed. Thread safe.
    void SetApplied(const QString &signature);
    QString Applied();

    // Whether the routing profile of the config generated last sends unmatched traffic around the VPN. Thread safe.
    void SetDirectByDefault(bool direct);
    bool DirectByDefault();

    // Takes the value off every card (of that kind and set of programs) that sends it anywhere but plain `path`, so
    // choosing what happens anyway removes the override instead of adding another. True when something was removed.
    bool Unroute(QList<Rule> &rules, Match match, const QString &value, Path path, const QStringList &apps);

    // Whether an app card's value names this program.
    bool ProgramMatches(const QString &value, const QString &program, const QString &programPath);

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
        QStringList apps;
    };

    // A value lives on one card only (per set of programs), so it moves off the others (a card emptied that way goes). Returns the card, or -1.
    int Add(QList<Rule> &rules, const Addition &addition);

    // Puts the value on the card for that way and adapter, making one if needed. Returns the card, or -1.
    int Put(QList<Rule> &rules, Match match, const QString &value, Path path, const QString &adapter, const QStringList &apps = {});

    // The one-click VPN / Direct / Block of a live connection: puts the value on a card of that way, or takes it off
    // when it is already there. Site cards go to the top, so they win over an app card. Returns the card, or -1.
    int Route(QList<Rule> &rules, Match match, const QString &value, Path path, const QStringList &apps = {});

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

    // Where whatever would leave by "direct" or the proxy with no adapter of its own goes instead: none keeps the
    // system's choice, one pins it there, several take turns (load balancing). Rewrites `rules` and `finalTag`,
    // appending the outbounds it needs.
    void Spread(const QStringList &directAdapters, const QStringList &vpnAdapters, const QString &vpnTag,
                QJsonArray &outbounds, QJsonArray &rules, QString &finalTag, QStringList &warnings);

    // Tags of per-adapter outbounds read "base@adapter"; the adapter is empty for any other tag.
    QString TagBase(const QString &tag);
    QString TagAdapter(const QString &tag);

    // outbounds: the generated config's list, vpnTag the one carrying the proxy, locations the tag of each built one.
    Plan Build(const QList<Rule> &rules, const QJsonArray &outbounds, const QString &vpnTag, const QHash<int, QString> &locations = {});
}
