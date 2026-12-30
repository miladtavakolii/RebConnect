#pragma once

#include <QJsonArray>
#include <QJsonObject>
#include "include/configs/common/Protocols.h"
#include "include/configs/EndpointOverride.h"
#include "include/database/ProfilesRepo.h"

namespace JsonFields {
    inline bool canBuild(const QString &type) {
        return type != "custom" && !Configs::Protocols::Is(type, Configs::Protocols::Composite)
               && !Configs::Protocols::Is(type, Configs::Protocols::RunsProgram);
    }

    // Build just the core's outbound, without routing, generated tags or chain detours.
    inline Configs::BuildResult build(const Configs::Profile &source) {
        auto draft = Configs::ProfilesRepo::CloneProfile(source);
        if (!draft || !canBuild(source.type)) return {};
        if (Configs::EndpointOverrideBlocker(draft).isEmpty()) {
            const auto target = Configs::ResolveEndpointSource(draft->endpoint);
            if (!target.address.isEmpty()) Configs::ReplaceServer(*draft, target.address, target.port);
        }
        // Never persist credentials from an in-memory login or a one-time code.
        if (draft->OpenVPN() || draft->OpenConnect()) {
            draft->outbound->profile_id = -1;
            if (draft->OpenVPN()) draft->OpenVPN()->otp_profile_id = -1;
            if (draft->OpenConnect()) draft->OpenConnect()->otp_profile_id = -1;
        }
        if (draft->outbound->IsXray()) return draft->outbound->BuildXray();
        auto result = draft->outbound->Build();
        if (result.error.isEmpty() && draft->outbound->HasTLS()) draft->outbound->GetTLS()->ApplyEngine(result.object);
        return result;
    }

    inline std::shared_ptr<Configs::Profile> customDraft(const Configs::Profile &source, const QJsonObject &object) {
        auto result = Configs::ProfilesRepo::NewProfile("custom");
        result->id = result->outbound->profile_id = source.id;
        result->gid = source.gid;
        result->handshake_via = source.handshake_via;
        result->name = result->outbound->name = source.outbound->name;
        auto *custom = result->Custom();
        custom->type = source.outbound->IsXray() ? Configs::Custom::CustomXrayOutbound : Configs::Custom::CustomOutbound;
        custom->config = QJsonObject2QString(object, false);
        return result;
    }

    // Compare two snapshots of the same editor, never a normalized export against
    // the user's document. Defaults, extension keys and unmodelled peers survive.
    inline QJsonValue patch(QJsonValue original, QJsonValue before, QJsonValue after) {
        if (before == after) return original;
        if (after.isObject() && (before.isObject() || before.isUndefined())) {
            auto result = original.toObject();
            const auto old = before.toObject();
            const auto next = after.toObject();
            for (auto it = old.begin(); it != old.end(); ++it) {
                if (!next.contains(it.key())) result.remove(it.key());
            }
            for (auto it = next.begin(); it != next.end(); ++it) {
                const auto key = it.key();
                if (old.value(key) != it.value()) result.insert(key, patch(result.value(key), old.value(key), it.value()));
            }
            return result;
        }
        if (after.isArray() && before.isArray() && after.toArray().size() == before.toArray().size()) {
            auto result = original.toArray();
            const auto old = before.toArray();
            const auto next = after.toArray();
            if (result.size() < next.size()) return after;
            for (int i = 0; i < next.size(); ++i) {
                if (old.at(i) != next.at(i)) result.replace(i, patch(result.at(i), old.at(i), next.at(i)));
            }
            return result;
        }
        return after;
    }

    inline bool nested(const QJsonObject &settings) {
        return settings.value("address").toString().isEmpty() && settings.contains("vnext");
    }

    inline std::shared_ptr<Configs::Profile> draft(QJsonObject item, bool xray) {
        QString type;
        if (xray) {
            if (item.value("protocol") != "vless") return {};
            type = "xrayvless";
            auto settings = item.value("settings").toObject();
            if (nested(settings)) {
                const auto peer = settings.value("vnext").toArray().at(0).toObject();
                const auto user = peer.value("users").toArray().at(0).toObject();
                if (user.isEmpty()) return {};
                settings["address"] = peer.value("address");
                settings["port"] = peer.value("port");
                for (const auto &key : {"id", "flow", "encryption"}) settings[key] = user.value(key);
            }
            if (!settings.contains("encryption")) settings["encryption"] = "none";
            item["settings"] = settings;
        } else {
            const auto *protocol = Configs::Protocols::ForSingBox(item.value("type").toString());
            if (!protocol) return {};
            type = protocol->Id();
        }
        auto profile = Configs::ProfilesRepo::NewProfile(type);
        if (!profile->outbound->ParseFromJson(item)) return {};
        return profile;
    }

    inline void renameKey(QJsonObject &object, const QString &from, const QString &to) {
        if (object.contains(from)) object.insert(to, object.take(from));
    }

    inline QJsonObject snapshot(const Configs::Profile &profile, const QJsonObject &original) {
        auto result = profile.outbound->ExportToJson();
        // Name belongs to the enclosing custom profile. Tags can be referenced by routing rules.
        result.remove("tag");
        if (profile.type != "xrayvless") return result;

        const auto source = original.value("settings").toObject();
        auto settings = result.value("settings").toObject();
        if (source.contains("multiplex") || !original.contains("mux")) {
            result.remove("mux");
            const auto mux = profile.outbound->GetXrayMultiplex()->BuildMux(false);
            if (!mux.isEmpty()) settings["multiplex"] = mux;
        }
        if (nested(source)) {
            QJsonObject peer, user;
            for (const auto &key : {"address", "port"}) peer.insert(key, settings.take(key));
            for (const auto &key : {"id", "flow", "encryption"}) user.insert(key, settings.take(key));
            peer["users"] = QJsonArray{user};
            settings["vnext"] = QJsonArray{peer};
        }
        result["settings"] = settings;

        const auto raw = original.value("streamSettings").toObject();
        auto stream = result.value("streamSettings").toObject();
        if (raw.contains("method")) renameKey(stream, "network", "method");
        if (raw.contains("splithttpSettings") && !raw.contains("xhttpSettings")) renameKey(stream, "xhttpSettings", "splithttpSettings");
        if (raw.contains("tcpSettings") && !raw.contains("rawSettings")) renameKey(stream, "rawSettings", "tcpSettings");
        const auto reality = raw.value("realitySettings").toObject();
        if (stream.contains("realitySettings") && reality.contains("publicKey") && reality.value("password").toString().isEmpty()) {
            auto keys = stream.value("realitySettings").toObject();
            renameKey(keys, "password", "publicKey");
            stream["realitySettings"] = keys;
        }
        result["streamSettings"] = stream;
        return result;
    }
}
