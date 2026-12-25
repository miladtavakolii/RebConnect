#include "include/ui/split/TrafficMapView.h"

#include "include/ui/utils/LucideIcon.h"
#include "include/ui/utils/ProcessIcon.h"
#include "include/ui/utils/ShellColors.h"

#include <QApplication>
#include <QContextMenuEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QLocale>
#include <QPainterPath>
#include <QtMath>

using Configs::Split::Match;
using Configs::Split::Path;
using Configs::Split::Rule;

namespace {
    constexpr qreal kMargin = 18, kHeader = 26, kGap = 14;
    constexpr qreal kRuleH = 66, kLaneH = 56, kAdapterH = 66, kAddH = 40, kProgramH = 50;
    constexpr int kShownPrograms = 8, kShownRows = 14;
    constexpr qreal kRowH = 50;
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

    QString speedText(qint64 bytes) {
        return QStringLiteral("%1/s").arg(QLocale().formattedDataSize(bytes, 1, QLocale::DataSizeTraditionalFormat));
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

void TrafficMapView::setData(const State &state) {
    m_state = state;
    if (m_selected >= m_state.rules.size()) m_selected = -1;
    relayout();
}

void TrafficMapView::setFlows(const QList<TrafficFlow> &flows) {
    m_flows = flows;
    // Cards must not move under a drag.
    if (!m_dragging) relayout();
}

void TrafficMapView::select(int index) {
    m_selected = index;
    update();
}

QString TrafficMapView::fallback(Path path) const {
    return path == Path::Vpn ? m_state.vpnAdapter : path == Path::Direct ? m_state.directAdapter : QString();
}

QString TrafficMapView::resolved(Path path, const QString &adapter) const {
    const bool location = adapter.startsWith(u'#');
    if (!adapter.isEmpty() && !location) return adapter;
    // A location is reached however the system sees fit; the wiring is the main VPN's own.
    if (const auto wired = fallback(path); !location && !wired.isEmpty()) return wired;
    QString only;
    for (const auto &it : m_state.adapters) {
        if (!it.connected) continue;
        if (!only.isEmpty()) return {};
        only = it.name;
    }
    return only;
}

int TrafficMapView::laneIndex(Path path, const QString &adapter) const {
    for (int i = 0; i < m_lanes.size(); ++i) {
        if (m_lanes[i].path == path && m_lanes[i].adapter == (path == Path::Block ? QString() : adapter)) return i;
    }
    return -1;
}

int TrafficMapView::exitIndex(Path path, const QString &adapter) const {
    const auto name = resolved(path, adapter);
    for (int i = 0; i < m_exits.size(); ++i) {
        if (m_exits[i].name == name) return i;
    }
    return -1;
}

TrafficMapView::Focus TrafficMapView::focus() const {
    Focus f;
    const auto use = [&](Path path, const QString &adapter) {
        const int lane = laneIndex(path, adapter);
        if (lane < 0) return;
        f.lanes.insert(lane);
        if (path == Path::Block) return;
        if (const int exit = exitIndex(path, adapter); exit >= 0) f.exits.insert(exit);
    };
    if (m_open) {
        for (const auto &program : m_programs) {
            if (program.name != m_openName) continue;
            f.active = true;
            f.program = m_openName;
            if (program.allBlocked) {
                use(Path::Block, {});
                continue;
            }
            for (const auto &[path, adapter] : program.ways) use(path, adapter);
            for (const auto &flow : program.flows) {
                use(flow.path, flow.adapter);
                if (flow.card >= 0) f.cards.insert(flow.card);
            }
        }
    } else if (m_selected >= 0 && m_selected < m_state.rules.size()) {
        f.active = true;
        f.cards.insert(m_selected);
        bool live = false;
        for (const auto &flow : m_flows) {
            if (flow.card != m_selected) continue;
            live = true;
            use(flow.path, flow.adapter);
        }
        if (!live) use(m_state.rules[m_selected].path, m_state.rules[m_selected].adapter);
    }
    return f;
}

bool TrafficMapView::hidden(const Configs::Split::Rule &rule) const {
    return rule.match == Match::Apps || !rule.apps.isEmpty();
}

void TrafficMapView::relayout() {
    const qreal available = qMax(width() / zoom() - 2 * kMargin, kContentMin);
    const qreal t = qBound<qreal>(0, (available - kContentMin) / (kContentMax - kContentMin), 1);
    const auto stretch = [t](qreal low, qreal high) { return low + (high - low) * t; };
    const qreal ruleW = stretch(kRuleMin, kRuleMax), laneW = stretch(kLaneMin, kLaneMax),
                adapterW = stretch(kAdapterMin, kAdapterMax), gap = stretch(kGapMin, kGapMax);
    const qreal used = ruleW + laneW + adapterW + 2 * gap;
    const qreal x1 = kMargin + qMax<qreal>(0, available - used) / 2, x2 = x1 + ruleW + gap, x3 = x2 + laneW + gap;
    m_columnRight = x1 + ruleW;

    m_ruleBoxes.clear();
    qreal y = kMargin + kHeader;
    for (const auto &rule : std::as_const(m_state.rules)) {
        // A hidden card keeps its index and takes no room.
        if (hidden(rule)) {
            m_ruleBoxes << QRectF();
            continue;
        }
        m_ruleBoxes << QRectF(x1, y, ruleW, kRuleH);
        y += kRuleH + kGap;
    }
    m_addBox = QRectF(x1, y, ruleW, kAddH);
    y += kAddH + kGap;

    // Programs no card claims, the busiest first. While one is open nothing changes place under the pointer.
    QStringList previous;
    if (m_open) {
        for (const auto &program : std::as_const(m_programs)) previous << program.name;
    }
    m_programs.clear();
    for (const auto &flow : std::as_const(m_flows)) {
        auto it = std::find_if(m_programs.begin(), m_programs.end(), [&](const Program &p) { return p.name == flow.program; });
        if (it == m_programs.end()) {
            m_programs.append({flow.program, flow.programPath});
            it = m_programs.end() - 1;
        }
        it->connections += flow.connections;
        it->speed += flow.speed;
        it->flows << flow;
    }
    // A program with rules of its own stays listed with no connection left, or there would be no way to change them.
    const auto active = [this](const Configs::Split::Rule &rule) {
        return m_state.enabled && rule.enabled && !rule.values.isEmpty() && hidden(rule);
    };
    for (const auto &rule : std::as_const(m_state.rules)) {
        if (!active(rule)) continue;
        const bool whole = rule.match == Match::Apps;
        for (const auto &app : whole ? rule.values : rule.apps) {
            const bool listed = std::any_of(m_programs.cbegin(), m_programs.cend(), [&](const Program &p) {
                return Configs::Split::ProgramMatches(app, p.name, p.path);
            });
            if (!listed) m_programs.append({app, QString()});
        }
    }
    for (auto &program : m_programs) {
        for (const auto &rule : std::as_const(m_state.rules)) {
            if (!active(rule)) continue;
            const bool whole = rule.match == Match::Apps;
            const auto &apps = whole ? rule.values : rule.apps;
            if (std::none_of(apps.cbegin(), apps.cend(), [&](const QString &app) {
                    return Configs::Split::ProgramMatches(app, program.name, program.path);
                }))
                continue;
            if (rule.path != Path::Block) program.ways.append({rule.path, rule.adapter});
            else if (whole) program.wholeBlocked = true;
            else program.blockedHosts << rule.values;
        }
        program.blockedHosts.removeDuplicates();
        bool open = false;
        for (const auto &flow : std::as_const(program.flows)) {
            for (const auto &destination : flow.destinations) {
                const int card = Configs::Split::MatchCard(m_state.rules, program.name, program.path, destination.host);
                open = open || card < 0 || m_state.rules[card].path != Path::Block;
            }
        }
        program.allBlocked = program.wholeBlocked || (!program.blockedHosts.isEmpty() && !open);
    }
    std::stable_sort(m_programs.begin(), m_programs.end(), [&previous](const Program &a, const Program &b) {
        const auto ia = previous.indexOf(a.name), ib = previous.indexOf(b.name);
        if (ia != ib) return ia >= 0 && (ib < 0 || ia < ib);
        // Coarse steps, so near-idle programs keep their places.
        const auto ka = a.speed / 20000, kb = b.speed / 20000;
        return ka != kb ? ka > kb : a.name.compare(b.name, Qt::CaseInsensitive) < 0;
    });
    for (qsizetype i = m_programs.size() - 1; m_programs.size() > kShownPrograms && i >= 0; --i) {
        const bool ruled = m_programs[i].wholeBlocked || !m_programs[i].blockedHosts.isEmpty() || !m_programs[i].ways.isEmpty();
        if (!ruled && (!m_open || m_programs[i].name != m_openName)) m_programs.removeAt(i);
    }
    m_nowY = y;
    y += kHeader;
    m_rows.clear();
    m_hiddenRows = 0;
    for (auto &program : m_programs) {
        program.box = QRectF(x1, y, ruleW, kProgramH);
        y += kProgramH;
        if (m_open && program.name == m_openName) {
            for (const auto &flow : std::as_const(program.flows)) {
                for (const auto &destination : flow.destinations) {
                    auto it = std::find_if(m_rows.begin(), m_rows.end(), [&](const Row &row) {
                        return row.host == destination.host && row.path == flow.path && row.adapter == flow.adapter;
                    });
                    if (it == m_rows.end()) {
                        m_rows.append({destination.host, flow.path, flow.adapter, {}, 0, {}});
                        it = m_rows.end() - 1;
                    }
                    it->ids << destination.ids;
                    it->speed += destination.speed;
                }
            }
            for (auto &row : m_rows) {
                // The row shows what was chosen for it, also while the core still has to restart.
                const int card = m_state.enabled ? Configs::Split::MatchCard(m_state.rules, program.name, program.path, row.host) : -1;
                if (card < 0 || !hidden(m_state.rules[card])) continue;
                row.path = m_state.rules[card].path;
                row.adapter = m_state.rules[card].adapter;
            }
            for (const auto &rule : std::as_const(m_state.rules)) {
                if (!m_state.enabled || !rule.enabled || rule.match != Match::Sites || rule.apps.isEmpty() ||
                    std::none_of(rule.apps.cbegin(), rule.apps.cend(), [&](const QString &app) {
                        return Configs::Split::ProgramMatches(app, program.name, program.path);
                    }))
                    continue;
                for (const auto &host : rule.values) {
                    if (std::none_of(m_rows.cbegin(), m_rows.cend(), [&](const Row &row) { return row.host == host; }))
                        m_rows.append({host, rule.path, rule.adapter, {}, 0, {}});
                }
            }
            // Blocked first so they are never cut off, then by name, so a row stays where it was.
            std::sort(m_rows.begin(), m_rows.end(), [](const Row &a, const Row &b) {
                const bool blockedA = a.path == Path::Block, blockedB = b.path == Path::Block;
                if (blockedA != blockedB) return blockedA;
                return a.host != b.host ? a.host < b.host : a.adapter < b.adapter;
            });
            if (m_rows.size() > kShownRows) {
                m_hiddenRows = int(m_rows.size()) - kShownRows;
                m_rows.resize(kShownRows);
            }
            Row all;
            all.speed = program.speed;
            // Highlighted only when everything goes one way.
            all.path = program.allBlocked ? Path::Block : program.flows.isEmpty() ? Path::Direct : program.flows.first().path;
            for (const auto &flow : std::as_const(program.flows)) {
                for (const auto &destination : flow.destinations) all.ids << destination.ids;
            }
            m_rows.prepend(all);
            for (auto &row : m_rows) {
                row.box = QRectF(x1, y, ruleW, kRowH);
                y += kRowH;
            }
            if (m_hiddenRows > 0) y += 20;
        }
        program.frame = QRectF(program.box.topLeft(), QPointF(program.box.right(), y));
        y += 8;
    }

    m_lanes.clear();
    const auto need = [this](Path path, const QString &adapter) {
        if (laneIndex(path, adapter) < 0) m_lanes.append({path, path == Path::Block ? QString() : adapter, {}, 0});
    };
    // A card carrying something right now shows where it really goes; an idle one shows where it is set to go.
    for (int i = 0; i < m_state.rules.size(); ++i) {
        const auto &rule = m_state.rules[i];
        const bool busy = std::any_of(m_flows.cbegin(), m_flows.cend(), [i](const TrafficFlow &flow) { return flow.card == i; });
        if (!busy && !hidden(rule) && rule.enabled && !rule.values.isEmpty()) need(rule.path, rule.adapter);
    }
    for (const auto &program : std::as_const(m_programs)) {
        if (program.allBlocked) need(Path::Block, {});
        else for (const auto &[path, adapter] : program.ways) need(path, adapter);
    }
    for (const auto &flow : std::as_const(m_flows)) need(flow.path, flow.adapter);
    for (const auto &[path, adapter] : std::as_const(m_state.ways)) need(path, adapter);
    // The two plain ways carry everything else while connected, so they are there to be rewired.
    if (m_state.running && m_state.balanced.isEmpty()) {
        need(Path::Vpn, {});
        need(Path::Direct, {});
    }
    if (!m_state.directAdapter.isEmpty()) need(Path::Direct, {});
    if (!m_state.vpnAdapter.isEmpty()) need(Path::Vpn, {});
    // While a wire is in the air every way is there to drop it on.
    if (m_dragging && !reordering()) {
        for (const auto path : {Path::Vpn, Path::Direct, Path::Block}) need(path, {});
        // And with two adapters up, a direct way for each, so one address can go by cable and another by Wi-Fi.
        const auto up = std::count_if(m_state.adapters.cbegin(), m_state.adapters.cend(), [](const TrafficAdapter &a) { return a.connected; });
        if (up > 1 && m_grab != Grab::Way) {
            for (const auto &adapter : std::as_const(m_state.adapters)) {
                if (adapter.connected && adapter.kind != QCoreApplication::translate("TrafficMapPage", "Virtual")) need(Path::Direct, adapter.name);
            }
        }
    }
    std::stable_sort(m_lanes.begin(), m_lanes.end(), [](const Lane &a, const Lane &b) {
        return a.path != b.path ? int(a.path) < int(b.path) : a.adapter < b.adapter;
    });
    qreal laneY = kMargin + kHeader;
    for (auto &lane : m_lanes) {
        lane.box = QRectF(x2, laneY, laneW, kLaneH);
        laneY += kLaneH + kGap;
    }
    m_addWayBox = QRectF(x2, laneY, laneW, kAddH);
    laneY += kAddH + kGap;

    m_exits.clear();
    for (const auto &adapter : std::as_const(m_state.adapters)) m_exits.append({adapter.name, {}, 0});
    const bool choice = std::any_of(m_lanes.cbegin(), m_lanes.cend(),
                                    [this](const Lane &lane) { return lane.path != Path::Block && resolved(lane.path, lane.adapter).isEmpty(); });
    const bool shared = !m_state.balanced.isEmpty() && m_flows.isEmpty();
    if ((choice && !shared) || m_dragging) m_exits.append({{}, {}, 0});
    qreal exitY = kMargin + kHeader;
    for (auto &exit : m_exits) {
        exit.box = QRectF(x3, exitY, adapterW, kAdapterH);
        exitY += kAdapterH + kGap;
    }

    for (const auto &flow : std::as_const(m_flows)) {
        if (const int lane = laneIndex(flow.path, flow.adapter); lane >= 0) m_lanes[lane].speed += flow.speed;
        if (flow.path == Path::Block) continue;
        if (const int exit = exitIndex(flow.path, flow.adapter); exit >= 0) m_exits[exit].speed += flow.speed;
    }

    m_size = QSizeF(x3 + adapterW + kMargin, std::max({y + (m_programs.isEmpty() ? 24 : 0), laneY, exitY}) + kMargin);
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

int TrafficMapView::programAt(const QPointF &point) const {
    for (int i = 0; i < m_programs.size(); ++i) {
        if (m_programs[i].box.contains(point)) return i;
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

    const qreal columnLeft = m_addBox.left();
    text(p, {columnLeft, kMargin - 6, m_addBox.width(), 22}, tr("Traffic"), c.muted, 12, true);
    if (!m_lanes.isEmpty()) text(p, {m_lanes.first().box.left(), kMargin - 6, m_lanes.first().box.width(), 22}, tr("How it travels"), c.muted, 12, true);
    if (!m_exits.isEmpty()) text(p, {m_exits.first().box.left(), kMargin - 6, m_exits.first().box.width(), 22}, tr("Leaves through"), c.muted, 12, true);

    const auto link = [&](const QPointF &from, const QPointF &to, QColor color, qreal width, bool solid) {
        QPen pen(color, width);
        if (!solid) pen.setStyle(Qt::DashLine);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        p.drawPath(wire(from, to));
    };
    const auto f = focus();
    const auto fade = [&](bool used) { p.setOpacity(!f.active || used ? 1.0 : 0.22); };
    // source -> way; a configured but idle one is dashed.
    const auto route = [&](const QRectF &source, Path path, const QString &adapter, QColor color, qreal width, bool live) {
        if (const int lane = laneIndex(path, adapter); lane >= 0) link(port(source, true), port(m_lanes[lane].box, false), color, width, live);
    };
    // way -> adapter.
    for (const auto &lane : std::as_const(m_lanes)) {
        if (lane.path == Path::Block) continue;
        const bool busy = std::any_of(m_flows.cbegin(), m_flows.cend(), [&](const TrafficFlow &flow) {
            return flow.path == lane.path && flow.adapter == lane.adapter;
        });
        auto color = pathColor(lane.path);
        if (!busy) color.setAlphaF(0.6);
        const int at = int(&lane - m_lanes.constData());
        fade(f.lanes.contains(at));
        const qreal width = (f.active && f.lanes.contains(at)) || lane.speed > 200000 ? 3 : 2;
        // Idle and left to load balancing: it takes turns over all of them.
        if (!busy && lane.adapter.isEmpty() && !m_state.balanced.isEmpty()) {
            for (const auto &name : m_state.balanced) {
                if (const int exit = exitIndex(lane.path, name); exit >= 0) link(port(lane.box, true), port(m_exits[exit].box, false), color, width, false);
            }
        } else if (const int exit = exitIndex(lane.path, lane.adapter); exit >= 0) {
            link(port(lane.box, true), port(m_exits[exit].box, false), color, width, busy);
        }
    }

    for (const auto &program : std::as_const(m_programs)) {
        const bool used = f.active && program.name == f.program;
        fade(used);
        if (program.allBlocked) {
            route(program.box, Path::Block, {}, pathColor(Path::Block), used ? 3 : 2, true);
            continue;
        }
        for (const auto &[path, adapter] : program.ways) {
            if (std::none_of(program.flows.cbegin(), program.flows.cend(),
                             [&](const TrafficFlow &flow) { return flow.path == path && flow.adapter == adapter; }))
                route(program.box, path, adapter, pathColor(path), used ? 3 : 1.6, false);
        }
        for (const auto &flow : program.flows) {
            // What a card claims is wired from the card, unless this program is the one being looked at.
            if (flow.card >= 0 && !hidden(m_state.rules.value(flow.card)) && !(used && m_open)) continue;
            auto color = pathColor(flow.path);
            color.setAlphaF(used || flow.speed > 0 ? 0.95 : 0.4);
            route(program.box, flow.path, flow.adapter, color, used || flow.speed > 200000 ? 3 : 1.6, true);
        }
    }
    // The selected card's wires last, so they lie on top.
    QList<int> order;
    for (int i = 0; i < m_state.rules.size(); ++i) {
        if (i != m_selected) order << i;
    }
    if (m_selected >= 0) order << m_selected;
    for (const int i : std::as_const(order)) {
        const auto &rule = m_state.rules[i];
        if (hidden(rule)) continue;
        const bool on = m_state.enabled && rule.enabled && !rule.values.isEmpty();
        auto color = on ? pathColor(rule.path) : c.border;
        fade(f.cards.contains(i));
        const qreal width = f.cards.contains(i) ? 3 : 2;
        bool live = false;
        for (const auto &flow : std::as_const(m_flows)) {
            if (flow.card != i) continue;
            route(m_ruleBoxes[i], flow.path, flow.adapter, color, width, true);
            live = true;
        }
        if (!live && rule.enabled && !rule.values.isEmpty()) route(m_ruleBoxes[i], rule.path, rule.adapter, color, width, false);
    }

    for (int i = 0; i < m_state.rules.size(); ++i) {
        const auto &rule = m_state.rules[i];
        const auto &box = m_ruleBoxes[i];
        if (hidden(rule)) continue;
        const bool on = m_state.enabled && rule.enabled;
        const auto color = on ? pathColor(rule.path) : c.muted;
        fade(f.cards.contains(i));
        card(p, box, c.surface, i == m_selected ? c.text : ShellColors::mix(c.border, color, 0.45), i == m_selected ? 2 : 1);
        icon(p, rule.match == Match::Apps || !rule.apps.isEmpty() ? "layout-dashboard" : "globe", color, box.topLeft() + QPointF(12, 14));
        text(p, {box.left() + 40, box.top() + 10, box.width() - 52, 22}, rule.name, on ? c.text : c.muted, 14, true);
        QStringList shown;
        for (const auto &value : rule.values) shown << Configs::Split::DisplayValue(value);
        auto summary = shown.isEmpty() ? tr("Nothing added yet") : shown.join(QStringLiteral(", "));
        int connections = 0;
        qint64 speed = 0;
        for (const auto &flow : std::as_const(m_flows)) {
            if (flow.card != i) continue;
            connections += flow.connections;
            speed += flow.speed;
        }
        if (connections > 0) summary = QStringLiteral("%1 · %2").arg(speedText(speed), summary);
        text(p, {box.left() + 40, box.top() + 34, box.width() - 52, 20}, rule.enabled ? summary : tr("Off · %1").arg(summary), c.muted, 12);
        p.setPen(QPen(c.window, 2));
        p.setBrush(color);
        p.drawEllipse(port(box, true), 6, 6);
    }

    p.setOpacity(1);
    p.setPen(QPen(c.border, 1.5, Qt::DashLine));
    p.setBrush(c.window);
    p.drawRoundedRect(m_addBox, 10, 10);
    icon(p, "plus", c.muted, m_addBox.topLeft() + QPointF(12, 11));
    text(p, {m_addBox.left() + 40, m_addBox.top(), m_addBox.width() - 48, kAddH}, tr("Add apps or sites"), c.muted, 13, true);

    text(p, {columnLeft, m_nowY, m_addBox.width(), 20}, tr("Happening now"), c.muted, 12, true);
    if (m_programs.isEmpty()) {
        const auto why = !m_state.running ? tr("Not connected") : tr("No open connections");
        text(p, {columnLeft, m_nowY + kHeader, m_addBox.width(), 20}, why, c.muted, 12);
    }
    for (const auto &program : std::as_const(m_programs)) {
        const auto &box = program.box;
        const bool open = m_open && program.name == m_openName;
        fade(program.name == f.program);
        card(p, program.frame, c.window, open ? c.accent : c.border);
        p.drawPixmap(QRectF(box.left() + 12, box.center().y() - 9, 18, 18).toRect(), ProcessIcon::ForPath(program.path).pixmap(18, 18));
        icon(p, open ? "chevron-down" : "chevron-right", c.muted, QPointF(box.right() - 26, box.center().y() - 9));
        text(p, {box.left() + 40, box.top() + 5, box.width() - 72, 21}, program.name.isEmpty() ? tr("Unknown program") : Configs::Split::DisplayValue(program.name), c.text, 13, true);
        auto usage = tr("%1 · connections: %2").arg(speedText(program.speed)).arg(program.connections);
        const auto refused = program.allBlocked                  ? tr("Blocked")
                             : !program.blockedHosts.isEmpty() ? tr("Blocked: %1").arg(program.blockedHosts.size())
                                                               : QString();
        qreal usageW = box.width() - 72;
        if (program.allBlocked && program.connections == 0) usageW = 0;
        if (usageW > 0) text(p, {box.left() + 40, box.top() + 26, usageW, 18}, usage, c.muted, 12);
        if (!refused.isEmpty()) {
            auto font = p.font();
            font.setPixelSize(12);
            const qreal x = usageW > 0 ? box.left() + 48 + qMin(usageW, QFontMetricsF(font).horizontalAdvance(usage)) : box.left() + 40;
            text(p, {x, box.top() + 26, qMax<qreal>(0, box.right() - 30 - x), 18}, refused, pathColor(Path::Block), 12, true);
        }
    }

    p.setOpacity(1);
    const bool mixed = m_open && std::any_of(m_rows.cbegin(), m_rows.cend(),
                                             [this](const Row &row) { return !row.host.isEmpty() && row.path != m_rows.first().path; });
    const QString buttons[] = {tr("VPN"), tr("Direct"), tr("Block"), QStringLiteral("\u2715")};
    for (const auto &row : std::as_const(m_rows)) {
        const bool all = row.host.isEmpty();
        p.setPen(QPen(c.border, 1));
        p.drawLine(QPointF(row.box.left() + 8, row.box.top()), QPointF(row.box.right() - 8, row.box.top()));
        auto name = all ? tr("All of this program") : row.host;
        if (!row.adapter.isEmpty()) name += QStringLiteral(" · %1").arg(row.adapter);
        const qreal speedW = row.speed > 0 ? 62 : 0;
        text(p, {row.box.left() + 10, row.box.top() + 3, row.box.width() - 20 - speedW, 20}, name, c.text, 12, all);
        if (speedW > 0) text(p, {row.box.right() - 8 - speedW, row.box.top() + 3, speedW, 20}, speedText(row.speed), c.muted, 11);
        for (int i = 0; i < 4; ++i) {
            const auto box = buttonBox(row.box, i);
            const bool current = i < 3 && int(row.path) == i && !(all && mixed);
            const auto color = i < 3 ? pathColor(Path(i)) : c.muted;
            card(p, box, current ? ShellColors::mix(c.window, color, 0.45) : c.surface, current ? color : c.border);
            auto font = p.font();
            font.setPixelSize(11);
            font.setBold(current);
            p.setFont(font);
            p.setPen(current ? c.text : c.muted);
            p.drawText(box, Qt::AlignCenter, QFontMetricsF(font).elidedText(buttons[i], Qt::ElideRight, box.width() - 4));
        }
    }
    if (m_hiddenRows > 0 && !m_rows.isEmpty()) {
        const auto &last = m_rows.last().box;
        text(p, {last.left() + 10, last.bottom(), last.width() - 20, 18}, tr("+%1 more on the Connections page").arg(m_hiddenRows), c.muted, 11);
    }

    for (const auto &lane : std::as_const(m_lanes)) {
        const auto color = pathColor(lane.path);
        const bool location = lane.adapter.startsWith(u'#');
        const bool broken = m_state.broken.contains(lane.adapter);
        fade(f.lanes.contains(int(&lane - m_lanes.constData())));
        card(p, lane.box, ShellColors::mix(c.window, color, 0.14), broken ? pathColor(Path::Block) : ShellColors::mix(c.window, color, 0.6),
             broken ? 2 : 1);
        const auto title = location                  ? m_state.locations.value(lane.adapter)
                           : lane.path == Path::Vpn    ? tr("Through VPN")
                           : lane.path == Path::Direct ? tr("Direct")
                                                       : tr("Blocked");
        // Two lanes of one way differ only in the adapter, so it leads the second line.
        auto detail = broken                    ? tr("Not responding")
                      : location                ? tr("Location")
                      : !lane.adapter.isEmpty() ? lane.adapter
                      : lane.path == Path::Vpn ? (m_state.vpnName.isEmpty() ? tr("the running profile") : m_state.vpnName)
                      : lane.path == Path::Direct ? tr("no VPN") : tr("never leaves");
        if (lane.speed > 0) detail = QStringLiteral("%1 · %2").arg(detail, speedText(lane.speed));
        icon(p, location ? "globe" : lane.path == Path::Vpn ? "shield-check" : lane.path == Path::Direct ? "zap" : "ban", color, lane.box.topLeft() + QPointF(12, 18));
        text(p, {lane.box.left() + 40, lane.box.top() + 7, lane.box.width() - 50, 22}, title, c.text, 14, true);
        text(p, {lane.box.left() + 40, lane.box.top() + 29, lane.box.width() - 50, 20}, detail, broken ? pathColor(Path::Block) : c.muted, 12);
        if (lane.path != Path::Block && !location) {
            p.setPen(QPen(c.window, 2));
            p.setBrush(color);
            p.drawEllipse(port(lane.box, true), 6, 6);
        }
    }
    p.setOpacity(1);
    p.setPen(QPen(c.border, 1.5, Qt::DashLine));
    p.setBrush(c.window);
    p.drawRoundedRect(m_addWayBox, 10, 10);
    icon(p, "plus", c.muted, m_addWayBox.topLeft() + QPointF(12, 11));
    text(p, {m_addWayBox.left() + 40, m_addWayBox.top(), m_addWayBox.width() - 48, kAddH}, tr("Add way"), c.muted, 13, true);

    for (const auto &exit : std::as_const(m_exits)) {
        fade(f.exits.contains(int(&exit - m_exits.constData())));
        const auto &box = exit.box;
        const bool automatic = exit.name.isEmpty();
        const auto adapter = std::find_if(m_state.adapters.cbegin(), m_state.adapters.cend(),
                                          [&](const TrafficAdapter &a) { return a.name == exit.name; });
        const bool connected = automatic || (adapter != m_state.adapters.cend() && adapter->connected);
        const bool sharing = m_state.balanced.contains(exit.name);
        card(p, box, c.surface, !connected ? pathColor(Path::Block) : sharing ? c.accent : c.border, sharing ? 1.5 : 1);
        icon(p, automatic ? "route" : adapter->wireless ? "wifi" : "network", connected ? c.text : pathColor(Path::Block),
             box.topLeft() + QPointF(12, 14));
        text(p, {box.left() + 40, box.top() + 10, box.width() - 50, 22}, automatic ? tr("Automatic") : exit.name, c.text, 14, true);
        auto detail = automatic ? tr("whatever the system prefers")
                      : connected ? QStringLiteral("%1 · %2").arg(adapter->kind, adapter->address)
                                  : tr("Not connected");
        if (exit.speed > 0) detail = QStringLiteral("%1 · %2").arg(speedText(exit.speed), detail);
        text(p, {box.left() + 40, box.top() + 34, box.width() - 50, 20}, detail, c.muted, 12);
    }

    if (m_dragging && reordering()) {
        const int to = dropIndex();
        const qreal lineY = (to < m_ruleBoxes.size() ? m_ruleBoxes[to].top() : m_addBox.top()) - kGap / 2;
        p.setPen(QPen(c.accent, 3));
        p.drawLine(QPointF(columnLeft, lineY), QPointF(m_columnRight, lineY));
        auto ghost = m_ruleBoxes[m_pressed].translated(0, m_dragTo.y() - logical(m_pressAt).y());
        card(p, ghost, ShellColors::mix(c.surface, c.accent, 0.18), c.accent, 1.5);
        text(p, {ghost.left() + 40, ghost.top(), ghost.width() - 52, ghost.height()}, m_state.rules[m_pressed].name, c.text, 14, true);
    } else if (m_dragging) {
        p.setPen(QPen(c.accent, 2.5, Qt::DashLine));
        p.setBrush(Qt::NoBrush);
        p.drawPath(wire(m_grabFrom, m_dragTo));
        p.setBrush(c.accent);
        p.drawEllipse(m_dragTo, 5, 5);
    }
}

int TrafficMapView::rowAt(const QPointF &point) const {
    for (int i = 0; i < m_rows.size(); ++i) {
        if (m_rows[i].box.contains(point)) return i;
    }
    return -1;
}

QRectF TrafficMapView::buttonBox(const QRectF &row, int button) {
    // Three ways of equal width, then a narrow close.
    constexpr qreal gap = 4, close = 24;
    const qreal width = (row.width() - 16 - close - 3 * gap) / 3;
    return {row.left() + 8 + button * (width + gap), row.top() + 24, button < 3 ? width : close, 21};
}

int TrafficMapView::buttonAt(const QRectF &row, const QPointF &point) const {
    for (int i = 0; i < 4; ++i) {
        if (buttonBox(row, i).contains(point)) return i;
    }
    return -1;
}

int TrafficMapView::wayAt(const QPointF &point) const {
    for (int i = 0; i < m_lanes.size(); ++i) {
        if (m_lanes[i].box.adjusted(0, 0, 10, 0).contains(point)) return i;
    }
    return -1;
}

bool TrafficMapView::reordering() const {
    return m_grab == Grab::Card && m_dragTo.x() <= m_columnRight + 12;
}

// The place the dragged card takes, counted before it is taken out.
int TrafficMapView::dropIndex() const {
    int to = 0;
    while (to < m_ruleBoxes.size() && (m_ruleBoxes[to].isEmpty() || m_ruleBoxes[to].center().y() < m_dragTo.y())) ++to;
    return to;
}

void TrafficMapView::mousePressEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) return;
    m_pressAt = event->position();
    m_grab = Grab::None;
    m_pressed = -1;
    const auto point = logical(m_pressAt);
    if (m_addBox.contains(point)) {
        emit menuRequested(-1, event->globalPosition().toPoint());
        return;
    }
    if (m_addWayBox.contains(point)) {
        emit addWayRequested(event->globalPosition().toPoint());
        return;
    }
    if (const int index = rowAt(point); index >= 0) {
        const auto row = m_rows[index];
        const auto program = std::find_if(m_programs.cbegin(), m_programs.cend(), [this](const Program &p) { return p.name == m_openName; });
        if (program == m_programs.cend()) return;
        const auto name = program->name, path = program->path;
        const int button = buttonAt(row.box, point);
        if (button == 3) {
            emit closeRequested(row.ids);
        } else if (button >= 0) {
            if (!(row.host.isEmpty() && name.isEmpty())) emit routeRequested(name, path, row.host, Path(button));
        } else {
            m_grab = Grab::Live;
            m_grabProgram = name;
            m_grabProgramPath = path;
            m_grabHost = row.host;
            m_grabPath = row.path;
            m_grabFrom = port(row.box, true);
        }
        return;
    }
    if (const int index = programAt(point); index >= 0) {
        const auto &program = m_programs[index];
        m_grab = Grab::Live;
        m_pressed = index;
        m_grabProgram = program.name;
        m_grabProgramPath = program.path;
        m_grabHost.clear();
        m_grabPath = program.allBlocked || program.flows.isEmpty() ? Path::Block : program.flows.first().path;
        m_grabFrom = port(program.box, true);
        return;
    }
    if (const int index = wayAt(point); index >= 0) {
        if (m_lanes[index].path == Path::Block || m_lanes[index].adapter.startsWith(u'#')) return;
        m_grab = Grab::Way;
        m_grabPath = m_lanes[index].path;
        m_grabAdapter = m_lanes[index].adapter;
        m_grabFrom = port(m_lanes[index].box, true);
        return;
    }
    m_pressed = ruleAt(point);
    if (m_pressed >= 0) {
        m_grab = Grab::Card;
        m_grabFrom = port(m_ruleBoxes[m_pressed], true);
        m_open = false;
    }
    m_selected = m_pressed;
    update();
    emit ruleClicked(m_pressed);
}

void TrafficMapView::mouseMoveEvent(QMouseEvent *event) {
    if (m_grab != Grab::None && (event->buttons() & Qt::LeftButton)) {
        if (!m_dragging && (event->position() - m_pressAt).manhattanLength() < QApplication::startDragDistance()) return;
        m_dragging = true;
        m_dragTo = logical(event->position());
        setCursor(Qt::ClosedHandCursor);
        relayout();
        return;
    }
    const auto at = logical(event->position());
    const int row = rowAt(at), way = wayAt(at);
    setCursor(m_addBox.contains(at) || m_addWayBox.contains(at) || (row >= 0 && buttonAt(m_rows[row].box, at) >= 0) ? Qt::PointingHandCursor
              : ruleAt(at) >= 0 || programAt(at) >= 0 || row >= 0 || (way >= 0 && m_lanes[way].path != Path::Block) ? Qt::OpenHandCursor
                                                                                                                   : Qt::ArrowCursor);
}

void TrafficMapView::mouseReleaseEvent(QMouseEvent *event) {
    const auto grab = m_grab;
    const int index = m_pressed;
    const bool dragged = m_dragging;
    m_dragTo = logical(event->position());
    const bool reorder = reordering();
    const int drop = dropIndex();
    const auto lanes = m_lanes;
    const auto exits = m_exits;
    m_grab = Grab::None;
    m_pressed = -1;
    m_dragging = false;
    setCursor(Qt::ArrowCursor);

    // A click on a program's header, not a drag: open or close its connections.
    if (!dragged) {
        if (grab == Grab::Live && index >= 0 && index < m_programs.size()) {
            m_open = !(m_open && m_openName == m_programs[index].name);
            m_openName = m_programs[index].name;
            if (m_open) {
                m_selected = -1;
                emit ruleClicked(-1);
            }
        }
        relayout();
        return;
    }
    relayout();
    if (grab == Grab::Card && reorder) {
        int to = drop;
        if (to > index) --to;
        if (index >= 0 && to != index) emit ruleMoved(index, to);
        return;
    }

    // What it was dropped on: a way, or an adapter (the thing keeps its way then).
    Path path = m_grabPath;
    QString adapter;
    bool onWay = false, onExit = false;
    for (const auto &lane : lanes) {
        if (!lane.box.contains(m_dragTo)) continue;
        path = lane.path;
        adapter = lane.adapter;
        onWay = true;
    }
    for (const auto &exit : exits) {
        if (!exit.box.contains(m_dragTo)) continue;
        adapter = exit.name;
        onExit = true;
    }
    if (!onWay && !onExit) return;

    if (grab == Grab::Card) {
        if (index < 0 || index >= m_state.rules.size()) return;
        if (onExit) path = m_state.rules[index].path == Path::Block ? Path::Direct : m_state.rules[index].path;
        emit ruleRewired(index, path, adapter);
    } else if (grab == Grab::Way) {
        // Onto another kind of way means nothing: VPN stays VPN.
        if (path == m_grabPath && adapter != m_grabAdapter) emit wayRewired(path, m_grabAdapter, adapter);
    } else if (grab == Grab::Live) {
        if (onExit && path == Path::Block) path = Path::Direct;
        if (!m_grabHost.isEmpty() || !m_grabProgram.isEmpty()) emit liveDropped(m_grabProgram, m_grabProgramPath, m_grabHost, path, adapter);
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
    const auto point = logical(event->pos());
    const int row = rowAt(point), header = programAt(point);
    if (row >= 0 || header >= 0) {
        const auto program = std::find_if(m_programs.cbegin(), m_programs.cend(), [&](const Program &p) {
            return p.name == (header >= 0 ? m_programs[header].name : m_openName);
        });
        if (program != m_programs.cend()) {
            emit liveMenuRequested(program->name, program->path, row >= 0 ? m_rows[row].host : QString(), event->globalPos());
        }
        return;
    }
    if (const int way = wayAt(point); way >= 0) {
        emit wayMenuRequested(m_lanes[way].path, m_lanes[way].adapter, event->globalPos());
        return;
    }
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
