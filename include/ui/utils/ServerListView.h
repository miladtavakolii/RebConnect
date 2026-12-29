#pragma once

#include <QAbstractItemModel>
#include <QHash>
#include <QList>
#include <QSet>
#include <QStyledItemDelegate>
#include <QTreeView>
#include <memory>

namespace Configs {
    class Profile;
}

// Two levels: subscriptions (groups) on top, their configs underneath.
// Read-only view of the repos; the hidden profiles table stays the one the actions operate on.
class ServerListModel : public QAbstractItemModel {
    Q_OBJECT
public:
    enum Role {
        ProfileIdRole = Qt::UserRole, // same value as ProfilesTableModel::ProfileIdRole
        SubtitleRole,
        AddressRole,
        ExitIpRole,
        TrafficRole,
        LatencyTextRole,
        LatencyKindRole, // 0 none, 1 good, 2 slow, 3 failed, 4 info
        FlagRole,        // emoji flag, may be empty
        RunningRole,
        ExpiredRole,
        IsSubscriptionRole,
        AnnouncementUnseenRole, // the provider sent an announcement that has not been opened yet
    };

    explicit ServerListModel(QObject *parent = nullptr);

    QModelIndex index(int row, int column, const QModelIndex &parent = {}) const override;
    QModelIndex parent(const QModelIndex &child) const override;
    int rowCount(const QModelIndex &parent = {}) const override;
    int columnCount(const QModelIndex &parent = {}) const override { return 1; }
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

    // Re-reads the group list; keeps nothing, callers re-expand.
    void reloadGroups();
    // Re-reads every group's member list and repaints. Cheap when nothing moved.
    void syncAll();
    // Matches name, displayed address, type and exit IP, or an exact country code. Empty shows all.
    // Returns true only when the normalized filter changed and the groups were reloaded.
    bool setFilter(const QString &text);

    QModelIndex indexOfGroup(int gid) const;
    QModelIndex indexOfProfile(int gid, int profileId) const;
    int groupIdAt(const QModelIndex &index) const;

    static bool isGroup(const QModelIndex &index) { return index.isValid() && index.internalId() == 0; }

private:
    struct SearchKey {
        QString name, address, type, exitIp, country;
        bool matches(const QString &text) const;
    };

    const QList<int> &idsOf(int gid) const;
    QList<int> displayedOf(int gid) const;
    std::shared_ptr<Configs::Profile> profileOf(int id) const;

    QList<int> m_groups;
    QString m_filter;
    mutable QHash<int, QList<int>> m_ids;
    mutable QHash<int, std::shared_ptr<Configs::Profile>> m_cache;
    mutable QHash<int, SearchKey> m_searchKeys;
    mutable quint64 m_profilesRevision = 0, m_groupsRevision = 0, m_settingsRevision = 0;
};

class ServerItemDelegate : public QStyledItemDelegate {
    Q_OBJECT
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;

    bool helpEvent(QHelpEvent *event, QAbstractItemView *view, const QStyleOptionViewItem &option, const QModelIndex &index) override;

    // Hit areas inside a row's rect.
    static QRect refreshButtonRect(const QRect &row);
    // Left of the test button, on subscription headers.
    static QRect updateButtonRect(const QRect &row);
    static QRect infoButtonRect(const QRect &row);
    // Where a config row writes its latency or failure, before any right-to-left mirroring.
    static QRect latencyRect(const QRect &row, const QFont &font, const QString &text, bool picking);
};

class ServerListView : public QTreeView {
    Q_OBJECT
public:
    // The buttons on a row; a picker's test button sits in the Info slot.
    enum class RowButton { None, Update, Test, Info };
    bool isButtonHovered(const QModelIndex &index, RowButton button) const;
    explicit ServerListView(QWidget *parent = nullptr);

    void setShowDetails(bool show);
    bool showDetails() const { return m_showDetails; }
    void expandGroup(int gid);
    void setModel(QAbstractItemModel *model) override;
    // Sizes the view to all of its rows; the page around it scrolls.
    void fitHeight();
    // 0..1: how far a row has risen under the pointer (animated).
    qreal liftOf(const QModelIndex &index) const;
    // True while this group's subscription is being updated; angle is the refresh icon's turn in degrees.
    bool updatingAngle(const QModelIndex &group, qreal *angle) const;

signals:
    void groupRefreshClicked(int gid);
    void groupTestClicked(int gid);
    void groupInfoClicked(int gid);
    void groupToggled(int gid, bool expanded);
    void profileInfoClicked(int gid, int profileId);
    void profileTestClicked(int gid, int profileId);
    void profileActivated(int gid, int profileId);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    void hoverTo(const QModelIndex &index);
    RowButton buttonAt(const QModelIndex &index, const QPoint &pos) const;
    void hoverButton(const QModelIndex &index, RowButton button);
    QPersistentModelIndex m_buttonIndex;
    RowButton m_button = RowButton::None;
    bool m_showDetails = false;
    bool m_fitQueued = false;
    // Configs of a collapsed group that were selected, so opening it again restores them.
    QList<int> m_keptIds;
    int m_keptGroup = -1;
    bool m_toggling = false;
    void rememberSelection();
    void restoreKeptSelection();
    QSet<int> m_updating;
    qreal m_spin = 0.0;
    class QTimer *m_spinTimer = nullptr;
    QPersistentModelIndex m_hover, m_prev;
    qreal m_lift = 1.0;
    class QVariantAnimation *m_liftAnim = nullptr;
};
