#pragma once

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

signals:
    // Restart the running profile so the map takes effect.
    void applyRequested();

protected:
    void showEvent(QShowEvent *event) override;
    void hideEvent(QHideEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void addRule(Configs::Split::Rule rule);
    void addValues(const QStringList &values);
    void commit();
    void refresh();
    void refreshInspector();
    void placeInspector();
    [[nodiscard]] Configs::Split::Rule *current();
    static QList<TrafficAdapter> systemAdapters();

    std::function<VpnInfo()> m_vpnInfo;
    QList<Configs::Split::Rule> m_rules;
    QList<TrafficAdapter> m_adapters;
    int m_current = -1;
    bool m_dirty = false;
    bool m_loading = false;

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
