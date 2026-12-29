#include <include/database/entities/Profile.h>

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMutex>
#include <QRegularExpression>

#include "include/global/Configs.hpp"

namespace Configs
{
    namespace
    {
        struct ProfileTestError {
            QString error;
            qint64 at = 0;
        };

        QMutex profileTestErrorsMutex;
        // Outlives the profile objects, which the repo drops from its cache and loads again.
        QHash<int, ProfileTestError> profileTestErrors;
    } // namespace

    Profile::Profile(Configs::outbound *outbound, const QString &type_)
    {
        if (!type_.isEmpty()) this->type = type_;


        if (outbound != nullptr) {
            this->outbound = std::shared_ptr<Configs::outbound>(outbound);
        }
    }

    QByteArray Profile::IdentityKey() const {
        return type.toUtf8() + '|' + QJsonDocument(outbound->ExportIdentity()).toJson(QJsonDocument::Compact);
    }

    void Profile::ClearTestResults() {
        test_country.clear();
        ip_out.clear();
        service_checks.clear();
        latency = 0;
        latency_at = 0;
        dl_speed.clear();
        ul_speed.clear();
    }

    void Profile::SetLatency(int ms, qint64 measuredAt) {
        latency = ms;
        // 0 means "never measured", so a reset must clear the stamp rather than record now.
        latency_at = ms == 0 ? 0 : measuredAt > 0 ? measuredAt : QDateTime::currentSecsSinceEpoch();
    }

    void Profile::SetTestError(const QString &error) const {
        QMutexLocker locker(&profileTestErrorsMutex);
        profileTestErrors.insert(id, {error.trimmed(), latency_at});
    }

    QString Profile::TestError() const {
        if (!IsUnavailable()) return {};
        QMutexLocker locker(&profileTestErrorsMutex);
        const auto it = profileTestErrors.constFind(id);
        return it != profileTestErrors.cend() && it->at == latency_at ? it->error : QString();
    }

    QString Profile::FailureLabelOf(const QString &error) {
        if (error.isEmpty()) return QObject::tr("Failed");
        const auto has = [&error](const char *pattern) {
            return error.contains(QRegularExpression(QString::fromLatin1(pattern), QRegularExpression::CaseInsensitiveOption));
        };
        // The first match wins, so the more telling causes come first. Windows words its socket errors its own way.
        if (has("^invalid config")) return QObject::tr("Invalid");
        if (has("refused")) return QObject::tr("Refused");
        if (has("reset by peer|connection reset|forcibly closed")) return QObject::tr("Reset");
        if (has("\\bEOF\\b")) return QStringLiteral("EOF");
        if (has("no such host|\\blookup\\b|name resolution")) return QStringLiteral("DNS");
        if (has("unreachable|no route to host")) return QObject::tr("Unreachable");
        if (has("time(d )?[ -]?out|deadline exceeded|did not properly respond")) return QObject::tr("Timeout");
        if (has("\\btls\\b|x509|certificate|handshake|reality")) return QStringLiteral("TLS");
        return QObject::tr("Failed");
    }

    QString Profile::FailureLabel() const {
        return FailureLabelOf(TestError());
    }

    QString Profile::FailureToolTip() const {
        if (!IsUnavailable()) return {};
        const QString error = TestError();
        const QString text = error.isEmpty() ? QObject::tr("The reason was not kept. Test this config again to see it.") : error;
        return QStringLiteral("<p>%1</p>").arg(text.toHtmlEscaped());
    }

    QString Profile::DisplayLatency() const {
        if (latency == kLatencyConnectOnly) return QObject::tr("Connect OK");
        if (latency == kLatencyInconclusive) return QObject::tr("Unknown");
        if (latency == kLatencyStalled) return QObject::tr("Stalls");
        if (latency < 0) return FailureLabel();
        return latency > 0 ? QStringLiteral("%1 ms").arg(latency) : QString();
    }

    QString Profile::DisplayExitIP() const {
        QString result;
        if (!test_country.isEmpty()) result = CountryCodeToFlag(test_country);
        if (!ip_out.isEmpty()) {
            if (!result.isEmpty()) result += ' ';
            result += ip_out;
        }
        return result.isEmpty() ? result : UNICODE_LRO + result;
    }

    QString Profile::DisplaySpeed() const {
        QString result;
        if (!dl_speed.isEmpty()) result = QStringLiteral("↓") + dl_speed;
        if (!ul_speed.isEmpty()) {
            if (!result.isEmpty()) result += ' ';
            result += QStringLiteral("↑") + ul_speed;
        }
        return result;
    }

    QString Profile::DisplayTestResult() const {
        QString result = DisplayLatency();
        const auto append = [&result](const QString &value) {
            if (value.isEmpty()) return;
            if (!result.isEmpty()) result += ' ';
            result += value;
        };
        append(DisplayExitIP());
        append(DisplaySpeed());
        return result;
    }

    qint64 Profile::ServiceCheckedAt() const {
        if (service_checks.isEmpty()) return 0;
        return QJsonDocument::fromJson(service_checks.toUtf8()).object()["at"].toInteger();
    }

    ServiceReach Profile::ReachOf(const QStringList &serviceIds) const {
        const auto result = QJsonDocument::fromJson(service_checks.toUtf8()).object();
        if (!result["error"].toString().isEmpty()) return ServiceReach::Unchecked;
        QHash<QString, bool> reached;
        for (const auto &value : result["checks"].toArray()) {
            const auto check = value.toObject();
            const auto status = check["status"].toString();
            reached.insert(check["id"].toString(), status == QLatin1String("available") || status == QLatin1String("partial"));
        }
        auto reach = ServiceReach::Reached;
        for (const auto &id : serviceIds) {
            const auto it = reached.constFind(id);
            if (it == reached.cend()) reach = ServiceReach::Unchecked;
            else if (!*it) return ServiceReach::Missed;
        }
        return reach;
    }

    QString Profile::DisplayTraffic() const {
        if (traffic_downlink + traffic_uplink == 0) return "";
        return UNICODE_LRO + QString("%1↑ %2↓").arg(ReadableSize(traffic_uplink), ReadableSize(traffic_downlink));
    }

    void Profile::ResetTraffic() {
        traffic_downlink = 0;
        traffic_uplink = 0;
    }

        QString ProfileFilter_ent_key(const std::shared_ptr<Configs::Profile> &ent, bool ignoreMetadata) {
        auto key = ent->outbound->ExportJsonLink(ignoreMetadata);
        return key;
    }

    void ProfileFilter::Uniq(const QList<std::shared_ptr<Profile>> &in,
                             QList<std::shared_ptr<Profile>> &out,
                             bool keep_last, bool ignoreMetadata) {
        QMap<QString, std::shared_ptr<Profile>> hashMap;

        for (const auto &ent: in) {
            QString key = ProfileFilter_ent_key(ent, ignoreMetadata);
            if (hashMap.contains(key)) {
                if (keep_last) {
                    out.removeAll(hashMap[key]);
                    hashMap[key] = ent;
                    out += ent;
                }
            } else {
                hashMap[key] = ent;
                out += ent;
            }
        }
    }

    void ProfileFilter::Common(const QList<std::shared_ptr<Profile>> &src,
                               const QList<std::shared_ptr<Profile>> &dst,
                               QList<std::shared_ptr<Profile>> &outSrc,
                               QList<std::shared_ptr<Profile>> &outDst,
                               bool ignoreMetadata) {
        QMap<QString, QList<std::shared_ptr<Profile>>> srcByKey;

        for (const auto &ent: src) {
            srcByKey[ProfileFilter_ent_key(ent, ignoreMetadata)].append(ent);
        }
        // A src entry can be claimed once: handing the same one to every dst duplicate collapses N identical servers into one profile (#1775).
        for (const auto &ent: dst) {
            auto it = srcByKey.find(ProfileFilter_ent_key(ent, ignoreMetadata));
            if (it == srcByKey.end() || it->isEmpty()) continue;
            outDst += ent;
            outSrc += it->takeFirst();
        }
    }

    void ProfileFilter::OnlyInSrc(const QList<std::shared_ptr<Profile>> &src,
                                  const QList<std::shared_ptr<Profile>> &dst,
                                  QList<std::shared_ptr<Profile>> &out,
                                  bool ignoreMetadata) {
        QMap<QString, bool> hashMap;

        for (const auto &ent: dst) {
            QString key = ProfileFilter_ent_key(ent, ignoreMetadata);
            hashMap[key] = true;
        }
        for (const auto &ent: src) {
            QString key = ProfileFilter_ent_key(ent, ignoreMetadata);
            if (!hashMap.contains(key)) out += ent;
        }
    }

    void ProfileFilter::OnlyInSrc_ByPointer(const QList<std::shared_ptr<Profile>> &src,
                                            const QList<std::shared_ptr<Profile>> &dst,
                                            QList<std::shared_ptr<Profile>> &out) {
        for (const auto &ent: src) {
            if (!dst.contains(ent)) out += ent;
        }
    }
}
