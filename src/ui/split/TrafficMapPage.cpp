#include "include/ui/split/TrafficMapPage.h"

#include "include/global/Configs.hpp"
#include "include/api/RPC.h"
#include "include/engine/services/StatsService.h"
#include "include/stats/connections/connectionLister.hpp"
#include "include/ui/split/TrafficAddDialog.h"
#include "include/ui/utils/LucideIcon.h"
#include "include/ui/utils/ShellColors.h"

#include "include/database/ProfilesRepo.h"
#include "include/database/GroupsRepo.h"
#include "include/database/entities/Group.h"
#include "include/engine/EngineHost.h"
#include "include/ui/utils/ServerListView.h"
#include <QItemSelectionModel>
#include <QDialogButtonBox>
#include <QDialog>
#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QClipboard>
#include <QComboBox>
#include <QDateTime>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenu>
#include <QNetworkInterface>
#include <QPointer>
#include <QPushButton>
#include <QRegularExpression>
#include <QScrollArea>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <utility>

using Configs::Split::Match;
using Configs::Split::Path;
using Configs::Split::Rule;

#ifdef Q_OS_WIN
#define EXAMPLE_PROGRAM "chrome.exe"
#else
#define EXAMPLE_PROGRAM "firefox"
#endif

namespace {
    // Adapters no card should leave through: our own Tun and the ones containers and virtual machines add.
    bool isInternalAdapter(const QString &name) {
        if (name.contains(QLatin1String("-tun"), Qt::CaseInsensitive)) return true;
#if defined(Q_OS_WIN)
        return name.startsWith(QLatin1String("vEthernet"));
#elif defined(Q_OS_MACOS)
        // macOS names every Tun utunN, ours included.
        return name.startsWith(QLatin1String("utun"));
#else
        for (const auto *prefix : {"docker", "veth", "br-", "virbr"}) {
            if (name.startsWith(QLatin1String(prefix))) return true;
        }
        return false;
#endif
    }

    QPushButton *button(const QString &text, const QString &icon, QWidget *parent) {
        auto *b = new QPushButton(text, parent);
        b->setCursor(Qt::PointingHandCursor);
        b->setAutoDefault(false);
        if (!icon.isEmpty()) {
            const auto c = ShellColors::from(qApp->palette());
            b->setIcon(Lucide::icon(icon, c.text, c.text, 16));
        }
        return b;
    }

    QLabel *caption(const QString &text, QWidget *parent) {
        auto *label = new QLabel(text, parent);
        auto font = label->font();
        font.setBold(true);
        label->setFont(font);
        return label;
    }
}

TrafficMapPage::TrafficMapPage(std::function<VpnInfo()> vpnInfo, QWidget *parent) : QWidget(parent), m_vpnInfo(std::move(vpnInfo)) {
    auto *root = new QVBoxLayout(this);
    root->setSpacing(8);

    auto *header = new QHBoxLayout;
    auto *title = new QLabel(tr("Traffic Map"), this);
    title->setObjectName(QStringLiteral("pageTitle"));
    header->addWidget(title);
    header->addSpacing(12);
    m_enabled = new QCheckBox(tr("Enabled"), this);
    header->addWidget(m_enabled);
    header->addSpacing(8);
    m_balance = new QCheckBox(tr("Load balance"), this);
    m_balance->setToolTip(tr("Connections take turns over the chosen adapters, in Tun and system proxy mode. One connection stays on one adapter, so the speeds add up when there are several: browsing, downloads in parts, torrents."));
    header->addWidget(m_balance);
    m_balancePick = button(tr("Adapters..."), "network", this);
    header->addWidget(m_balancePick);
    header->addStretch(1);
    m_undo = button(tr("Undo"), "history", this);
    m_undo->setShortcut(QKeySequence::Undo);
    m_undo->setEnabled(false);
    auto *addSites = button(tr("Add sites"), "globe", this);
    auto *addApps = button(tr("Add apps"), "layout-dashboard", this);
    header->addWidget(m_undo);
    header->addWidget(addSites);
    header->addWidget(addApps);
    root->addLayout(header);

    m_restartBar = new QFrame(this);
    m_restartBar->setObjectName(QStringLiteral("trafficRestart"));
    m_restartBar->setStyleSheet(QStringLiteral("#trafficRestart{border:1px solid #3B82F6;border-radius:8px;}"));
    auto *restartRow = new QHBoxLayout(m_restartBar);
    restartRow->setContentsMargins(10, 6, 10, 6);
    auto *restartText = new QLabel(tr("The core has to restart for your changes to take effect. Open connections drop for a moment."), m_restartBar);
    restartText->setWordWrap(true);
    restartRow->addWidget(restartText, 1);
    auto *restart = button(tr("Restart core"), "history", m_restartBar);
    connect(restart, &QPushButton::clicked, this, &TrafficMapPage::apply);
    restartRow->addWidget(restart);
    m_restartBar->hide();
    root->addWidget(m_restartBar);
    m_notice = new QLabel(this);
    m_notice->setWordWrap(true);
    m_notice->setObjectName(QStringLiteral("trafficNotice"));
    m_notice->setStyleSheet(QStringLiteral("#trafficNotice{border:1px solid #c99a2e;border-radius:8px;padding:6px 10px;}"));
    root->addWidget(m_notice);

    m_body = new QBoxLayout(QBoxLayout::LeftToRight);
    auto *body = m_body;
    body->setSpacing(10);
    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    m_view = new TrafficMapView(scroll);
    scroll->setWidget(m_view);
    body->addWidget(scroll, 1);

    m_side = new QScrollArea(this);
    m_side->setWidgetResizable(true);
    m_side->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto *side = new QWidget(m_side);
    auto *sideLayout = new QVBoxLayout(side);

    const auto colors = ShellColors::from(qApp->palette());
    const auto muted = [&](const QString &text, QWidget *parent) {
        auto *label = new QLabel(text, parent);
        label->setWordWrap(true);
        label->setStyleSheet(QStringLiteral("color:%1;").arg(ShellColors::mix(colors.window, colors.text, 0.66).name()));
        return label;
    };
    const auto heading = [](const QString &text, QWidget *parent) {
        auto *label = new QLabel(text, parent);
        label->setStyleSheet(QStringLiteral("font-size:15px;font-weight:600;"));
        label->setWordWrap(true);
        return label;
    };
    const auto section = [&](QWidget *parent, QVBoxLayout *into, int stretch = 0) {
        auto *frame = new QFrame(parent);
        frame->setObjectName(QStringLiteral("trafficSection"));
        frame->setStyleSheet(QStringLiteral("#trafficSection{background:%1;border:1px solid %2;border-radius:10px;}")
                                 .arg(colors.surface.name(), colors.border.name()));
        auto *inside = new QVBoxLayout(frame);
        inside->setContentsMargins(10, 10, 10, 10);
        inside->setSpacing(8);
        into->addWidget(frame, stretch);
        return inside;
    };

    // Nothing picked: what can be done from here.
    m_emptyPanel = new QWidget(side);
    auto *start = new QVBoxLayout(m_emptyPanel);
    start->setContentsMargins(0, 0, 0, 0);
    start->setSpacing(10);
    start->addWidget(heading(tr("Quick start"), m_emptyPanel));
    auto *quick = section(m_emptyPanel, start);
    auto *startSites = button(tr("Send a site another way"), "globe", m_emptyPanel);
    auto *startApps = button(tr("Send an app another way"), "layout-dashboard", m_emptyPanel);
    auto *startLocation = button(tr("Add a second location"), "network", m_emptyPanel);
    for (auto *b : {startSites, startApps, startLocation}) {
        b->setMinimumHeight(36);
        b->setStyleSheet(QStringLiteral("text-align:left;padding-left:10px;"));
        quick->addWidget(b);
    }
    auto *how = section(m_emptyPanel, start);
    how->addWidget(muted(tr("1. Click a program to see its connections."), m_emptyPanel));
    how->addWidget(muted(tr("2. Drag a program or one connection onto a way, or press VPN, Direct or Block."), m_emptyPanel));
    how->addWidget(muted(tr("3. Press Restart core when you are done."), m_emptyPanel));
    start->addStretch(1);
    sideLayout->addWidget(m_emptyPanel, 1);
    connect(startLocation, &QPushButton::clicked, this, &TrafficMapPage::addLocation);
    connect(startSites, &QPushButton::clicked, this, [this] { openAdd(Match::Sites); });
    connect(startApps, &QPushButton::clicked, this, [this] { openAdd(Match::Apps); });

    m_panel = new QWidget(side);
    auto *form = new QVBoxLayout(m_panel);
    form->setContentsMargins(0, 0, 0, 0);
    form->setSpacing(10);
    auto *head = new QHBoxLayout;
    head->addWidget(heading(tr("Card settings"), m_panel), 1);
    auto *close = button({}, "x", m_panel);
    close->setFlat(true);
    close->setToolTip(tr("Close"));
    connect(close, &QPushButton::clicked, this, [this] { selectRule(-1); });
    head->addWidget(close);
    form->addLayout(head);

    auto *about = section(m_panel, form);
    m_name = new QLineEdit(m_panel);
    m_name->setPlaceholderText(tr("Name"));
    about->addWidget(m_name);
    auto *state = new QHBoxLayout;
    m_ruleEnabled = new QCheckBox(tr("Use this card"), m_panel);
    state->addWidget(m_ruleEnabled, 1);
    auto *up = button(QStringLiteral("\u25B2"), {}, m_panel);
    up->setToolTip(tr("Move up: the upper card wins when two match"));
    auto *down = button(QStringLiteral("\u25BC"), {}, m_panel);
    down->setToolTip(tr("Move down"));
    state->addWidget(up);
    state->addWidget(down);
    about->addLayout(state);

    auto *what = section(m_panel, form, 1);
    m_valuesTitle = caption({}, m_panel);
    what->addWidget(m_valuesTitle);
    m_values = new QListWidget(m_panel);
    m_values->setSelectionMode(QAbstractItemView::NoSelection);
    m_values->setMinimumHeight(90);
    what->addWidget(m_values, 1);
    m_valueInput = new QLineEdit(m_panel);
    what->addWidget(m_valueInput);
    m_pick = button(tr("From list..."), "list", m_panel);
    what->addWidget(m_pick);

    auto *way = section(m_panel, form);
    way->addWidget(caption(tr("How it travels"), m_panel));
    auto *paths = new QHBoxLayout;
    paths->setSpacing(4);
    m_path = new QButtonGroup(this);
    // The map's own colours, so the panel and the wires say the same thing.
    const std::tuple<Path, QString, const char *> choices[] = {
        {Path::Vpn, tr("VPN"), "#3B82F6"}, {Path::Direct, tr("Direct"), "#22C55E"}, {Path::Block, tr("Block"), "#EF4444"}};
    for (const auto &[path, text, color] : choices) {
        auto *b = button(text, {}, m_panel);
        b->setCheckable(true);
        b->setMinimumHeight(34);
        b->setStyleSheet(QStringLiteral("QPushButton{border:1px solid %2;border-radius:8px;}"
                                        "QPushButton:checked{background:%1;color:white;border:1px solid %1;font-weight:600;}")
                             .arg(QLatin1String(color), colors.border.name()));
        m_path->addButton(b, int(path));
        paths->addWidget(b);
    }
    way->addLayout(paths);
    m_leaves = caption(tr("Leaves through"), m_panel);
    way->addWidget(m_leaves);
    m_adapter = new QComboBox(m_panel);
    way->addWidget(m_adapter);

    auto *remove = button(tr("Delete card"), "trash-2", m_panel);
    remove->setStyleSheet(QStringLiteral("QPushButton{color:#EF4444;border:1px solid #EF4444;border-radius:8px;padding:6px;}"));
    form->addWidget(remove);
    sideLayout->addWidget(m_panel, 1);
    m_side->setWidget(side);
    body->addWidget(m_side);
    root->addLayout(body, 1);

    m_poll = new QTimer(this);
    m_poll->setInterval(3000);
    connect(m_poll, &QTimer::timeout, this, [this] {
        if (const auto adapters = systemAdapters(); adapters != m_adapters) {
            m_adapters = adapters;
            refresh();
        }
    });

    m_live = new QTimer(this);
    m_live->setInterval(1500);
    connect(m_live, &QTimer::timeout, this, &TrafficMapPage::pollFlows);
    connect(m_live, &QTimer::timeout, this, &TrafficMapPage::updateRestartBar);
    connect(m_balance, &QCheckBox::toggled, this, [this](bool on) {
        if (m_loading) return;
        auto &settings = *Configs::dataManager->settingsRepo;
        settings.netsplit_balance = on;
        // First time: the real network cards, leaving out what virtual machines and VPN clients add.
        if (on && balanceAdapters().isEmpty()) {
            QStringList physical;
            const QRegularExpression virtualName(QStringLiteral("vmware|virtualbox|loopback|bluetooth|tap|virtual|warp|wireguard"),
                                                 QRegularExpression::CaseInsensitiveOption);
            for (const auto &adapter : std::as_const(m_adapters)) {
                if (adapter.kind != tr("Virtual") && !adapter.name.contains(virtualName)) physical << adapter.name;
            }
            settings.netsplit_balance_adapters = physical.join(u'\n');
        }
        commit();
    });
    connect(m_balancePick, &QPushButton::clicked, this, &TrafficMapPage::showBalanceMenu);
    m_health = new QTimer(this);
    connect(m_health, &QTimer::timeout, this, &TrafficMapPage::checkLocations);
    m_health->start(15000);
    connect(m_view, &TrafficMapView::wayRewired, this, &TrafficMapPage::rewireWay);
    connect(m_view, &TrafficMapView::liveDropped, this, &TrafficMapPage::dropLive);
    connect(m_view, &TrafficMapView::addWayRequested, this, &TrafficMapPage::showAddWayMenu);
    connect(m_view, &TrafficMapView::wayMenuRequested, this, &TrafficMapPage::showWayMenu);
    connect(m_view, &TrafficMapView::routeRequested, this, &TrafficMapPage::routeLive);
    connect(m_view, &TrafficMapView::closeRequested, this, [this](const QStringList &ids) {
        Engine::StatsService::closeConnections(ids);
        QTimer::singleShot(300, this, &TrafficMapPage::pollFlows);
    });
    connect(m_view, &TrafficMapView::liveMenuRequested, this,
            [this](const QString &program, const QString &path, const QString &host, const QPoint &at) {
        QMenu menu(this);
        if (!host.isEmpty()) {
            menu.addAction(tr("Add %1 to a card...").arg(host), this, [this, host] { openAdd(Match::Sites, {host}); });
            menu.addAction(tr("Copy address"), this, [host] { QApplication::clipboard()->setText(host); });
        } else if (!program.isEmpty()) {
            menu.addAction(tr("Add %1 to a card...").arg(program), this, [this, program, path] {
                openAdd(Match::Apps, {TrafficAddDialog::ProgramValue(program, path)});
            });
        }
        if (!menu.isEmpty()) menu.exec(at);
    });
    connect(m_view, &TrafficMapView::ruleClicked, this, &TrafficMapPage::selectRule);
    connect(m_view, &TrafficMapView::ruleRewired, this, [this](int index, Path path, const QString &adapter) {
        m_rules[index].path = path;
        m_rules[index].adapter = adapter;
        m_current = index;
        commit();
    });
    connect(m_enabled, &QCheckBox::toggled, this, [this](bool on) {
        if (m_loading) return;
        Configs::dataManager->settingsRepo->netsplit_enabled = on;
        commit();
    });
    connect(m_undo, &QPushButton::clicked, this, &TrafficMapPage::undo);
    connect(addSites, &QPushButton::clicked, this, [this] { openAdd(Match::Sites); });
    connect(addApps, &QPushButton::clicked, this, [this] { openAdd(Match::Apps); });
    connect(m_view, &TrafficMapView::menuRequested, this, &TrafficMapPage::showMenu);
    connect(m_view, &TrafficMapView::ruleMoved, this, &TrafficMapPage::moveRule);
    connect(m_view, &TrafficMapView::ruleRemoveRequested, this, &TrafficMapPage::removeRule);
    connect(m_view, &TrafficMapView::ruleActivated, this, [this](int index) { openAdd(m_rules[index].match, {}, index); });
    connect(m_name, &QLineEdit::textEdited, this, [this](const QString &text) {
        if (auto *rule = current()) {
            rule->name = text;
            commit(false);
        }
    });
    connect(m_ruleEnabled, &QCheckBox::toggled, this, [this](bool on) {
        if (auto *rule = current(); rule && !m_loading) {
            rule->enabled = on;
            commit();
        }
    });
    connect(m_valueInput, &QLineEdit::returnPressed, this, [this] {
        addValues(m_valueInput->text().split(QRegularExpression(QStringLiteral("[\\s,;]+")), Qt::SkipEmptyParts));
        m_valueInput->clear();
    });
    connect(m_pick, &QPushButton::clicked, this, [this] {
        if (auto *rule = current()) openAdd(rule->match, {}, m_current);
    });
    connect(m_path, &QButtonGroup::idClicked, this, [this](int id) {
        if (auto *rule = current()) {
            rule->path = Path(id);
            commit();
        }
    });
    connect(m_adapter, &QComboBox::activated, this, [this] {
        if (auto *rule = current()) {
            rule->adapter = m_adapter->currentData().toString();
            commit();
        }
    });
    connect(up, &QPushButton::clicked, this, [this] { moveRule(m_current, m_current - 1); });
    connect(down, &QPushButton::clicked, this, [this] { moveRule(m_current, m_current + 1); });
    connect(remove, &QPushButton::clicked, this, [this] { removeRule(m_current); });

    reload();
}

void TrafficMapPage::reload() {
    const auto &settings = *Configs::dataManager->settingsRepo;
    m_rules = Configs::Split::Parse(settings.netsplit_rules);
    m_adapters = systemAdapters();
    if (m_current >= m_rules.size()) m_current = -1;
    m_last = snapshot();
    refresh();
}

void TrafficMapPage::selectRule(int index) {
    m_current = index >= 0 && index < m_rules.size() ? index : -1;
    m_view->select(m_current);
    refreshInspector();
}

void TrafficMapPage::showEvent(QShowEvent *event) {
    QWidget::showEvent(event);
    reload();
    m_poll->start();
    m_live->start();
    pollFlows();
}

void TrafficMapPage::hideEvent(QHideEvent *event) {
    QWidget::hideEvent(event);
    m_poll->stop();
    m_live->stop();
}

void TrafficMapPage::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    placeInspector();
}

// Beside the map when there is room; under it, and only while a card is open, when there is not.
void TrafficMapPage::placeInspector() {
    m_narrow = width() < 900;
    m_body->setDirection(m_narrow ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
    if (m_narrow) {
        m_side->setMinimumWidth(0);
        m_side->setMaximumWidth(QWIDGETSIZE_MAX);
        m_side->setFixedHeight(qMax(220, height() * 45 / 100));
        m_side->setVisible(current() != nullptr);
    } else {
        m_side->setMinimumHeight(0);
        m_side->setMaximumHeight(QWIDGETSIZE_MAX);
        m_side->setFixedWidth(width() < 1200 ? 290 : 340);
        m_side->setVisible(true);
    }
}

Rule *TrafficMapPage::current() {
    return m_current >= 0 && m_current < m_rules.size() ? &m_rules[m_current] : nullptr;
}

bool TrafficMapPage::openAdd(Match kind, const QStringList &preset, int card) {
    reload();
    const auto &settings = *Configs::dataManager->settingsRepo;
    TrafficAddDialog dialog({kind, preset, card, m_vpnInfo().running, settings.spmode_vpn}, m_rules, m_adapters, window());
    if (dialog.exec() != QDialog::Accepted) return false;
    const auto addition = dialog.addition();
    const bool applyNow = dialog.applyNow();
    const int changed = Configs::Split::Add(m_rules, addition);
    if (changed < 0) return false;
    m_current = changed;
    // Adding something to a map that is off would change nothing.
    Configs::dataManager->settingsRepo->netsplit_enabled = true;
    commit();
    if (applyNow) apply();
    return true;
}

void TrafficMapPage::addValues(const QStringList &values) {
    const auto *rule = current();
    if (!rule) return;
    const int changed = Configs::Split::Add(m_rules, {rule->match, values, m_current, {}, rule->path, rule->adapter, rule->apps});
    if (changed < 0) return;
    m_current = changed;
    commit();
}

void TrafficMapPage::moveRule(int from, int to) {
    if (from < 0 || from >= m_rules.size() || to < 0 || to >= m_rules.size()) return;
    m_rules.move(from, to);
    m_current = to;
    commit();
}

void TrafficMapPage::removeRule(int index) {
    if (index < 0 || index >= m_rules.size()) return;
    m_rules.removeAt(index);
    m_current = -1;
    commit();
}

void TrafficMapPage::undo() {
    if (m_history.isEmpty()) return;
    const auto back = m_history.takeLast();
    auto &settings = *Configs::dataManager->settingsRepo;
    m_rules = Configs::Split::Parse(back.rules);
    settings.netsplit_direct_adapter = back.directAdapter;
    settings.netsplit_vpn_adapter = back.vpnAdapter;
    settings.netsplit_lanes = back.ways;
    settings.netsplit_balance = back.balance;
    settings.netsplit_balance_adapters = back.balanceAdapters;
    if (m_current >= m_rules.size()) m_current = -1;
    commit(false);
}

void TrafficMapPage::apply() {
    emit applyRequested();
    updateRestartBar();
}

void TrafficMapPage::updateRestartBar() {
    const auto applied = Configs::Split::Applied();
    m_restartBar->setVisible(m_vpnInfo().running && !applied.isNull() && configSignature() != applied);
}

TrafficMapPage::Snapshot TrafficMapPage::snapshot() const {
    const auto &settings = *Configs::dataManager->settingsRepo;
    return {Configs::Split::Serialize(m_rules), settings.netsplit_direct_adapter, settings.netsplit_vpn_adapter,
            settings.netsplit_lanes, settings.netsplit_balance_adapters, settings.netsplit_balance};
}

QString TrafficMapPage::configSignature() {
    const auto &settings = *Configs::dataManager->settingsRepo;
    return Configs::Split::Signature(settings.netsplit_enabled, settings.netsplit_rules, settings.netsplit_direct_adapter,
                                     settings.netsplit_vpn_adapter, settings.netsplit_lanes, settings.netsplit_balance,
                                     settings.netsplit_balance_adapters);
}

QList<QPair<Path, QString>> TrafficMapPage::ways() {
    QList<QPair<Path, QString>> list;
    for (const auto &line : Configs::dataManager->settingsRepo->netsplit_lanes.split(u'\n', Qt::SkipEmptyParts)) {
        list.append({line.section(u'\t', 0, 0) == QLatin1String("vpn") ? Path::Vpn : Path::Direct, line.section(u'\t', 1)});
    }
    return list;
}

void TrafficMapPage::setWays(const QList<QPair<Path, QString>> &list) {
    QStringList lines;
    for (const auto &[path, adapter] : list) {
        const auto line = (path == Path::Vpn ? QStringLiteral("vpn\t") : QStringLiteral("direct\t")) + adapter;
        if (!adapter.isEmpty() && !lines.contains(line)) lines << line;
    }
    Configs::dataManager->settingsRepo->netsplit_lanes = lines.join(u'\n');
}

void TrafficMapPage::rewireWay(Path path, const QString &from, const QString &to) {
    auto &settings = *Configs::dataManager->settingsRepo;
    settings.netsplit_enabled = true;
    if (from.isEmpty()) {
        // The plain way: everything that names no adapter follows it, which one choice of adapter replaces balancing for.
        (path == Path::Vpn ? settings.netsplit_vpn_adapter : settings.netsplit_direct_adapter) = to;
        if (!to.isEmpty()) settings.netsplit_balance = false;
    } else {
        for (auto &rule : m_rules) {
            if (rule.path == path && rule.adapter == from) rule.adapter = to;
        }
        auto list = ways();
        for (auto &way : list) {
            if (way.first == path && way.second == from) way.second = to;
        }
        setWays(list);
    }
    commit();
}

void TrafficMapPage::dropLive(const QString &program, const QString &programPath, const QString &host, Path path, const QString &adapter) {
    const bool site = !host.isEmpty();
    const auto app = TrafficAddDialog::ProgramValue(program, programPath);
    const auto match = site ? Match::Sites : Match::Apps;
    const auto value = site ? host : app;
    const auto apps = site && !program.isEmpty() ? QStringList{app} : QStringList();
    const auto usual = Configs::Split::DirectByDefault() ? Path::Direct : Path::Vpn;
    if (path != usual || !adapter.isEmpty() || !Configs::Split::Unroute(m_rules, match, value, path, apps)) {
        if (Configs::Split::Put(m_rules, match, value, path, adapter, apps) < 0) return;
    }
    Configs::dataManager->settingsRepo->netsplit_enabled = true;
    m_current = -1;
    commit();
    pollFlows();
}

void TrafficMapPage::showAddWayMenu(const QPoint &globalPos) {
    QMenu menu(this);
    for (const auto path : {Path::Direct, Path::Vpn}) {
        for (const auto &adapter : std::as_const(m_adapters)) {
            const auto label = path == Path::Direct ? tr("Direct through %1") : tr("VPN through %1");
            menu.addAction(label.arg(adapter.name), this, [this, path, name = adapter.name] {
                auto list = ways();
                list.append({path, name});
                setWays(list);
                commit();
            })->setEnabled(!ways().contains({path, adapter.name}));
        }
        menu.addSeparator();
    }
    menu.addAction(tr("Another location..."), this, &TrafficMapPage::addLocation);
    menu.exec(globalPos);
}

QString TrafficMapPage::locationName(int id) {
    const auto profile = Configs::dataManager->profilesRepo->GetProfile(id);
    return profile && profile->outbound ? profile->outbound->DisplayName() : tr("Deleted config");
}

void TrafficMapPage::addLocation() {
    QDialog dialog(window());
    dialog.setWindowTitle(tr("Add location"));
    auto *layout = new QVBoxLayout(&dialog);
    layout->setSpacing(8);

    auto *top = new QHBoxLayout;
    auto *search = new QLineEdit(&dialog);
    search->setPlaceholderText(tr("Search your configs"));
    search->setClearButtonEnabled(true);
    auto *pingAll = button(tr("Ping all"), "zap", &dialog);
    top->addWidget(search, 1);
    top->addWidget(pingAll);
    layout->addLayout(top);

    // The Home page's own list, so groups and configs look and read the same here.
    auto *model = new ServerListModel(&dialog);
    auto *list = new ServerListView;
    list->setProperty("picker", true);
    list->setModel(model);
    list->setSelectionMode(QAbstractItemView::SingleSelection);
    auto *scroll = new QScrollArea(&dialog);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    auto *holder = new QWidget(scroll);
    auto *holderLayout = new QVBoxLayout(holder);
    holderLayout->setContentsMargins(0, 0, 0, 0);
    holderLayout->addWidget(list);
    holderLayout->addStretch(1);
    scroll->setWidget(holder);
    layout->addWidget(scroll, 1);

    auto *hint = new QLabel(tr("Press the lightning on a group or a config to measure its ping."), &dialog);
    hint->setWordWrap(true);
    hint->setEnabled(false);
    layout->addWidget(hint);
    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Cancel, &dialog);
    auto *add = buttons->addButton(tr("Add location"), QDialogButtonBox::AcceptRole);
    add->setEnabled(false);
    layout->addWidget(buttons);

    int chosen = -1;
    QSet<int> open{Configs::dataManager->settingsRepo->current_group};
    const auto reopen = [&] {
        for (const int gid : std::as_const(open)) list->expandGroup(gid);
    };
    const auto ping = [](const QList<int> &ids) {
        if (!ids.isEmpty()) Engine::host()->queueUrlTests(ids, {});
    };
    const auto groupIds = [](int gid) {
        const auto group = Configs::dataManager->groupsRepo->GetGroup(gid);
        return group ? group->Profiles() : QList<int>();
    };
    connect(list->selectionModel(), &QItemSelectionModel::selectionChanged, &dialog, [&] {
        const auto rows = list->selectionModel()->selectedRows();
        if (!rows.isEmpty() && !ServerListModel::isGroup(rows.first()))
            chosen = rows.first().data(ServerListModel::ProfileIdRole).toInt();
        add->setEnabled(chosen >= 0);
    });
    connect(list, &ServerListView::groupToggled, &dialog, [&](int gid, bool expanded) {
        if (expanded) open.insert(gid);
        else open.remove(gid);
    });
    connect(list, &ServerListView::groupInfoClicked, &dialog, [&](int gid) {
        open.insert(gid);
        list->expandGroup(gid);
        ping(groupIds(gid));
    });
    connect(list, &ServerListView::profileInfoClicked, &dialog, [&](int, int id) { ping({id}); });
    connect(list, &ServerListView::profileActivated, &dialog, [&](int, int id) {
        chosen = id;
        dialog.accept();
    });
    connect(pingAll, &QPushButton::clicked, &dialog, [&] {
        QList<int> ids;
        for (const int gid : Configs::dataManager->groupsRepo->GetGroupsTabOrder()) ids << groupIds(gid);
        ping(ids);
    });
    connect(search, &QLineEdit::textChanged, &dialog, [&](const QString &text) {
        if (!model->setFilter(text)) return;
        if (text.trimmed().isEmpty()) reopen();
        else list->expandAll();
    });
    // Results land one by one while the tests run.
    QTimer results;
    connect(&results, &QTimer::timeout, &dialog, [&] { model->syncAll(); });
    results.start(700);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    reopen();
    dialog.resize(460, 620);
    search->setFocus();
    if (dialog.exec() != QDialog::Accepted || chosen < 0) return;

    auto next = ways();
    next.append({Path::Vpn, Configs::Split::LocationKey(chosen)});
    setWays(next);
    Configs::dataManager->settingsRepo->netsplit_enabled = true;
    commit();
}

void TrafficMapPage::removeWay(Path path, const QString &adapter) {
    auto list = ways();
    list.removeAll({path, adapter});
    setWays(list);
    // Cards on a removed location fall back to the main VPN rather than bringing it back.
    if (Configs::Split::LocationOf(adapter) >= 0) {
        for (auto &rule : m_rules) {
            if (rule.path == path && rule.adapter == adapter) rule.adapter.clear();
        }
    }
    commit();
}

void TrafficMapPage::checkLocations() {
    const auto &settings = *Configs::dataManager->settingsRepo;
    const bool running = m_vpnInfo().running && API::defaultClient != nullptr && API::defaultClient->IsConnected();
    const auto wanted = settings.netsplit_enabled
                            ? Configs::Split::Locations(Configs::Split::Parse(settings.netsplit_rules), settings.netsplit_lanes)
                            : QList<int>();
    if (!running || wanted.isEmpty()) {
        m_misses.clear();
        publishBroken();
        return;
    }
    // A change still waiting for its reconnect says nothing about the server yet.
    if (m_checking || configSignature() != Configs::Split::Applied()) return;

    const auto live = Configs::Split::LiveLocations();
    const auto built = live.values();
    // One the config could not be built with is broken for sure.
    for (const int id : wanted) {
        if (!built.contains(id)) m_misses[id] = 2;
    }
    publishBroken();
    if (live.isEmpty()) return;

    m_checking = true;
    const QPointer<TrafficMapPage> self(this);
    const auto url = settings.test_latency_url.toStdString();
    runOnNewThread([self, live, url] {
        libcore::TestReq request;
        request.test_current = true;
        request.url = url;
        for (auto it = live.cbegin(); it != live.cend(); ++it) request.outbound_tags.push_back(it.key().toStdString());
        bool ok = false;
        const auto reply = API::defaultClient->Test(&ok, request);
        runOnUiThread([self, live, ok, reply] {
            if (!self) return;
            self->m_checking = false;
            if (!ok) return;
            for (const auto &result : reply.results) {
                const int id = live.value(QString::fromStdString(result.outbound_tag.value_or("")), -1);
                // Inconclusive: the local network was down, which is not the location's fault.
                if (id < 0 || result.inconclusive.value_or(false)) continue;
                if (result.error.value_or("").empty()) self->m_misses.remove(id);
                else ++self->m_misses[id];
            }
            self->publishBroken();
        });
    });
}

void TrafficMapPage::publishBroken() {
    QStringList keys, names;
    for (auto it = m_misses.cbegin(); it != m_misses.cend(); ++it) {
        if (it.value() < 2) continue;
        keys << Configs::Split::LocationKey(it.key());
        names << locationName(it.key());
    }
    keys.sort();
    names.sort();
    if (keys == m_broken && names == m_brokenNames) return;
    m_broken = keys;
    m_brokenNames = names;
    refresh();
    emit brokenChanged(names);
}

void TrafficMapPage::showWayMenu(Path path, const QString &adapter, const QPoint &globalPos) {
    if (path == Path::Block) return;
    QMenu menu(this);
    if (Configs::Split::LocationOf(adapter) >= 0) {
        menu.addAction(tr("Remove this location"), this, [this, path, adapter] { removeWay(path, adapter); });
    } else {
        auto *move = menu.addMenu(tr("Leaves through"));
        const auto option = [&](const QString &label, const QString &name) {
            auto *action = move->addAction(label, this, [this, path, adapter, name] { rewireWay(path, adapter, name); });
            action->setCheckable(true);
            const auto &settings = *Configs::dataManager->settingsRepo;
            action->setChecked(name == (!adapter.isEmpty() ? adapter : path == Path::Vpn ? settings.netsplit_vpn_adapter : settings.netsplit_direct_adapter));
        };
        option(tr("Automatic"), {});
        for (const auto &it : std::as_const(m_adapters)) option(it.name, it.name);
        if (ways().contains({path, adapter})) menu.addAction(tr("Remove this way"), this, [this, path, adapter] { removeWay(path, adapter); });
    }
    menu.exec(globalPos);
}

// Everything a card can do, without leaving the map.
void TrafficMapPage::showMenu(int index, const QPoint &globalPos) {
    QMenu menu(this);
    if (index < 0 || index >= m_rules.size()) {
        menu.addAction(tr("Add apps"), this, [this] { openAdd(Match::Apps); });
        menu.addAction(tr("Add sites"), this, [this] { openAdd(Match::Sites); });
        menu.exec(globalPos);
        return;
    }
    const Rule rule = m_rules[index];
    const bool apps = rule.match == Match::Apps;
    menu.addAction(apps ? tr("Add apps to this card...") : tr("Add sites to this card..."), this,
                   [this, index, rule] { openAdd(rule.match, {}, index); });

    auto *travel = menu.addMenu(tr("How it travels"));
    const std::pair<Path, QString> choices[] = {{Path::Vpn, tr("VPN")}, {Path::Direct, tr("Direct")}, {Path::Block, tr("Block")}};
    for (const auto &[path, text] : choices) {
        auto *action = travel->addAction(text, this, [this, index, path = path] {
            m_rules[index].path = path;
            commit();
        });
        action->setCheckable(true);
        action->setChecked(rule.path == path);
    }

    auto *leaves = menu.addMenu(tr("Leaves through"));
    leaves->setEnabled(rule.path != Path::Block);
    const auto adapterAction = [&](const QString &label, const QString &name) {
        auto *action = leaves->addAction(label, this, [this, index, name] {
            m_rules[index].adapter = name;
            commit();
        });
        action->setCheckable(true);
        action->setChecked(rule.adapter == name);
    };
    adapterAction(tr("Automatic"), {});
    for (const auto &adapter : std::as_const(m_adapters)) adapterAction(QStringLiteral("%1 (%2)").arg(adapter.name, adapter.kind), adapter.name);

    if (!rule.values.isEmpty()) {
        auto *items = menu.addMenu(apps ? tr("Apps") : tr("Sites and IP ranges"));
        for (const auto &value : rule.values) {
            auto *item = items->addMenu(Configs::Split::DisplayValue(value).replace(u'&', QLatin1String("&&")));
            auto *moveTo = item->addMenu(tr("Move to"));
            const auto moveValue = [this, rule, value](int target) {
                const int changed = Configs::Split::Add(m_rules, {rule.match, {value}, target, {}, rule.path, rule.adapter});
                if (changed >= 0) m_current = changed;
                commit();
            };
            for (int i = 0; i < m_rules.size(); ++i) {
                if (i != index && m_rules[i].match == rule.match)
                    moveTo->addAction(m_rules[i].name, this, [moveValue, i] { moveValue(i); });
            }
            moveTo->addAction(tr("A new card"), this, [moveValue] { moveValue(-1); })->setEnabled(rule.values.size() > 1);
            item->addAction(tr("Remove"), this, [this, index, value] {
                m_rules[index].values.removeAll(value);
                commit();
            });
        }
    }

    menu.addSeparator();
    menu.addAction(rule.enabled ? tr("Turn off") : tr("Turn on"), this, [this, index] {
        m_rules[index].enabled = !m_rules[index].enabled;
        commit();
    });
    menu.addAction(tr("Move up"), this, [this, index] { moveRule(index, index - 1); })->setEnabled(index > 0);
    menu.addAction(tr("Move down"), this, [this, index] { moveRule(index, index + 1); })->setEnabled(index + 1 < m_rules.size());
    menu.addAction(tr("Delete card"), this, [this, index] { removeRule(index); });
    menu.exec(globalPos);
}

void TrafficMapPage::commit(bool remember) {
    auto &settings = *Configs::dataManager->settingsRepo;
    settings.netsplit_rules = Configs::Split::Serialize(m_rules);
    const auto next = snapshot();
    if (remember && next != m_last) {
        m_history << m_last;
        if (m_history.size() > 30) m_history.removeFirst();
    }
    m_last = next;
    settings.Save();
    m_undo->setEnabled(!m_history.isEmpty());
    refresh();
}

void TrafficMapPage::refresh() {
    const auto &settings = *Configs::dataManager->settingsRepo;
    const auto vpn = m_vpnInfo();
    m_loading = true;
    m_enabled->setChecked(settings.netsplit_enabled);
    m_loading = false;

    // Adapters a card names but the system no longer has stay on the map, marked as gone.
    auto adapters = m_adapters;
    for (const auto &rule : std::as_const(m_rules)) {
        const bool known = std::any_of(adapters.cbegin(), adapters.cend(), [&](const TrafficAdapter &a) { return a.name == rule.adapter; });
        if (!rule.adapter.isEmpty() && !rule.adapter.startsWith(u'#') && !known) adapters.append({rule.adapter, {}, {}, false, false});
    }
    const auto shared = balanceAdapters();
    m_loading = true;
    m_balance->setChecked(settings.netsplit_balance);
    m_loading = false;
    m_balancePick->setVisible(settings.netsplit_balance);
    QHash<QString, QString> locations;
    for (const int id : Configs::Split::Locations(m_rules, settings.netsplit_lanes))
        locations.insert(Configs::Split::LocationKey(id), locationName(id));
    for (const auto &rule : std::as_const(m_rules)) {
        if (const int id = Configs::Split::LocationOf(rule.adapter); id >= 0) locations.insert(rule.adapter, locationName(id));
    }
    m_view->setData({m_rules, adapters, vpn.name, settings.netsplit_enabled, vpn.running,
                     settings.netsplit_balance && shared.size() > 1 ? shared : QStringList(),
                     settings.netsplit_enabled ? settings.netsplit_direct_adapter : QString(),
                     settings.netsplit_enabled && vpn.pinnable ? settings.netsplit_vpn_adapter : QString(), ways(), locations, m_broken});
    m_view->select(m_current);

    QStringList notices;
    const auto used = [this](const auto &test) { return std::any_of(m_rules.cbegin(), m_rules.cend(), [&](const Rule &r) { return r.enabled && test(r); }); };
    if (!settings.spmode_vpn && used([](const Rule &r) { return r.match == Match::Apps || !r.apps.isEmpty(); }))
        notices << tr("Turn Tun mode on: apps such as games ignore the system proxy, so their cards only work with Tun.");
    if (!vpn.pinnable && used([](const Rule &r) { return r.path == Path::Vpn && !r.adapter.isEmpty() && !r.adapter.startsWith(u'#'); }))
        notices << tr("This profile cannot be tied to one adapter: its VPN cards leave through the automatic one.");
    if (settings.netsplit_balance) {
        const auto up = std::count_if(shared.cbegin(), shared.cend(), [this](const QString &name) {
            return std::any_of(m_adapters.cbegin(), m_adapters.cend(), [&](const TrafficAdapter &a) { return a.name == name; });
        });
        if (up < 2) notices << tr("Load balancing needs two connected adapters. Choose them with the Adapters button.");
        else if (!vpn.pinnable) notices << tr("This profile cannot use two adapters at once: only direct traffic is shared.");
    }
    for (const auto &wired : {settings.netsplit_direct_adapter, settings.netsplit_vpn_adapter}) {
        if (wired.isEmpty() || !settings.netsplit_enabled || settings.netsplit_balance) continue;
        if (std::none_of(m_adapters.cbegin(), m_adapters.cend(), [&](const TrafficAdapter &a) { return a.name == wired; }))
            notices << tr("%1 is not connected, so the traffic wired to it cannot leave.").arg(wired);
    }
    if (!vpn.pinnable && !settings.netsplit_vpn_adapter.isEmpty() && !settings.netsplit_balance)
        notices << tr("This profile cannot be tied to one adapter: its VPN cards leave through the automatic one.");
    notices.removeDuplicates();
    m_notice->setText(notices.join(u'\n'));
    m_notice->setVisible(!notices.isEmpty() && (settings.netsplit_enabled || settings.netsplit_balance));
    refreshInspector();
    updateRestartBar();
}

void TrafficMapPage::refreshInspector() {
    auto *rule = current();
    m_panel->setVisible(rule != nullptr);
    m_emptyPanel->setVisible(rule == nullptr);
    placeInspector();
    if (!rule) return;
    m_loading = true;
    const bool apps = rule->match == Match::Apps;
    if (m_name->text() != rule->name) m_name->setText(rule->name);
    m_ruleEnabled->setChecked(rule->enabled);
    QStringList only;
    for (const auto &app : std::as_const(rule->apps)) only << Configs::Split::DisplayValue(app);
    m_valuesTitle->setText(apps           ? tr("Apps")
                           : only.isEmpty() ? tr("Sites and IP ranges")
                                            : tr("Sites and IP ranges, only for %1").arg(only.join(QStringLiteral(", "))));
    m_valuesTitle->setWordWrap(true);
    m_valueInput->setPlaceholderText(apps ? tr("%1, then Enter").arg(QStringLiteral(EXAMPLE_PROGRAM)) : tr("youtube.com, then Enter"));
    m_values->clear();
    for (const auto &value : std::as_const(rule->values)) {
        auto *item = new QListWidgetItem(m_values);
        auto *row = new QWidget(m_values);
        auto *line = new QHBoxLayout(row);
        line->setContentsMargins(8, 2, 4, 2);
        auto *label = new QLabel(Configs::Split::DisplayValue(value), row);
        label->setTextFormat(Qt::PlainText);
        label->setToolTip(value);
        line->addWidget(label, 1);
        auto *drop = button({}, "x", row);
        drop->setFlat(true);
        drop->setFixedSize(26, 26);
        drop->setToolTip(tr("Remove"));
        connect(drop, &QPushButton::clicked, this, [this, value] {
            // After this click is done: the row holding the button is rebuilt.
            QTimer::singleShot(0, this, [this, value] {
                auto *card = current();
                if (!card) return;
                card->values.removeAll(value);
                commit();
            });
        });
        line->addWidget(drop);
        item->setSizeHint(QSize(0, 32));
        m_values->setItemWidget(item, row);
    }
    m_pick->setVisible(apps);
    if (auto *b = m_path->button(int(rule->path))) b->setChecked(true);
    m_adapter->clear();
    m_adapter->addItem(tr("Automatic"), QString());
    for (const auto &adapter : std::as_const(m_adapters))
        m_adapter->addItem(QStringLiteral("%1 (%2)").arg(adapter.name, adapter.kind), adapter.name);
    if (const int id = Configs::Split::LocationOf(rule->adapter); id >= 0) m_adapter->addItem(locationName(id), rule->adapter);
    if (!rule->adapter.isEmpty() && m_adapter->findData(rule->adapter) < 0)
        m_adapter->addItem(tr("%1 (not connected)").arg(rule->adapter), rule->adapter);
    m_adapter->setCurrentIndex(m_adapter->findData(rule->adapter));
    m_adapter->setVisible(rule->path != Path::Block);
    m_leaves->setVisible(rule->path != Path::Block);
    m_loading = false;
}

void TrafficMapPage::routeLive(const QString &program, const QString &programPath, const QString &host, Path path) {
    const bool site = !host.isEmpty();
    // Under a program, a destination is that program's own: the same address may go another way for others.
    const auto app = TrafficAddDialog::ProgramValue(program, programPath);
    const auto match = site ? Match::Sites : Match::Apps;
    const auto value = site ? host : app;
    const auto apps = site && !program.isEmpty() ? QStringList{app} : QStringList();
    // Back to what happens anyway leaves no rule behind.
    const auto usual = Configs::Split::DirectByDefault() ? Path::Direct : Path::Vpn;
    if (path != usual || !Configs::Split::Unroute(m_rules, match, value, path, apps))
        Configs::Split::Route(m_rules, match, value, path, apps);
    Configs::dataManager->settingsRepo->netsplit_enabled = true;
    m_current = -1;
    commit();
    // Blocking should bite now, not at the next connection.
    pollFlows();
}

QStringList TrafficMapPage::balanceAdapters() {
    return Configs::dataManager->settingsRepo->netsplit_balance_adapters.split(u'\n', Qt::SkipEmptyParts);
}

void TrafficMapPage::showBalanceMenu() {
    QMenu menu(this);
    auto chosen = balanceAdapters();
    QStringList names = chosen;
    for (const auto &adapter : std::as_const(m_adapters)) {
        if (!names.contains(adapter.name)) names << adapter.name;
    }
    for (const auto &name : std::as_const(names)) {
        auto *action = menu.addAction(name);
        action->setCheckable(true);
        action->setChecked(chosen.contains(name));
        connect(action, &QAction::toggled, this, [this, name](bool on) {
            auto next = balanceAdapters();
            next.removeAll(name);
            if (on) next << name;
            auto &settings = *Configs::dataManager->settingsRepo;
            settings.netsplit_balance_adapters = next.join(u'\n');
            commit();
        });
    }
    menu.exec(m_balancePick->mapToGlobal(QPoint(0, m_balancePick->height())));
}

void TrafficMapPage::pollFlows() {
    if (m_polling) return;
    if (!m_vpnInfo().running || API::defaultClient == nullptr || !API::defaultClient->IsConnected()) {
        m_bytes.clear();
        m_view->setFlows({});
        return;
    }
    m_polling = true;
    const QPointer<TrafficMapPage> self(this);
    runOnNewThread([self] {
        const auto reply = API::defaultClient->QueryConnections();
        runOnUiThread([self, reply] {
            if (!self) return;
            self->m_polling = false;
            const auto now = QDateTime::currentMSecsSinceEpoch();
            const auto elapsed = self->m_polledAt > 0 ? now - self->m_polledAt : 0;
            self->m_polledAt = now;
            const auto &settings = *Configs::dataManager->settingsRepo;
            const auto locations = Configs::Split::LiveLocations();
            QHash<QString, qint64> bytes;
            QHash<QString, TrafficFlow> flows;
            for (const auto &conn : reply.active) {
                if (conn.protocol.value_or("") == "dns") continue;
                // The end of the chain is what really carried it: a load-balanced group hands over to one member.
                const auto tag = QString::fromStdString(conn.chain.empty() ? conn.outbound.value_or("") : conn.chain.front());
                const auto base = Configs::Split::TagBase(tag);
                const auto id = QString::fromStdString(conn.id.value_or(""));
                const qint64 total = conn.upload.value_or(0) + conn.download.value_or(0);
                bytes.insert(id, total);

                TrafficFlow flow;
                flow.path = base == QLatin1String("direct") ? Path::Direct : base == QLatin1String("block") ? Path::Block : Path::Vpn;
                flow.adapter = Configs::Split::TagAdapter(tag);
                if (const int id = locations.value(tag, -1); id >= 0) flow.adapter = Configs::Split::LocationKey(id);
                flow.program = QString::fromStdString(conn.process.value_or(""));
                flow.programPath = QString::fromStdString(conn.process_path.value_or(""));
                auto host = QString::fromStdString(conn.domain.value_or(""));
                if (host.isEmpty()) host = Stats::EndpointHost(QString::fromStdString(conn.dest.value_or("")));
                if (settings.netsplit_enabled) flow.card = Configs::Split::MatchCard(self->m_rules, flow.program, flow.programPath, host);
                // Traffic on the adapter a plain way is wired to belongs to that way, not to one of its own.
                const bool named = flow.card >= 0 && !self->m_rules[flow.card].adapter.isEmpty();
                if (!named && !settings.netsplit_balance && !flow.adapter.isEmpty() &&
                    flow.adapter == (flow.path == Path::Vpn ? settings.netsplit_vpn_adapter : settings.netsplit_direct_adapter))
                    flow.adapter.clear();

                const auto key = QStringLiteral("%1|%2|%3|%4").arg(flow.card).arg(flow.program).arg(int(flow.path)).arg(flow.adapter);
                auto &sum = flows[key];
                flow.connections = sum.connections + 1;
                const qint64 rate = elapsed > 0 && self->m_bytes.contains(id)
                                        ? qMax<qint64>(0, total - self->m_bytes.value(id)) * 1000 / elapsed
                                        : 0;
                flow.speed = sum.speed + rate;
                flow.destinations = sum.destinations;
                auto it = std::find_if(flow.destinations.begin(), flow.destinations.end(),
                                       [&](const TrafficDestination &d) { return d.host == host; });
                if (it == flow.destinations.end()) {
                    flow.destinations.append({host, {}, 0});
                    it = flow.destinations.end() - 1;
                }
                it->ids << id;
                it->speed += rate;
                sum = flow;
            }
            self->m_bytes = bytes;
            auto keys = flows.keys();
            keys.sort();
            QList<TrafficFlow> list;
            for (const auto &key : std::as_const(keys)) list << flows.value(key);
            self->m_view->setFlows(list);
        });
    });
}

QList<TrafficAdapter> TrafficMapPage::systemAdapters() {
    QList<TrafficAdapter> result;
    for (const auto &netif : QNetworkInterface::allInterfaces()) {
        const auto flags = netif.flags();
        if (!flags.testFlag(QNetworkInterface::IsUp) || !flags.testFlag(QNetworkInterface::IsRunning) ||
            flags.testFlag(QNetworkInterface::IsLoopBack)) continue;
        // The core takes the name the system shows: the friendly one on Windows, the device name (eth0, en0) elsewhere.
        const auto name = netif.humanReadableName();
        if (isInternalAdapter(name)) continue;
        QString address;
        for (const auto &entry : netif.addressEntries()) {
            const auto ip = entry.ip();
            if (ip.protocol() != QAbstractSocket::IPv4Protocol || ip.isLinkLocal()) continue;
            address = ip.toString();
            break;
        }
        if (address.isEmpty()) continue;
        const bool wireless = netif.type() == QNetworkInterface::Wifi;
        const auto kind = wireless ? tr("Wi-Fi") : netif.type() == QNetworkInterface::Ethernet ? tr("Cable") : tr("Virtual");
        result.append({name, kind, address, true, wireless});
    }
    return result;
}
