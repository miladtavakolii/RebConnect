#pragma once

#include <QDialog>
#include <QSet>

#include "include/configs/SplitRouting.h"
#include "include/ui/split/TrafficMapView.h"

class QButtonGroup;
class QCheckBox;
class QComboBox;
class QLineEdit;
class QListWidget;
class QListWidgetItem;
class QPushButton;
class QTabBar;
class QWidget;

// One place to pick what to route: the programs running now and the sites being visited, plus anything typed.
class TrafficAddDialog : public QDialog {
    Q_OBJECT

public:
    struct Request {
        Configs::Split::Match match = Configs::Split::Match::Apps;
        // Values ticked from the start, e.g. the connection that was right-clicked.
        QStringList preset;
        // Card to grow; -1 asks for a new one.
        int card = -1;
        bool running = false;
        bool tun = false;
    };

    TrafficAddDialog(const Request &request, const QList<Configs::Split::Rule> &rules, const QList<TrafficAdapter> &adapters, QWidget *parent);

    [[nodiscard]] Configs::Split::Addition addition() const;
    [[nodiscard]] bool applyNow() const;

    // How a running program is written on a card: its name, or on macOS its whole .app folder.
    static QString ProgramValue(const QString &name, const QString &path);

private:
    struct Found {
        QString value;
        QString title;
        QString detail;
        QString iconSource; // program path, or site host
        bool active = false;
    };

    [[nodiscard]] Configs::Split::Match match() const;
    void switchKind();
    void poll();
    void merge(Configs::Split::Match kind, const QList<Found> &found);
    QListWidgetItem *put(const Found &found, bool checked, int row = -1);
    void addTyped();
    void browse();
    void applyFilter();
    void updateState();
    [[nodiscard]] QStringList checked() const;
    [[nodiscard]] QString cardHolding(const QString &value) const;

    Request m_request;
    QList<Configs::Split::Rule> m_rules;
    QList<Found> m_found[2];
    QSet<QString> m_checked[2];
    bool m_polling = false;
    bool m_filling = false;
    Qt::CheckState m_pressedState = Qt::Unchecked;

    QTabBar *m_tabs;
    QLineEdit *m_input;
    QPushButton *m_browse;
    QListWidget *m_list;
    QWidget *m_newCard;
    QComboBox *m_card;
    QButtonGroup *m_path;
    QComboBox *m_adapter;
    QCheckBox *m_apply;
    QWidget *m_tunNote;
    QPushButton *m_add;
};
