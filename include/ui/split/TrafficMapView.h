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

// The graph: rules on the left, the way they travel in the middle, the adapter they leave by on the right.
class TrafficMapView : public QWidget {
    Q_OBJECT

public:
    explicit TrafficMapView(QWidget *parent = nullptr);

    void setData(const QList<Configs::Split::Rule> &rules, const QList<TrafficAdapter> &adapters, const QString &vpnName, bool enabled);
    void select(int index);
    [[nodiscard]] QSize sizeHint() const override;

signals:
    void ruleClicked(int index);
    void ruleActivated(int index);
    void ruleMoved(int from, int to);
    void ruleRemoveRequested(int index);
    // index -1: asked on the empty canvas or the "add" card.
    void menuRequested(int index, const QPoint &globalPos);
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
    };

    void relayout();
    [[nodiscard]] qreal zoom() const;
    [[nodiscard]] QPointF logical(const QPointF &pos) const;
    [[nodiscard]] QPointF port(const QRectF &box, bool right) const;
    [[nodiscard]] int ruleAt(const QPointF &point) const;
    // While a card is dragged inside its own column it changes place; anywhere else it is being wired.
    [[nodiscard]] bool reordering() const;
    [[nodiscard]] int dropIndex() const;

    QList<Configs::Split::Rule> m_rules;
    QList<TrafficAdapter> m_adapters;
    QString m_vpnName;
    bool m_enabled = true;

    QList<QRectF> m_ruleBoxes;
    QRectF m_restBox;
    QRectF m_addBox;
    QList<Lane> m_lanes;
    // Same order as m_adapters, then "automatic" last.
    QList<QRectF> m_adapterBoxes;
    QSizeF m_size;

    int m_selected = -1;
    int m_pressed = -1;
    bool m_dragging = false;
    QPointF m_pressAt;
    QPointF m_dragTo;
};
