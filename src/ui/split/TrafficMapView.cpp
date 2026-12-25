#include "include/ui/split/TrafficMapView.h"

#include "include/ui/utils/LucideIcon.h"
#include "include/ui/utils/ShellColors.h"

#include <QApplication>
#include <QContextMenuEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

using Configs::Split::Match;
using Configs::Split::Path;
using Configs::Split::Rule;

namespace {
    constexpr qreal kMargin = 18, kHeader = 26, kGap = 14;
    constexpr qreal kRuleH = 66, kLaneH = 56, kAdapterH = 66, kAddH = 40;
    // Column widths and the gap between columns stretch between these as the window allows.
    constexpr qreal kRuleMin = 168, kRuleMax = 290;
    constexpr qreal kLaneMin = 146, kLaneMax = 220;
    constexpr qreal kAdapterMin = 158, kAdapterMax = 260;
    constexpr qreal kGapMin = 32, kGapMax = 130;
    constexpr qreal kContentMin = kRuleMin + kLaneMin + kAdapterMin + 2 * kGapMin;
    constexpr qreal kContentMax = kRuleMax + kLaneMax + kAdapterMax + 2 * kGapMax;
    // Past this width everything is also drawn a little larger.
    constexpr qreal kZoomFrom = 1100, kZoomMax = 1.3;

    QColor pathColor(Path path) {
        if (path == Path::Vpn) return QColor(0x3B, 0x9E, 0xFF);
        if (path == Path::Block) return QColor(0xFF, 0x5C, 0x5C);
        return QColor(0x34, 0xC7, 0x7B);
    }

    QPainterPath wire(const QPointF &from, const QPointF &to) {
        QPainterPath path(from);
        const qreal bend = qMax<qreal>(36, (to.x() - from.x()) / 2);
        path.cubicTo(from + QPointF(bend, 0), to - QPointF(bend, 0), to);
        return path;
    }

    void card(QPainter &p, const QRectF &box, const QColor &fill, const QColor &border, qreal width = 1) {
        p.setPen(QPen(border, width));
        p.setBrush(fill);
        p.drawRoundedRect(box, 10, 10);
    }

    void text(QPainter &p, const QRectF &box, const QString &value, const QColor &color, int pixels, bool bold = false) {
        auto font = p.font();
        font.setPixelSize(pixels);
        font.setBold(bold);
        p.setFont(font);
        p.setPen(color);
        p.drawText(box, Qt::AlignVCenter | Qt::AlignLeft | Qt::TextSingleLine,
                   QFontMetricsF(font).elidedText(value, Qt::ElideRight, box.width()));
    }

    void icon(QPainter &p, const QString &name, const QColor &color, const QPointF &at) {
        p.drawPixmap(at, Lucide::pixmap(name, color, 18, p.device()->devicePixelRatioF()));
    }
}

TrafficMapView::TrafficMapView(QWidget *parent) : QWidget(parent) {
    setMouseTracking(true);
    setFocusPolicy(Qt::ClickFocus);
    setLayoutDirection(Qt::LeftToRight);
    // Narrower than this scrolls sideways: text is never shrunk to fit.
    setMinimumWidth(qCeil(kContentMin + 2 * kMargin));
    relayout();
}

void TrafficMapView::setData(const QList<Rule> &rules, const QList<TrafficAdapter> &adapters, const QString &vpnName, bool enabled) {
    m_rules = rules;
    m_adapters = adapters;
    m_vpnName = vpnName;
    m_enabled = enabled;
    if (m_selected >= m_rules.size()) m_selected = -1;
    relayout();
}

void TrafficMapView::select(int index) {
    m_selected = index;
    update();
}

void TrafficMapView::relayout() {
    const qreal available = qMax(width() / zoom() - 2 * kMargin, kContentMin);
    const qreal t = qBound<qreal>(0, (available - kContentMin) / (kContentMax - kContentMin), 1);
    const auto stretch = [t](qreal low, qreal high) { return low + (high - low) * t; };
    const qreal ruleW = stretch(kRuleMin, kRuleMax), laneW = stretch(kLaneMin, kLaneMax),
                adapterW = stretch(kAdapterMin, kAdapterMax), gap = stretch(kGapMin, kGapMax);
    const qreal used = ruleW + laneW + adapterW + 2 * gap;
    const qreal x1 = kMargin + qMax<qreal>(0, available - used) / 2, x2 = x1 + ruleW + gap, x3 = x2 + laneW + gap;
    m_ruleBoxes.clear();
    qreal y = kMargin + kHeader;
    for (int i = 0; i < m_rules.size(); ++i, y += kRuleH + kGap) m_ruleBoxes << QRectF(x1, y, ruleW, kRuleH);
    m_addBox = QRectF(x1, y, ruleW, kAddH);
    y += kAddH + kGap;
    m_restBox = QRectF(x1, y, ruleW, kRuleH);

    m_lanes.clear();
    for (const auto &rule : std::as_const(m_rules)) {
        // A blocked rule never reaches an adapter, so there is one lane for all of them.
        const auto adapter = rule.path == Path::Block ? QString() : rule.adapter;
        const bool known = std::any_of(m_lanes.cbegin(), m_lanes.cend(), [&](const Lane &lane) { return lane.path == rule.path && lane.adapter == adapter; });
        if (!known) m_lanes.append({rule.path, adapter, {}});
    }
    // The three ways are always there to drop a wire on.
    for (const auto path : {Path::Vpn, Path::Direct, Path::Block}) {
        const bool known = std::any_of(m_lanes.cbegin(), m_lanes.cend(), [&](const Lane &lane) { return lane.path == path && lane.adapter.isEmpty(); });
        if (!known) m_lanes.append({path, {}, {}});
    }
    std::stable_sort(m_lanes.begin(), m_lanes.end(), [](const Lane &a, const Lane &b) { return int(a.path) < int(b.path); });
    qreal laneY = kMargin + kHeader;
    for (auto &lane : m_lanes) {
        lane.box = QRectF(x2, laneY, laneW, kLaneH);
        laneY += kLaneH + kGap;
    }

    m_adapterBoxes.clear();
    qreal adapterY = kMargin + kHeader;
    for (int i = 0; i <= m_adapters.size(); ++i, adapterY += kAdapterH + kGap) m_adapterBoxes << QRectF(x3, adapterY, adapterW, kAdapterH);

    m_size = QSizeF(x3 + adapterW + kMargin, std::max({m_restBox.bottom(), laneY, adapterY}) + kMargin);
    updateGeometry();
    setMinimumHeight(qRound(m_size.height() * zoom()));
    update();
}

qreal TrafficMapView::zoom() const {
    return qBound<qreal>(1, width() / kZoomFrom, kZoomMax);
}

QSize TrafficMapView::sizeHint() const {
    return {qCeil(kContentMin + 2 * kMargin), qCeil(m_size.height())};
}

void TrafficMapView::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    relayout();
}

QPointF TrafficMapView::logical(const QPointF &pos) const {
    return pos / zoom();
}

QPointF TrafficMapView::port(const QRectF &box, bool right) const {
    return {right ? box.right() : box.left(), box.center().y()};
}

int TrafficMapView::ruleAt(const QPointF &point) const {
    for (int i = 0; i < m_ruleBoxes.size(); ++i) {
        if (m_ruleBoxes[i].adjusted(0, 0, 10, 0).contains(point)) return i;
    }
    return -1;
}

void TrafficMapView::paintEvent(QPaintEvent *) {
    const auto c = ShellColors::from(qApp->palette());
    QPainter p(this);
    p.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);

    // Dotted grid, so the canvas reads as a map rather than a form.
    p.setPen(QPen(ShellColors::mix(c.window, c.text, 0.12), 1.4));
    for (int x = 8; x < width(); x += 22) {
        for (int y = 8; y < height(); y += 22) p.drawPoint(x, y);
    }
    p.scale(zoom(), zoom());

    text(p, {m_restBox.left(), kMargin - 6, m_restBox.width(), 22}, tr("Traffic"), c.muted, 12, true);
    text(p, {m_lanes.first().box.left(), kMargin - 6, m_lanes.first().box.width(), 22}, tr("How it travels"), c.muted, 12, true);
    text(p, {m_adapterBoxes.first().left(), kMargin - 6, m_adapterBoxes.first().width(), 22}, tr("Leaves through"), c.muted, 12, true);

    const auto laneOf = [this](const Rule &rule) {
        const auto adapter = rule.path == Path::Block ? QString() : rule.adapter;
        for (int i = 0; i < m_lanes.size(); ++i) {
            if (m_lanes[i].path == rule.path && m_lanes[i].adapter == adapter) return i;
        }
        return 0;
    };
    const auto adapterOf = [this](const QString &name) {
        for (int i = 0; i < m_adapters.size(); ++i) {
            if (m_adapters[i].name == name) return i;
        }
        return int(m_adapters.size());
    };

    // Wires first, the selected rule's last so it lies on top.
    QList<int> order;
    for (int i = 0; i < m_rules.size(); ++i) {
        if (i != m_selected) order << i;
    }
    if (m_selected >= 0) order << m_selected;
    for (const int i : std::as_const(order)) {
        const auto &rule = m_rules[i];
        const bool live = m_enabled && rule.enabled && !rule.values.isEmpty();
        auto color = live ? pathColor(rule.path) : c.border;
        if (m_selected >= 0 && i != m_selected) color.setAlphaF(0.3);
        QPen pen(color, i == m_selected ? 3 : 2);
        if (!live) pen.setStyle(Qt::DashLine);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        const auto &lane = m_lanes[laneOf(rule)];
        p.drawPath(wire(port(m_ruleBoxes[i], true), port(lane.box, false)));
        if (rule.path != Path::Block) p.drawPath(wire(port(lane.box, true), port(m_adapterBoxes[adapterOf(rule.adapter)], false)));
    }
    p.setPen(QPen(c.border, 1.5, Qt::DotLine));
    p.setBrush(Qt::NoBrush);
    p.drawPath(wire(port(m_restBox, true), port(m_adapterBoxes.last(), false)));

    for (int i = 0; i < m_rules.size(); ++i) {
        const auto &rule = m_rules[i];
        const auto &box = m_ruleBoxes[i];
        const bool live = m_enabled && rule.enabled;
        const auto color = live ? pathColor(rule.path) : c.muted;
        card(p, box, c.surface, i == m_selected ? c.text : ShellColors::mix(c.border, color, 0.45), i == m_selected ? 2 : 1);
        icon(p, rule.match == Match::Apps ? "layout-dashboard" : "globe", color, box.topLeft() + QPointF(12, 14));
        text(p, {box.left() + 40, box.top() + 10, box.width() - 52, 22}, rule.name, live ? c.text : c.muted, 14, true);
        QStringList shown;
        for (const auto &value : rule.values) shown << Configs::Split::DisplayValue(value);
        const auto summary = shown.isEmpty() ? tr("Nothing added yet") : shown.join(QStringLiteral(", "));
        text(p, {box.left() + 40, box.top() + 34, box.width() - 52, 20}, rule.enabled ? summary : tr("Off · %1").arg(summary), c.muted, 12);
        p.setPen(QPen(c.window, 2));
        p.setBrush(color);
        p.drawEllipse(port(box, true), 6, 6);
    }

    p.setPen(QPen(c.border, 1.5, Qt::DashLine));
    p.setBrush(c.window);
    p.drawRoundedRect(m_addBox, 10, 10);
    icon(p, "plus", c.muted, m_addBox.topLeft() + QPointF(12, 11));
    text(p, {m_addBox.left() + 40, m_addBox.top(), m_addBox.width() - 48, kAddH}, tr("Add apps or sites"), c.muted, 13, true);

    card(p, m_restBox, c.window, c.border);
    icon(p, "layers", c.muted, m_restBox.topLeft() + QPointF(12, 14));
    text(p, {m_restBox.left() + 40, m_restBox.top() + 10, m_restBox.width() - 52, 22}, tr("Everything else"), c.text, 14, true);
    text(p, {m_restBox.left() + 40, m_restBox.top() + 34, m_restBox.width() - 52, 20}, tr("Follows the Routing page"), c.muted, 12);

    for (const auto &lane : std::as_const(m_lanes)) {
        const auto color = pathColor(lane.path);
        card(p, lane.box, ShellColors::mix(c.window, color, 0.14), ShellColors::mix(c.window, color, 0.6));
        const auto title = lane.path == Path::Vpn ? tr("Through VPN") : lane.path == Path::Direct ? tr("Direct") : tr("Blocked");
        // Two lanes of one way differ only in the adapter, so it leads the second line.
        const auto detail = !lane.adapter.isEmpty()   ? tr("only via %1").arg(lane.adapter)
                            : lane.path == Path::Vpn ? (m_vpnName.isEmpty() ? tr("the running profile") : m_vpnName)
                            : lane.path == Path::Direct ? tr("no VPN") : tr("never leaves");
        icon(p, lane.path == Path::Vpn ? "shield-check" : lane.path == Path::Direct ? "zap" : "ban", color, lane.box.topLeft() + QPointF(12, 18));
        text(p, {lane.box.left() + 40, lane.box.top() + 7, lane.box.width() - 50, 22}, title, c.text, 14, true);
        text(p, {lane.box.left() + 40, lane.box.top() + 29, lane.box.width() - 50, 20}, detail, c.muted, 12);
    }

    for (int i = 0; i <= m_adapters.size(); ++i) {
        const auto &box = m_adapterBoxes[i];
        const bool automatic = i == m_adapters.size();
        const bool connected = automatic || m_adapters[i].connected;
        card(p, box, c.surface, connected ? c.border : pathColor(Path::Block));
        icon(p, automatic ? "route" : m_adapters[i].wireless ? "wifi" : "network", connected ? c.text : pathColor(Path::Block),
             box.topLeft() + QPointF(12, 14));
        text(p, {box.left() + 40, box.top() + 10, box.width() - 50, 22}, automatic ? tr("Automatic") : m_adapters[i].name, c.text, 14, true);
        const auto detail = automatic ? tr("whatever the system prefers")
                            : connected ? QStringLiteral("%1 · %2").arg(m_adapters[i].kind, m_adapters[i].address)
                                        : tr("Not connected");
        text(p, {box.left() + 40, box.top() + 34, box.width() - 50, 20}, detail, c.muted, 12);
    }

    if (m_dragging && reordering()) {
        const int to = dropIndex();
        const qreal lineY = (to < m_ruleBoxes.size() ? m_ruleBoxes[to].top() : m_addBox.top()) - kGap / 2;
        p.setPen(QPen(c.accent, 3));
        p.drawLine(QPointF(m_restBox.left(), lineY), QPointF(m_restBox.right(), lineY));
        auto ghost = m_ruleBoxes[m_pressed].translated(0, m_dragTo.y() - logical(m_pressAt).y());
        card(p, ghost, ShellColors::mix(c.surface, c.accent, 0.18), c.accent, 1.5);
        text(p, {ghost.left() + 40, ghost.top(), ghost.width() - 52, ghost.height()}, m_rules[m_pressed].name, c.text, 14, true);
    } else if (m_dragging) {
        p.setPen(QPen(c.accent, 2.5, Qt::DashLine));
        p.setBrush(Qt::NoBrush);
        p.drawPath(wire(port(m_ruleBoxes[m_pressed], true), m_dragTo));
    }
}

bool TrafficMapView::reordering() const {
    return m_dragTo.x() <= m_restBox.right() + 12;
}

// The place the dragged card takes, counted before it is taken out.
int TrafficMapView::dropIndex() const {
    int to = 0;
    while (to < m_ruleBoxes.size() && m_ruleBoxes[to].center().y() < m_dragTo.y()) ++to;
    return to;
}

void TrafficMapView::mousePressEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) return;
    m_pressAt = event->position();
    if (m_addBox.contains(logical(m_pressAt))) {
        m_pressed = -1;
        emit menuRequested(-1, event->globalPosition().toPoint());
        return;
    }
    m_pressed = ruleAt(logical(m_pressAt));
    m_selected = m_pressed;
    update();
    emit ruleClicked(m_pressed);
}

void TrafficMapView::mouseMoveEvent(QMouseEvent *event) {
    if (m_pressed >= 0 && (event->buttons() & Qt::LeftButton)) {
        if (!m_dragging && (event->position() - m_pressAt).manhattanLength() < QApplication::startDragDistance()) return;
        m_dragging = true;
        m_dragTo = logical(event->position());
        setCursor(Qt::ClosedHandCursor);
        update();
        return;
    }
    const auto at = logical(event->position());
    setCursor(ruleAt(at) >= 0 ? Qt::OpenHandCursor : m_addBox.contains(at) ? Qt::PointingHandCursor : Qt::ArrowCursor);
}

void TrafficMapView::mouseReleaseEvent(QMouseEvent *event) {
    const int index = m_pressed;
    const bool dragged = m_dragging;
    m_dragTo = logical(event->position());
    m_pressed = -1;
    m_dragging = false;
    setCursor(Qt::ArrowCursor);
    update();
    if (!dragged || index < 0 || index >= m_rules.size()) return;
    if (reordering()) {
        int to = dropIndex();
        if (to > index) --to;
        if (to != index) emit ruleMoved(index, to);
        return;
    }
    const auto at = m_dragTo;
    for (const auto &lane : std::as_const(m_lanes)) {
        if (lane.box.contains(at)) {
            emit ruleRewired(index, lane.path, lane.adapter);
            return;
        }
    }
    for (int i = 0; i < m_adapterBoxes.size(); ++i) {
        if (!m_adapterBoxes[i].contains(at)) continue;
        const auto path = m_rules[index].path == Path::Block ? Path::Direct : m_rules[index].path;
        emit ruleRewired(index, path, i < m_adapters.size() ? m_adapters[i].name : QString());
        return;
    }
}

void TrafficMapView::mouseDoubleClickEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) return;
    if (const int index = ruleAt(logical(event->position())); index >= 0) {
        m_pressed = -1;
        emit ruleActivated(index);
    }
}

void TrafficMapView::contextMenuEvent(QContextMenuEvent *event) {
    const int index = ruleAt(logical(event->pos()));
    if (index >= 0) {
        m_selected = index;
        update();
        emit ruleClicked(index);
    }
    emit menuRequested(index, event->globalPos());
}

void TrafficMapView::keyPressEvent(QKeyEvent *event) {
    if ((event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace) && m_selected >= 0) {
        emit ruleRemoveRequested(m_selected);
        return;
    }
    QWidget::keyPressEvent(event);
}
