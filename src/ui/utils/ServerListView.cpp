#include "include/ui/setting/ThemeManager.hpp"
#include "include/ui/utils/ServerListView.h"

#include <QTimer>
#include <QToolTip>
#include <cmath>
#include "include/configs/sub/GroupUpdater.hpp"
#include <QItemSelectionModel>

#include <QVariantAnimation>
#include <QEasingCurve>

#include <QApplication>
#include <QDateTime>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QRegularExpression>
#include <QScrollArea>
#include <QScrollBar>
#include <QResizeEvent>
#include <QStyle>

#include "include/configs/common/Outbound.h"
#include "include/database/GroupsRepo.h"
#include "include/database/ProfilesRepo.h"
#include "include/database/entities/Group.h"
#include "include/database/entities/Profile.h"
#include "include/engine/Lifecycle.h"
#include "include/global/Configs.hpp"
#include "include/global/CountryHelper.hpp"
#include "include/global/Utils.hpp"
#include "include/ui/utils/LucideIcon.h"
#include "include/ui/utils/ShellColors.h"
#include "include/ui/widget/SubscriptionInfoCard.hpp"
#include <QFile>
#include <QImage>
#include <QSvgRenderer>
#include <QPixmapCache>

namespace {
    constexpr int kGroupHeight = 56;   // includes the 6px gap above the card
    constexpr int kGroupGap = 6;
    constexpr int kDetailHeight = 18;
    int detailLines(int width, bool show) {
        return show ? (width < 560 ? 2 : 1) : 0;
    }

    int profileHeight(int width, bool show) {
        return (width < 440 ? 68 : 50) + detailLines(width, show) * kDetailHeight;
    }
    QString detailValue(const QModelIndex &index, int role) {
        const QString value = index.data(role).toString();
        return value.isEmpty() ? QStringLiteral("—") : value;
    }

    QString exitLabel(const QModelIndex &index) {
        // Keep IPv6 addresses in reading order alongside RTL labels.
        return ServerItemDelegate::tr("Exit IP") + QStringLiteral("  \u2066") + detailValue(index, ServerListModel::ExitIpRole) + QChar(0x2069);
    }

    constexpr int kRadius = 12;

    // A leading regional-indicator pair (an emoji flag) and the spaces after it.
    bool isRegional(uint cp) { return cp >= 0x1F1E6 && cp <= 0x1F1FF; }

    void splitFlag(const QString &name, QString *flag, QString *rest) {
        const auto cps = name.toUcs4();
        if (cps.size() >= 2 && isRegional(cps[0]) && isRegional(cps[1])) {
            *flag = QString::fromUcs4(cps.constData(), 2);
            *rest = QString::fromUcs4(cps.constData() + 2, cps.size() - 2).trimmed();
            return;
        }
        flag->clear();
        *rest = name;
    }

    // Fills `rect` with the corners rounded only on the requested sides.
    void fillCard(QPainter *p, const QRect &rect, const QColor &color, bool roundTop, bool roundBottom) {
        p->save();
        p->setClipRect(rect);
        p->setPen(Qt::NoPen);
        p->setBrush(color);
        const QRect full = rect.adjusted(0, roundTop ? 0 : -kRadius, 0, roundBottom ? 0 : kRadius);
        p->drawRoundedRect(full, kRadius, kRadius);
        p->restore();
    }

    // A round flag from the bundled circle-flags set; empty when the country has none.
    QPixmap flagPixmap(const QString &code, int diameter, qreal dpr) {
        const QString key = QStringLiteral("flag/%1/%2/%3").arg(code).arg(diameter).arg(dpr);
        QPixmap cached;
        if (QPixmapCache::find(key, &cached)) return cached;
        QPixmap out;
        const QString path = QStringLiteral(":/flags/flags/%1.svg").arg(code);
        if (QFile::exists(path)) {
            QSvgRenderer renderer(path);
            const int px = int(diameter * dpr);
            out = QPixmap(px, px);
            out.fill(Qt::transparent);
            QPainter op(&out);
            op.setRenderHint(QPainter::Antialiasing);
            // QtSvg ignores the circle mask inside the flag SVGs, so the flag
            // would render as a rectangle; clip it to a circle ourselves.
            QPainterPath circle;
            circle.addEllipse(QRectF(0, 0, px, px));
            op.setClipPath(circle);
            renderer.render(&op, QRectF(0, 0, px, px));
            op.end();
            out.setDevicePixelRatio(dpr);
        }
        QPixmapCache::insert(key, out);
        return out;
    }

    void drawLucide(QPainter *p, const QString &name, const QRect &r, const QColor &color, int size = 16) {
        const qreal dpr = p->device() != nullptr ? p->device()->devicePixelRatioF() : 1.0;
        const QPixmap pm = Lucide::pixmap(name, color, size, dpr);
        p->drawPixmap(r.center().x() - size / 2 + 1, r.center().y() - size / 2 + 1, pm);
    }

    // A row button: under the pointer its icon is a little larger and in full text colour.
    void drawRowButton(QPainter *p, const QStyleOptionViewItem &option, const QModelIndex &index, ServerListView::RowButton button,
                       const QString &name, const QRect &box, const QColor &idle) {
        const auto *view = qobject_cast<const ServerListView *>(option.widget);
        if (view != nullptr && view->isButtonHovered(index, button)) {
            drawLucide(p, name, box, ShellColors::from(qApp->palette()).text, 18);
        } else {
            drawLucide(p, name, box, idle, 15);
        }
    }

    int drawUsage(QPainter *p, const QRect &area, const QString &traffic, bool trailing) {
        const auto &tokens = themeManager()->tokens;
        const auto parts = traffic.split(QStringLiteral("↑ "));
        const auto fm = p->fontMetrics();
        const bool right = trailing != (p->layoutDirection() == Qt::RightToLeft);
        if (parts.size() != 2) {
            p->drawText(area, Qt::AlignAbsolute | Qt::AlignVCenter | (right ? Qt::AlignRight : Qt::AlignLeft), traffic);
            return fm.horizontalAdvance(traffic);
        }
        const QString upload = parts.first() + QStringLiteral("↑");
        const QString download = parts.last();
        const int gap = 5;
        const int padding = qBound(0, (area.width() - fm.horizontalAdvance(upload) - fm.horizontalAdvance(download) - gap) / 4, 6);
        const int up = fm.horizontalAdvance(upload) + 2 * padding;
        const int down = fm.horizontalAdvance(download) + 2 * padding;
        const int width = up + down + gap;
        const int left = !trailing ? area.left() + (area.width() - width) / 2 : right ? area.right() - width + 1 : area.left();
        p->save();
        p->setClipRect(area, Qt::IntersectClip);
        auto chip = [&](int x, int w, const QString &value, QColor color) {
            const QRect box(x, area.top(), w, area.height());
            if (!color.isValid()) color = p->pen().color();
            QColor fill = color;
            fill.setAlpha(30);
            p->setPen(Qt::NoPen);
            p->setBrush(fill);
            p->drawRoundedRect(box, 6, 6);
            p->setPen(color);
            p->drawText(box, Qt::AlignCenter | Qt::TextForceLeftToRight, value);
        };
        chip(left, up, upload, tokens.info);
        chip(left + up + gap, down, download, tokens.success);
        p->restore();
        return width;
    }

    void drawTitleAndSubtitle(QPainter *p, const QFont &base, QRect area, int titleTop, int subtitleTop,
                              const QColor &titleColor, const QColor &subtitleColor, const QString &title, const QString &subtitle, const QString &traffic = {}) {
        const bool rtl = p->layoutDirection() == Qt::RightToLeft;
        const auto align = Qt::AlignAbsolute | (rtl ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignVCenter;
        QFont subFont = base;
        subFont.setPixelSize(11);
        if (!traffic.isEmpty()) {
            p->setFont(subFont);
            p->setPen(subtitleColor);
            const QRect usage(area.left(), area.top() + (area.height() - 19) / 2, area.width(), 19);
            const int reserved = drawUsage(p, usage, traffic, true) + 10;
            area.adjust(rtl ? reserved : 0, 0, rtl ? 0 : -reserved, 0);
        }

        QFont titleFont = base;
        titleFont.setWeight(QFont::DemiBold);
        titleFont.setPixelSize(14);
        p->setFont(titleFont);
        p->setPen(titleColor);
        const QRect titleRect(area.left(), titleTop, area.width(), 19);
        p->drawText(titleRect, align, QFontMetrics(titleFont).elidedText(title, Qt::ElideRight, titleRect.width()));

        p->setFont(subFont);
        p->setPen(subtitleColor);
        const QRect subRect(area.left(), subtitleTop, area.width(), 15);
        p->drawText(subRect, align, QFontMetrics(subFont).elidedText(subtitle, Qt::ElideRight, subRect.width()));
    }
}

// ---------------------------------------------------------------- model

ServerListModel::ServerListModel(QObject *parent) : QAbstractItemModel(parent) {
    m_groups = Configs::dataManager->groupsRepo->GetGroupsTabOrder();
}

const QList<int> &ServerListModel::idsOf(int gid) const {
    auto it = m_ids.find(gid);
    if (it == m_ids.end()) {
        const auto group = Configs::dataManager->groupsRepo->GetGroup(gid);
        it = m_ids.insert(gid, displayedOf(gid));
    }
    return it.value();
}

std::shared_ptr<Configs::Profile> ServerListModel::profileOf(int id) const {
    auto it = m_cache.constFind(id);
    if (it != m_cache.constEnd()) return it.value();
    auto profile = Configs::dataManager->profilesRepo->GetProfile(id);
    // Bounded so a huge subscription cannot pin every profile.
    if (m_cache.size() > 600) m_cache.clear();
    m_cache.insert(id, profile);
    return profile;
}

QModelIndex ServerListModel::index(int row, int column, const QModelIndex &parent) const {
    if (column != 0 || row < 0) return {};
    if (!parent.isValid()) return row < m_groups.size() ? createIndex(row, 0, quintptr(0)) : QModelIndex();
    if (!isGroup(parent)) return {};
    const int gid = m_groups.value(parent.row(), -1);
    if (gid < 0 || row >= idsOf(gid).size()) return {};
    return createIndex(row, 0, quintptr(gid) + 1);
}

QModelIndex ServerListModel::parent(const QModelIndex &child) const {
    if (!child.isValid() || child.internalId() == 0) return {};
    const int row = m_groups.indexOf(int(child.internalId() - 1));
    return row < 0 ? QModelIndex() : createIndex(row, 0, quintptr(0));
}

int ServerListModel::rowCount(const QModelIndex &parent) const {
    if (!parent.isValid()) return m_groups.size();
    if (!isGroup(parent)) return 0;
    const int gid = m_groups.value(parent.row(), -1);
    return gid < 0 ? 0 : idsOf(gid).size();
}

Qt::ItemFlags ServerListModel::flags(const QModelIndex &index) const {
    return index.isValid() ? (Qt::ItemIsEnabled | Qt::ItemIsSelectable) : Qt::NoItemFlags;
}

int ServerListModel::groupIdAt(const QModelIndex &index) const {
    if (!index.isValid()) return -1;
    return isGroup(index) ? m_groups.value(index.row(), -1) : int(index.internalId() - 1);
}

QModelIndex ServerListModel::indexOfGroup(int gid) const {
    const int row = m_groups.indexOf(gid);
    return row < 0 ? QModelIndex() : createIndex(row, 0, quintptr(0));
}

QModelIndex ServerListModel::indexOfProfile(int gid, int profileId) const {
    const auto parentIdx = indexOfGroup(gid);
    if (!parentIdx.isValid()) return {};
    const int row = idsOf(gid).indexOf(profileId);
    return row < 0 ? QModelIndex() : createIndex(row, 0, quintptr(gid) + 1);
}

QVariant ServerListModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid()) return {};
    const int gid = groupIdAt(index);

    if (isGroup(index)) {
        const auto group = Configs::dataManager->groupsRepo->GetGroup(gid);
        if (!group) return {};
        switch (role) {
        case Qt::DisplayRole: return group->name;
        case ExpiredRole: return group->sub_info.isExpired();
        case IsSubscriptionRole: return !group->url.isEmpty();
        case AnnouncementUnseenRole: return !group->url.isEmpty() && SubscriptionInfoCard::announcementUnseen(*group);
        case SubtitleRole: {
            const auto &info = group->sub_info;
            if (!group->url.isEmpty() && (info.valid || info.has_quota)) {
                const QString expire = info.expire > 0 ? QDateTime::fromSecsSinceEpoch(info.expire).toString(QStringLiteral("yyyy-MM-dd"))
                                                       : QStringLiteral("∞");
                return QStringLiteral("↑:%1, ↓:%2, TOT:%3, EXPIRE:%4")
                    .arg(QuotaSize(info.upload), QuotaSize(info.download), QuotaSize(info.total), expire);
            }
            return tr("%n config(s)", nullptr, idsOf(gid).size());
        }
        default: return {};
        }
    }

    const int id = idsOf(gid).value(index.row(), -1);
    if (id < 0) return {};
    if (role == ProfileIdRole) return id;
    if (role == RunningRole) return id == Engine::Lifecycle::ResumeTargetId();

    const auto profile = profileOf(id);
    if (!profile) return {};
    if (role == AddressRole) return profile->outbound ? profile->outbound->DisplayAddress() : QString();
    if (role == ExitIpRole) return profile->ip_out;
    if (role == TrafficRole) return profile->DisplayTraffic();
    const QString rawName = profile->outbound ? profile->outbound->name : QString();
    QString flag, rest;
    splitFlag(rawName, &flag, &rest);

    switch (role) {
    case Qt::DisplayRole: return rest;
    case FlagRole: {
        // A lower-case country code; the emoji stays in the profile's name for the editor and for copying.
        // The exit country found by a test is where the traffic really comes out, so it wins over the name's flag.
        if (!profile->test_country.trimmed().isEmpty()) return profile->test_country.trimmed().toLower();
        if (!flag.isEmpty()) {
            const auto cps = flag.toUcs4();
            return QString(QChar(char16_t('a' + (cps[0] - 0x1F1E6)))) + QChar(char16_t('a' + (cps[1] - 0x1F1E6)));
        }
        return profile->test_country.toLower();
    }
    case SubtitleRole: {
        if (!profile->outbound) return QString();
        QString text = profile->outbound->DisplayType();
        const QString sec = profile->outbound->DisplaySecurity();
        if (!sec.isEmpty()) text += QStringLiteral(" / ") + sec;
        text = text.replace(QLatin1Char('+'), QStringLiteral(" / ")).toUpper();
        return text;
    }
    case LatencyTextRole: {
        const int ms = profile->latency;
        if (ms > 0) return QStringLiteral("%1ms").arg(ms);
        if (ms == Configs::kLatencyConnectOnly) return QStringLiteral("OK");
        if (ms == Configs::kLatencyInconclusive) return QStringLiteral("?");
        if (ms < 0) return profile->FailureLabel();
        return QString();
    }
    case LatencyKindRole: {
        const int ms = profile->latency;
        if (ms > 0) return ms <= 300 ? 1 : 2;
        if (ms == Configs::kLatencyConnectOnly) return 4;
        if (ms == Configs::kLatencyInconclusive) return 0;
        return ms < 0 ? 3 : 0;
    }
    default: return {};
    }
}

bool ServerListModel::SearchKey::matches(const QString &text) const {
    return name.contains(text) || address.contains(text) || type.contains(text) || exitIp.contains(text) || country == text;
}

QList<int> ServerListModel::displayedOf(int gid) const {
    const auto group = Configs::dataManager->groupsRepo->GetGroup(gid);
    if (!group) return {};
    QList<int> ids = group->DisplayedProfiles();
    if (m_filter.isEmpty()) return ids;

    const auto &repo = Configs::dataManager->profilesRepo;
    const auto &settings = Configs::dataManager->settingsRepo;
    // Cap both the retained projection and the number of full profiles held during a cold search.
    constexpr int maxKeys = 8192;
    constexpr int batchSize = 256;
    QSet<int> hits;
    for (qsizetype off = 0; off < ids.size(); off += batchSize) {
        const auto batch = ids.mid(off, batchSize);
        // Pin live values before checking the revision: a queued write can commit and drop
        // its last reference between batches. Auto selectors also display group names.
        const auto live = repo->GetLiveProfiles(batch);
        const auto profilesRevision = repo->Revision();
        const auto groupsRevision = Configs::dataManager->groupsRepo->Revision();
        const auto settingsRevision = settings->Revision();
        // A restore replaces rows outside the repos and disables saves until restart.
        if (m_profilesRevision != profilesRevision || m_groupsRevision != groupsRevision ||
            m_settingsRevision != settingsRevision || settings->noSave) {
            m_searchKeys.clear();
            m_profilesRevision = profilesRevision;
            m_groupsRevision = groupsRevision;
            m_settingsRevision = settingsRevision;
        }

        QList<int> missing;
        for (qsizetype i = 0; i < batch.size(); ++i) {
            const int id = batch[i];
            // Live edits and queued test results can precede a revision change. Never cache those values.
            if (const auto &profile = live[i]) {
                const auto &o = profile->outbound;
                if (o && (o->name.toLower().contains(m_filter) || o->DisplayAddress().toLower().contains(m_filter) ||
                          o->DisplayType().toLower().contains(m_filter) || profile->DisplayExitIP().toLower().contains(m_filter) ||
                          profile->test_country.toLower() == m_filter))
                    hits.insert(id);
            } else if (const auto it = m_searchKeys.constFind(id); it != m_searchKeys.constEnd()) {
                if (it->matches(m_filter)) hits.insert(id);
            } else {
                missing.append(id);
            }
        }
        for (const auto &profile : repo->GetProfileBatch(missing)) {
            if (!profile || !profile->outbound) continue;
            const auto &o = profile->outbound;
            SearchKey key{o->name.toLower(), o->DisplayAddress().toLower(), o->DisplayType().toLower(),
                          profile->DisplayExitIP().toLower(), profile->test_country.toLower()};
            if (key.matches(m_filter)) hits.insert(profile->id);
            if (m_searchKeys.size() < maxKeys) m_searchKeys.insert(profile->id, std::move(key));
        }
    }
    ids.removeIf([&hits](int id) { return !hits.contains(id); });
    return ids;
}

bool ServerListModel::setFilter(const QString &text) {
    const QString lowered = text.trimmed().toLower();
    if (lowered == m_filter) return false;
    m_filter = lowered;
    reloadGroups();
    return true;
}

void ServerListModel::reloadGroups() {
    beginResetModel();
    m_groups = Configs::dataManager->groupsRepo->GetGroupsTabOrder();
    m_ids.clear();
    m_cache.clear();
    endResetModel();
}

void ServerListModel::syncAll() {
    m_cache.clear();
    if (m_groups != Configs::dataManager->groupsRepo->GetGroupsTabOrder()) {
        reloadGroups();
        return;
    }
    for (int row = 0; row < m_groups.size(); ++row) {
        const int gid = m_groups[row];
        const auto parentIdx = createIndex(row, 0, quintptr(0));
        if (m_ids.contains(gid)) {
            const auto group = Configs::dataManager->groupsRepo->GetGroup(gid);
            const QList<int> fresh = displayedOf(gid);
            if (fresh != m_ids[gid]) {
                const int old = m_ids[gid].size();
                if (old > 0) {
                    beginRemoveRows(parentIdx, 0, old - 1);
                    m_ids[gid].clear();
                    endRemoveRows();
                }
                if (!fresh.isEmpty()) {
                    beginInsertRows(parentIdx, 0, fresh.size() - 1);
                    m_ids[gid] = fresh;
                    endInsertRows();
                } else {
                    m_ids[gid] = fresh;
                }
            } else if (!fresh.isEmpty()) {
                emit dataChanged(createIndex(0, 0, quintptr(gid) + 1), createIndex(fresh.size() - 1, 0, quintptr(gid) + 1));
            }
        }
        emit dataChanged(parentIdx, parentIdx);
    }
}

// ---------------------------------------------------------------- delegate

QSize ServerItemDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const {
    const auto *view = qobject_cast<const ServerListView *>(option.widget);
    const int width = view ? view->viewport()->width() : option.rect.width();
    return QSize(100, ServerListModel::isGroup(index) ? kGroupHeight : profileHeight(width, view && view->showDetails()));
}

bool ServerItemDelegate::helpEvent(QHelpEvent *event, QAbstractItemView *view, const QStyleOptionViewItem &option, const QModelIndex &index) {
    // Ahead of the details tooltip, which covers the whole row.
    if (event->type() == QEvent::ToolTip && index.isValid() && !ServerListModel::isGroup(index) &&
        index.data(ServerListModel::LatencyKindRole).toInt() == 3) {
        const bool picking = option.widget != nullptr && option.widget->property("picker").toBool();
        const QRect rect = QStyle::visualRect(option.direction, option.rect,
                                              latencyRect(option.rect, option.font, index.data(ServerListModel::LatencyTextRole).toString(), picking));
        const auto profile = Configs::dataManager->profilesRepo->GetProfile(index.data(ServerListModel::ProfileIdRole).toInt());
        if (profile && rect.contains(event->pos())) {
            QToolTip::showText(event->globalPos(), profile->FailureToolTip(), view->viewport(), rect);
            return true;
        }
    }
    const auto *list = qobject_cast<const ServerListView *>(view);
    if (event->type() == QEvent::ToolTip && list && list->showDetails() && index.isValid() && !ServerListModel::isGroup(index)) {
        const QString address = detailValue(index, ServerListModel::AddressRole);
        QToolTip::showText(event->globalPos(), QStringLiteral("\u2066") + address + QStringLiteral("\u2069\n") + exitLabel(index),
                           view->viewport(), option.rect);
        return true;
    }
    return QStyledItemDelegate::helpEvent(event, view, option, index);
}

QRect ServerItemDelegate::refreshButtonRect(const QRect &content) {
    return QRect(content.right() - 58, content.center().y() - 12, 24, 24);
}

QRect ServerItemDelegate::updateButtonRect(const QRect &content) {
    return QRect(content.right() - 84, content.center().y() - 12, 24, 24);
}

QRect ServerItemDelegate::infoButtonRect(const QRect &content) {
    return QRect(content.right() - 32, content.center().y() - 12, 24, 24);
}

QRect ServerItemDelegate::latencyRect(const QRect &row, const QFont &font, const QString &text, bool picking) {
    QFont sized = font;
    sized.setPixelSize(12);
    const int width = text.isEmpty() ? 0 : QFontMetrics(sized).horizontalAdvance(text) + 8;
    // A list that is not a picker tests from its own button, left of the details one.
    const int buttonsLeft = picking ? infoButtonRect(row).left() : refreshButtonRect(row).left();
    return QRect(buttonsLeft - width - 2, row.top(), width, row.height());
}

void ServerItemDelegate::paint(QPainter *p, const QStyleOptionViewItem &option, const QModelIndex &index) const {
    const QPalette &pal = option.palette;
    const auto sc = ShellColors::from(qApp->palette());
    const QColor card = sc.window;
    const QColor header = sc.surface;
    const QColor text = sc.text;
    const QColor muted = ShellColors::mix(sc.window, sc.text, 0.66);
    const QColor accent = themeManager()->tokens.accent.isValid() ? themeManager()->tokens.accent : sc.accent;
    const auto &status = themeManager()->tokens;
    // Neutral, never blue: a faint wash on hover, a bit stronger once selected.
    const auto wash = [&](int alpha) { QColor c = sc.text; c.setAlpha(alpha); return c; };
    const bool hovered = option.state & QStyle::State_MouseOver;
    const QColor accentTint = wash(sc.dark ? 30 : 22);
    const QColor hoverTint = wash(sc.dark ? 16 : 12);
    const QColor line = ShellColors::mix(sc.surface, sc.text, 0.12);
    const bool selected = option.state & QStyle::State_Selected;

    p->save();
    p->setRenderHint(QPainter::Antialiasing);

    p->setLayoutDirection(option.direction);
    const bool rtl = option.direction == Qt::RightToLeft;
    const auto visual = [&](const QRect &logical) { return QStyle::visualRect(option.direction, option.rect, logical); };
    QFont base = option.font;
    base.setPixelSize(12);

    if (ServerListModel::isGroup(index)) {
        const QRect r = option.rect.adjusted(0, kGroupGap, 0, 0);
        const bool open = option.state & QStyle::State_Open;
        fillCard(p, r, header, true, !open);
        if (selected) fillCard(p, r, accentTint, true, !open);
        else if (hovered) fillCard(p, r, hoverTint, true, !open);

        const auto arrow = visual(QRect(r.left() + 8, r.top(), 20, r.height()));
        p->save();
        if (rtl && !open) {
            p->translate(2 * arrow.center().x() + 2, 0);
            p->scale(-1, 1);
        }
        drawLucide(p, open ? QStringLiteral("chevron-down") : QStringLiteral("chevron-right"), arrow, muted);
        p->restore();

        const int textLeft = r.left() + 34;
        const bool picker = option.widget != nullptr && option.widget->property("picker").toBool();
        const bool isSubscription = !picker && index.data(ServerListModel::IsSubscriptionRole).toBool();
        // Headers: update (subscriptions only), test every config, details. A picker has just its test button.
        const QRect firstButton = picker ? infoButtonRect(r) : isSubscription ? updateButtonRect(r) : refreshButtonRect(r);
        const int textRight = firstButton.left() - 6;
        drawTitleAndSubtitle(p, base, visual(QRect(textLeft, r.top(), textRight - textLeft, r.height())), r.top() + 9, r.top() + 29,
                             index.data(ServerListModel::ExpiredRole).toBool() ? pal.color(QPalette::BrightText) : text, muted,
                             index.data(Qt::DisplayRole).toString(), index.data(ServerListModel::SubtitleRole).toString());

        qreal angle = 0.0;
        const auto *listView = qobject_cast<const ServerListView *>(option.widget);
        if (!isSubscription) {
            // A plain group (Default, or one made by hand) has nothing to update from.
        } else if (listView != nullptr && listView->updatingAngle(index, &angle)) {
            // Updating: the icon turns and takes the accent colour so it is clear something is happening.
            const QRect box = visual(updateButtonRect(r));
            p->save();
            p->translate(box.center().x() + 1, box.center().y() + 1);
            p->rotate(angle);
            p->translate(-(box.center().x() + 1), -(box.center().y() + 1));
            drawLucide(p, QStringLiteral("refresh-cw"), box, accent, 15);
            p->restore();
        } else {
            drawRowButton(p, option, index, ServerListView::RowButton::Update, QStringLiteral("refresh-cw"), visual(updateButtonRect(r)), muted);
        }
        if (!picker) drawRowButton(p, option, index, ServerListView::RowButton::Test, QStringLiteral("zap"), visual(refreshButtonRect(r)), muted);
        const bool announcement = !picker && index.data(ServerListModel::AnnouncementUnseenRole).toBool();
        const QRect infoBox = visual(infoButtonRect(r));
        drawRowButton(p, option, index, ServerListView::RowButton::Info, picker ? QStringLiteral("zap") : QStringLiteral("info"), infoBox,
                      announcement ? accent : muted);
        if (announcement) {
            // A new announcement from the provider: a dot on the info button until the details are opened.
            p->setRenderHint(QPainter::Antialiasing, true);
            p->setPen(Qt::NoPen);
            p->setBrush(status.danger);
            p->drawEllipse(QPointF(infoBox.center().x() + (rtl ? -7 : 7), infoBox.center().y() - 7), 3.5, 3.5);
        }
        p->restore();
        return;
    }

    // Config row
    const QRect r = option.rect;
    const auto *model = index.model();
    const bool last = index.row() == model->rowCount(index.parent()) - 1;
    fillCard(p, r, header, false, last);
    // Hovered row rises a little (animated by the view).
    if (const auto *view = qobject_cast<const ServerListView *>(option.widget)) {
        if (const qreal lift = view->liftOf(index); lift > 0.0) p->translate(0, -2.5 * lift);
    }
    if (selected) fillCard(p, r, accentTint, false, last);
    else if (hovered) fillCard(p, r, hoverTint, false, last);

    // Yellow dot: the config the VPN uses (running or last used) and the one a click has selected to start next.
    // While something is connected the dot marks that config alone; a click elsewhere only selects. With nothing connected
    // it marks the selected config (the one that will start) or the last one used.
    const int connectedId = Engine::Lifecycle::RunningProfileId();
    const bool running = connectedId != Configs::NoProfileId
                             ? index.data(ServerListModel::ProfileIdRole).toInt() == connectedId
                             : index.data(ServerListModel::RunningRole).toBool() ||
                                   (selected && option.widget != nullptr && static_cast<const QAbstractItemView *>(option.widget)->currentIndex() == index);
    const auto traffic = index.data(ServerListModel::TrafficRole).toString();
    const auto *view = qobject_cast<const ServerListView *>(option.widget);
    const int lines = detailLines(view ? view->viewport()->width() : r.width(), view && view->showDetails());
    const int baseHeight = r.height() - lines * kDetailHeight;
    const bool separateLine = baseHeight > 50 && !traffic.isEmpty();
    const int badgeY = separateLine ? r.top() + 25 : r.center().y();
    if (running) {
        p->setPen(Qt::NoPen);
        p->setBrush(status.warning);
        p->drawEllipse(QPointF(rtl ? r.right() - 8 : r.left() + 8, badgeY), 3.5, 3.5);
    }

    // Flag badge
    const QRect badge = visual(QRect(r.left() + 16, badgeY - 14, 28, 28));
    const QString flag = index.data(ServerListModel::FlagRole).toString();
    p->setPen(Qt::NoPen);
    const qreal flagDpr = p->device() != nullptr ? p->device()->devicePixelRatioF() : 1.0;
    const QPixmap flagPm = flag.isEmpty() ? QPixmap() : flagPixmap(flag, badge.width(), flagDpr);
    if (flagPm.isNull()) {
        p->setBrush(accent);
        p->drawEllipse(badge);
        p->setBrush(Qt::white);
        p->drawEllipse(QRectF(badge).adjusted(7, 9, -7, -7));
    } else {
        p->drawPixmap(badge.topLeft(), flagPm);
        p->setBrush(Qt::NoBrush);
        p->setPen(QPen(sc.border, 1));
        p->drawEllipse(QRectF(badge).adjusted(0.5, 0.5, -0.5, -0.5));
    }

    const int textLeft = r.left() + 55;
    const QRect infoR = ServerItemDelegate::infoButtonRect(r);
    const bool picking = option.widget != nullptr && option.widget->property("picker").toBool();
    const QString latency = index.data(ServerListModel::LatencyTextRole).toString();
    QFont lat = base;
    lat.setPixelSize(12);
    const QRect latencyBox = ServerItemDelegate::latencyRect(r, base, latency, picking);
    const int textRight = latencyBox.left() - 2;

    const int top = r.top() + (traffic.isEmpty() ? (baseHeight - 50) / 2 : 0);
    drawTitleAndSubtitle(p, base, visual(QRect(textLeft, r.top(), textRight - textLeft, baseHeight)), top + 8, top + 27, text, muted,
                         index.data(Qt::DisplayRole).toString(), index.data(ServerListModel::SubtitleRole).toString(), separateLine ? QString() : traffic);
    if (separateLine) {
        // Use the entire bottom line, independent of the latency and protocol lengths.
        drawUsage(p, r.adjusted(12, 45 + lines * kDetailHeight, -12, -4), traffic, false);
    }

    if (lines) {
        const QString address = detailValue(index, ServerListModel::AddressRole);
        const QString exitText = exitLabel(index);
        const QFontMetrics metrics(p->font());
        const int width = qMax(0, textRight - textLeft);
        const int exitWidth = lines == 2 ? width : qMin(width / 2, metrics.horizontalAdvance(exitText) + 4);
        const int addressWidth = lines == 2 ? width : qMax(0, width - exitWidth - 14);
        const int align = Qt::AlignAbsolute | Qt::AlignVCenter | (rtl ? Qt::AlignRight : Qt::AlignLeft);
        const QRect endpoint(textLeft, top + 43, addressWidth, kDetailHeight);
        p->drawText(visual(endpoint), align | Qt::TextForceLeftToRight, metrics.elidedText(address, Qt::ElideMiddle, addressWidth));
        const QRect exitRect(textRight - exitWidth, endpoint.top() + (lines - 1) * kDetailHeight, exitWidth, kDetailHeight);
        p->drawText(visual(exitRect), align, metrics.elidedText(exitText, Qt::ElideMiddle, exitWidth));
    }

    if (!latency.isEmpty()) {
        QColor lc = muted;
        switch (index.data(ServerListModel::LatencyKindRole).toInt()) {
        case 1: lc = status.success; break;
        case 2: lc = status.warning; break;
        case 3: lc = status.danger; break;
        case 4: lc = accent; break;
        default: break;
        }
        p->setFont(lat);
        p->setPen(lc);
        p->drawText(visual(latencyBox), Qt::AlignTrailing | Qt::AlignVCenter, latency);
    }
    if (!picking)
        drawRowButton(p, option, index, ServerListView::RowButton::Test, QStringLiteral("zap"), visual(refreshButtonRect(r)), muted);
    drawRowButton(p, option, index, ServerListView::RowButton::Info, picking ? QStringLiteral("zap") : QStringLiteral("info"), visual(infoR), muted);

    if (!last) {
        p->setPen(QPen(line, 1));
        const auto separator = visual(r.adjusted(45, 0, -14, 0));
        p->drawLine(separator.bottomLeft(), separator.bottomRight());
    }
    p->restore();
}

// ---------------------------------------------------------------- view

ServerListView::ServerListView(QWidget *parent) : QTreeView(parent) {
    setObjectName(QStringLiteral("serverList"));
    setHeaderHidden(true);
    setRootIsDecorated(false);
    setIndentation(0);
    setExpandsOnDoubleClick(false);
    setMouseTracking(true);
    m_liftAnim = new QVariantAnimation(this);
    m_liftAnim->setDuration(140);
    m_liftAnim->setEasingCurve(QEasingCurve::OutCubic);
    m_liftAnim->setStartValue(0.0);
    m_liftAnim->setEndValue(1.0);
    connect(m_liftAnim, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) {
        m_lift = v.toReal();
        for (const auto &i : {m_hover, m_prev}) {
            if (i.isValid()) viewport()->update(visualRect(i).adjusted(-4, -6, 4, 6));
        }
    });
    setFrameShape(QFrame::NoFrame);
    setSelectionMode(QAbstractItemView::ExtendedSelection);
    setSelectionBehavior(QAbstractItemView::SelectRows);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // The page scrolls, not the list: the connect card above scrolls away with it.
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(this, &QTreeView::expanded, this, &ServerListView::fitHeight);
    connect(this, &QTreeView::collapsed, this, &ServerListView::fitHeight);
    setContextMenuPolicy(Qt::CustomContextMenu);
    setItemDelegate(new ServerItemDelegate(this));

    // Polls the updater: any way a subscription update starts (button, startup, schedule) makes its icon turn.
    m_spinTimer = new QTimer(this);
    m_spinTimer->setInterval(50);
    connect(m_spinTimer, &QTimer::timeout, this, [this] {
        auto *m = qobject_cast<ServerListModel *>(model());
        if (m == nullptr || !isVisible()) return;
        QSet<int> busy;
        for (int row = 0; row < m->rowCount(); ++row) {
            const int gid = m->groupIdAt(m->index(row, 0));
            if (Subscription::updater()->IsBusy(gid)) busy.insert(gid);
        }
        if (busy.isEmpty() && m_updating.isEmpty()) return;
        const auto finished = m_updating - busy;
        m_updating = busy;
        m_spin = std::fmod(m_spin + 30.0, 360.0);
        for (int row = 0; row < m->rowCount(); ++row) {
            const QModelIndex idx = m->index(row, 0);
            const int gid = m->groupIdAt(idx);
            if (busy.contains(gid) || finished.contains(gid)) viewport()->update(visualRect(idx));
        }
    });
    m_spinTimer->start();
}

bool ServerListView::updatingAngle(const QModelIndex &group, qreal *angle) const {
    auto *m = qobject_cast<ServerListModel *>(model());
    if (m == nullptr || !ServerListModel::isGroup(group) || !m_updating.contains(m->groupIdAt(group))) return false;
    *angle = m_spin;
    return true;
}

void ServerListView::expandGroup(int gid) {
    if (auto *m = qobject_cast<ServerListModel *>(model())) {
        if (const auto idx = m->indexOfGroup(gid); idx.isValid()) expand(idx);
    }
}

void ServerListView::keyPressEvent(QKeyEvent *event) {
    const auto previous = currentIndex();
    QTreeView::keyPressEvent(event);
    const auto current = currentIndex();
    if (!current.isValid() || current == previous) return;

    // The full-height tree cannot scroll itself. Reveal the row in the enclosing page.
    for (auto *parent = parentWidget(); parent; parent = parent->parentWidget()) {
        auto *area = qobject_cast<QScrollArea *>(parent);
        if (!area || !area->widget()) continue;
        const auto row = visualRect(current);
        const auto center = viewport()->mapTo(area->widget(), row.center());
        area->ensureVisible(center.x(), center.y(), 0, row.height() / 2 + 4);
        break;
    }
}

void ServerListView::setShowDetails(bool show) {
    if (m_showDetails == show) return;
    m_showDetails = show;
    scheduleDelayedItemsLayout();
    fitHeight();
}

void ServerListView::resizeEvent(QResizeEvent *event) {
    QTreeView::resizeEvent(event);
    if (profileHeight(event->oldSize().width(), m_showDetails) != profileHeight(event->size().width(), m_showDetails)) {
        scheduleDelayedItemsLayout();
        fitHeight();
    }
}

void ServerListView::mousePressEvent(QMouseEvent *event) {
    const QModelIndex idx = indexAt(event->pos());
    auto *m = qobject_cast<ServerListModel *>(model());
    if (!idx.isValid() || !m || event->button() != Qt::LeftButton) {
        QTreeView::mousePressEvent(event);
        return;
    }
    const auto button = buttonAt(idx, event->pos());
    const int gid = m->groupIdAt(idx);
    if (ServerListModel::isGroup(idx)) {
        if (button == RowButton::Update) {
            emit groupRefreshClicked(gid);
            return;
        }
        if (button == RowButton::Test) {
            emit groupTestClicked(gid);
            return;
        }
        if (button == RowButton::Info) {
            emit groupInfoClicked(gid);
            return;
        }
        // Opening or closing a group must not change what is selected: a click here is not on a config.
        // Collapsing deselects the rows it hides, so the selection is kept aside and put back as soon as its group is visible.
        m_toggling = true;
        setExpanded(idx, !isExpanded(idx));
        restoreKeptSelection();
        m_toggling = false;
        emit groupToggled(gid, isExpanded(idx));
        return;
    }
    // Testing a config must not select it, so the press stops here.
    if (button == RowButton::Test) {
        emit profileTestClicked(gid, idx.data(ServerListModel::ProfileIdRole).toInt());
        return;
    }
    QTreeView::mousePressEvent(event);
    if (button == RowButton::Info) {
        emit profileInfoClicked(gid, idx.data(ServerListModel::ProfileIdRole).toInt());
    }
}

qreal ServerListView::liftOf(const QModelIndex &index) const {
    if (index == m_hover) return m_lift;
    if (index == m_prev) return 1.0 - m_lift;
    return 0.0;
}

void ServerListView::hoverTo(const QModelIndex &index) {
    const QModelIndex target = (index.isValid() && !ServerListModel::isGroup(index)) ? index : QModelIndex();
    if (target == m_hover) return;
    m_prev = m_hover;
    m_hover = target;
    m_liftAnim->stop();
    m_liftAnim->start();
}

bool ServerListView::isButtonHovered(const QModelIndex &index, RowButton button) const {
    return button == m_button && index == m_buttonIndex;
}

ServerListView::RowButton ServerListView::buttonAt(const QModelIndex &index, const QPoint &pos) const {
    if (!index.isValid()) return RowButton::None;
    const bool group = ServerListModel::isGroup(index);
    const bool picker = property("picker").toBool();
    const QRect row = group ? visualRect(index).adjusted(0, kGroupGap, 0, 0) : visualRect(index);
    const QPoint logical = QStyle::visualPos(layoutDirection(), row, pos);
    if (ServerItemDelegate::infoButtonRect(row).contains(logical)) return RowButton::Info;
    if (picker) return RowButton::None;
    if (ServerItemDelegate::refreshButtonRect(row).contains(logical)) return RowButton::Test;
    if (group && index.data(ServerListModel::IsSubscriptionRole).toBool() && ServerItemDelegate::updateButtonRect(row).contains(logical))
        return RowButton::Update;
    return RowButton::None;
}

void ServerListView::hoverButton(const QModelIndex &index, RowButton button) {
    const QModelIndex target = button == RowButton::None ? QModelIndex() : index;
    if (target == m_buttonIndex && button == m_button) return;
    const QModelIndex previous = m_buttonIndex;
    m_buttonIndex = target;
    m_button = button;
    if (button == RowButton::None) viewport()->unsetCursor();
    else viewport()->setCursor(Qt::PointingHandCursor);
    for (const auto &i : {previous, target}) {
        if (i.isValid()) viewport()->update(visualRect(i).adjusted(-4, -6, 4, 6));
    }
}

void ServerListView::mouseMoveEvent(QMouseEvent *event) {
    const QModelIndex under = indexAt(event->pos());
    hoverTo(under);
    hoverButton(under, buttonAt(under, event->pos()));
    QTreeView::mouseMoveEvent(event);
}

void ServerListView::leaveEvent(QEvent *event) {
    hoverTo({});
    hoverButton({}, RowButton::None);
    QTreeView::leaveEvent(event);
}

void ServerListView::mouseDoubleClickEvent(QMouseEvent *event) {
    const QModelIndex idx = indexAt(event->pos());
    if (idx.isValid() && !ServerListModel::isGroup(idx) && event->button() == Qt::LeftButton) {
        // A quick second press on a row button is not a request to connect.
        if (buttonAt(idx, event->pos()) != RowButton::None) return;
        auto *m = qobject_cast<ServerListModel *>(model());
        emit profileActivated(m->groupIdAt(idx), idx.data(ServerListModel::ProfileIdRole).toInt());
        return;
    }
    // Group headers toggle on a single press; ignore the second one so it does not flip back.
    if (idx.isValid()) return;
    QTreeView::mouseDoubleClickEvent(event);
}

void ServerListView::rememberSelection() {
    auto *m = qobject_cast<ServerListModel *>(model());
    if (m == nullptr || selectionModel() == nullptr) return;
    int gid = -1;
    QList<int> ids;
    for (const QModelIndex &sel : selectionModel()->selectedRows()) {
        if (ServerListModel::isGroup(sel)) continue;
        const int g = m->groupIdAt(sel);
        if (gid < 0) gid = g;
        if (g == gid) ids << sel.data(ServerListModel::ProfileIdRole).toInt();
    }
    // Anything else (a group picked, a click on nothing) is a deliberate change: nothing to keep.
    m_keptGroup = gid;
    m_keptIds = ids;
}

void ServerListView::restoreKeptSelection() {
    auto *m = qobject_cast<ServerListModel *>(model());
    if (m == nullptr || m_keptIds.isEmpty() || !selectionModel()->selectedIndexes().isEmpty()) return;
    const QModelIndex group = m->indexOfGroup(m_keptGroup);
    if (!group.isValid() || !isExpanded(group)) return;
    bool first = true;
    for (const int pid : std::as_const(m_keptIds)) {
        const QModelIndex row = m->indexOfProfile(m_keptGroup, pid);
        if (!row.isValid()) continue;
        if (first) selectionModel()->setCurrentIndex(row, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
        else selectionModel()->select(row, QItemSelectionModel::Select | QItemSelectionModel::Rows);
        first = false;
    }
}

void ServerListView::setModel(QAbstractItemModel *m) {
    QTreeView::setModel(m);
    if (m == nullptr) return;
    connect(selectionModel(), &QItemSelectionModel::selectionChanged, this, [this] {
        if (!m_toggling) rememberSelection();
    });
    connect(m, &QAbstractItemModel::modelReset, this, &ServerListView::fitHeight);
    connect(m, &QAbstractItemModel::rowsInserted, this, &ServerListView::fitHeight);
    connect(m, &QAbstractItemModel::rowsRemoved, this, &ServerListView::fitHeight);
    connect(m, &QAbstractItemModel::layoutChanged, this, &ServerListView::fitHeight);
    fitHeight();
}

void ServerListView::fitHeight() {
    if (m_fitQueued) return;
    m_fitQueued = true;
    QMetaObject::invokeMethod(this, [this] {
        m_fitQueued = false;
        auto *m = model();
        if (m == nullptr) return;
        int total = 8;
        for (int row = 0; row < m->rowCount(); ++row) {
            const QModelIndex idx = m->index(row, 0);
            total += kGroupHeight;
            if (isExpanded(idx)) total += m->rowCount(idx) * profileHeight(viewport()->width(), m_showDetails);
        }
        setFixedHeight(total);
    }, Qt::QueuedConnection);
}
