#pragma once

#include <QWidget>

#include "include/configs/SplitRouting.h"

struct TrafficAdapter {
    QString name;
    QString kind;
    QString address;
    bool connected = true;
    bool wireless = false;

    bool operator==(const TrafficAdapter &) const = default;
};

// Where some of that traffic goes.
struct TrafficDestination {
    QString host;
    QStringList ids; // the connections, for closing them
    qint64 speed = 0;
};

// Traffic the core is carrying right now: one program, one way, one adapter.
struct TrafficFlow {
    // The card that claims it, or -1.
    int card = -1;
    QString program; // empty when the core could not tell
    QString programPath;
    Configs::Split::Path path = Configs::Split::Path::Direct;
    QString adapter; // empty when the system chose it
    int connections = 0;
    qint64 speed = 0; // bytes per second, both directions
    QList<TrafficDestination> destinations;
};

// The graph: what sends traffic on the left, the way it travels in the middle, the adapter it leaves by on the right.
// Only what is configured or actually happening is drawn.
class TrafficMapView : public QWidget {
    Q_OBJECT

public:
    struct State {
        QList<Configs::Split::Rule> rules;
        QList<TrafficAdapter> adapters;
        QString vpnName;
        bool enabled = true;
        bool running = false;
        // Adapters taking turns; empty when load balancing is off.
        QStringList balanced;
        // Where the plain "Direct" and "Through VPN" ways are wired; empty follows the system.
        QString directAdapter;
        QString vpnAdapter;
        // Ways added by hand, shown before anything uses them.
        QList<QPair<Configs::Split::Path, QString>> ways;
        // What each "#<id>" way is called, and the ones whose server is not answering.
        QHash<QString, QString> locations;
        QStringList broken;
    };

    explicit TrafficMapView(QWidget *parent = nullptr);

    void setData(const State &state);
    void setFlows(const QList<TrafficFlow> &flows);
    void select(int index);
    [[nodiscard]] QSize sizeHint() const override;

signals:
    void ruleClicked(int index);
    void ruleActivated(int index);
    void ruleMoved(int from, int to);
    void ruleRemoveRequested(int index);
    // index -1: asked on the empty canvas or the "add" card.
    void menuRequested(int index, const QPoint &globalPos);
    // host empty: the whole program.
    void routeRequested(const QString &program, const QString &programPath, const QString &host, Configs::Split::Path path);
    void closeRequested(const QStringList &ids);
    // Every card and all other traffic on one way moves to another adapter.
    void wayRewired(Configs::Split::Path path, const QString &from, const QString &to);
    // A running program (host empty) or one of its destinations was dragged onto a way or an adapter.
    void liveDropped(const QString &program, const QString &programPath, const QString &host, Configs::Split::Path path,
                     const QString &adapter);
    void addWayRequested(const QPoint &globalPos);
    void wayMenuRequested(Configs::Split::Path path, const QString &adapter, const QPoint &globalPos);
    void liveMenuRequested(const QString &program, const QString &programPath, const QString &host, const QPoint &globalPos);
    // The user dragged a rule's wire onto a lane or an adapter.
    void ruleRewired(int index, Configs::Split::Path path, const QString &adapter);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    struct Lane {
        Configs::Split::Path path;
        QString adapter;
        QRectF box;
        qint64 speed = 0;
    };
    struct Program {
        QString name;
        QString path;
        int connections = 0;
        qint64 speed = 0;
        QList<TrafficFlow> flows;
        // What the map refuses it: the whole program, or these destinations of its.
        bool wholeBlocked = false;
        bool allBlocked = false;
        QStringList blockedHosts;
        // Where its own rules send it, drawn even before a connection goes that way.
        QList<QPair<Configs::Split::Path, QString>> ways;
        QRectF box;   // the header, where the wires start
        QRectF frame; // the header and, when open, its connections
    };
    // One destination of the open program; host empty is the "all of it" row.
    struct Row {
        QString host;
        Configs::Split::Path path = Configs::Split::Path::Direct;
        QString adapter;
        QStringList ids;
        qint64 speed = 0;
        QRectF box;
    };
    struct Exit {
        QString name; // empty: the system's choice
        QRectF box;
        qint64 speed = 0;
    };

    enum class Grab { None, Card, Way, Live };

    void relayout();
    // What concerns particular programs is shown on those programs; the column is for sites for everyone.
    [[nodiscard]] bool hidden(const Configs::Split::Rule &rule) const;
    // What one program or card uses, so the rest can fade. Empty when nothing is singled out.
    struct Focus {
        bool active = false;
        QSet<int> lanes, exits, cards;
        QString program;
    };
    [[nodiscard]] Focus focus() const;
    [[nodiscard]] QString fallback(Configs::Split::Path path) const;
    [[nodiscard]] int wayAt(const QPointF &point) const;
    [[nodiscard]] qreal zoom() const;
    [[nodiscard]] QPointF logical(const QPointF &pos) const;
    [[nodiscard]] QPointF port(const QRectF &box, bool right) const;
    [[nodiscard]] int ruleAt(const QPointF &point) const;
    [[nodiscard]] int programAt(const QPointF &point) const;
    [[nodiscard]] int rowAt(const QPointF &point) const;
    // The VPN, Direct, Block and close buttons under a row's name.
    [[nodiscard]] static QRectF buttonBox(const QRectF &row, int button);
    [[nodiscard]] int buttonAt(const QRectF &row, const QPointF &point) const;
    [[nodiscard]] int laneIndex(Configs::Split::Path path, const QString &adapter) const;
    [[nodiscard]] int exitIndex(Configs::Split::Path path, const QString &adapter) const;
    // The adapter a way really uses: its own, the one it is wired to, or the only one there is.
    [[nodiscard]] QString resolved(Configs::Split::Path path, const QString &adapter) const;
    // While a card is dragged inside its own column it changes place; anywhere else it is being wired.
    [[nodiscard]] bool reordering() const;
    [[nodiscard]] int dropIndex() const;

    State m_state;
    QList<TrafficFlow> m_flows;

    QList<QRectF> m_ruleBoxes;
    QRectF m_addBox;
    QList<Program> m_programs;
    bool m_open = false;
    QString m_openName;
    QList<Row> m_rows;
    int m_hiddenRows = 0;
    qreal m_nowY = 0;
    qreal m_columnRight = 0;
    QList<Lane> m_lanes;
    QRectF m_addWayBox;
    // What the pressed mouse button holds.
    Grab m_grab = Grab::None;
    Configs::Split::Path m_grabPath = Configs::Split::Path::Direct;
    QString m_grabAdapter;
    QString m_grabProgram;
    QString m_grabProgramPath;
    QString m_grabHost;
    QPointF m_grabFrom;
    QList<Exit> m_exits;
    QSizeF m_size;

    int m_selected = -1;
    int m_pressed = -1;
    bool m_dragging = false;
    QPointF m_pressAt;
    QPointF m_dragTo;
};
