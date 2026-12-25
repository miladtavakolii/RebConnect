#pragma once

#include <QHash>
#include <QWidget>

#include <functional>

#include "include/ui/split/TrafficMapView.h"

class QBoxLayout;
class QButtonGroup;
class QScrollArea;
class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

// The sidebar page: the map, and next to it the settings of the clicked card.
class TrafficMapPage : public QWidget {
    Q_OBJECT

public:
    struct VpnInfo {
        QString name;
        bool running = false;
        // False for groups, WireGuard-like and Xray profiles, which cannot be tied to one adapter.
        bool pinnable = true;
    };

    TrafficMapPage(std::function<VpnInfo()> vpnInfo, QWidget *parent = nullptr);

    void reload();
    void selectRule(int index);
    // The add dialog; card -1 makes a new one unless the user picks another there.
    bool openAdd(Configs::Split::Match kind, const QStringList &preset = {}, int card = -1);

signals:
    // Restart the running profile so the map takes effect.
    void applyRequested();

protected:
    void showEvent(QShowEvent *event) override;
    void hideEvent(QHideEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void addValues(const QStringList &values);
    void showMenu(int index, const QPoint &globalPos);
    void moveRule(int from, int to);
    void removeRule(int index);
    void undo();
    void apply();
    // remember: false for keystrokes, so undo steps over a whole rename.
    void commit(bool remember = true);
    void refresh();
    void refreshInspector();
    void placeInspector();
    [[nodiscard]] Configs::Split::Rule *current();
    static QList<TrafficAdapter> systemAdapters();
    // Reads the core's open connections off the UI thread, then draws them.
    void pollFlows();
    void showBalanceMenu();
    void routeLive(const QString &program, const QString &programPath, const QString &host, Configs::Split::Path path);
    [[nodiscard]] static QStringList balanceAdapters();

    std::function<VpnInfo()> m_vpnInfo;
    QList<Configs::Split::Rule> m_rules;
    QList<TrafficAdapter> m_adapters;
    int m_current = -1;
    bool m_dirty = false;
    bool m_polling = false;
    // Bytes each connection had carried at the last poll, for its speed.
    QHash<QString, qint64> m_bytes;
    qint64 m_polledAt = 0;
    QTimer *m_live;
    // Waits for the clicks to stop, so several choices reconnect once.
    QTimer *m_autoApply;
    QCheckBox *m_balance;
    QPushButton *m_balancePick;
    bool m_loading = false;
    QStringList m_history;
    QPushButton *m_undo;

    TrafficMapView *m_view;
    QBoxLayout *m_body;
    QScrollArea *m_side;
    bool m_narrow = false;
    QCheckBox *m_enabled;
    QPushButton *m_apply;
    QLabel *m_notice;
    QWidget *m_emptyPanel;
    QWidget *m_panel;
    QLineEdit *m_name;
    QCheckBox *m_ruleEnabled;
    QLabel *m_valuesTitle;
    QListWidget *m_values;
    QLineEdit *m_valueInput;
    QPushButton *m_pick;
    QButtonGroup *m_path;
    QComboBox *m_adapter;
    QTimer *m_poll;
};
