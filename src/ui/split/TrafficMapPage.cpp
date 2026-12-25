#include "include/ui/split/TrafficMapPage.h"

#include "include/global/Configs.hpp"
#include "include/ui/setting/ProcessPicker.h"
#include "include/ui/utils/LucideIcon.h"
#include "include/ui/utils/ShellColors.h"

#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenu>
#include <QNetworkInterface>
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
#define EXAMPLE_PROGRAM "game.exe"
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
    header->addStretch(1);
    auto *addSites = button(tr("Add sites"), "globe", this);
    auto *addApps = button(tr("Add apps"), "layout-dashboard", this);
    m_apply = button(tr("Apply"), "check", this);
    header->addWidget(addSites);
    header->addWidget(addApps);
    header->addWidget(m_apply);
    root->addLayout(header);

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

    m_emptyPanel = new QLabel(tr("Send chosen sites or apps through the VPN or around it, and pick the network adapter each one uses.\n\n"
                                 "Add a card, or click one to change it. You can also drag its dot onto a way or an adapter."),
                              side);
    static_cast<QLabel *>(m_emptyPanel)->setWordWrap(true);
    static_cast<QLabel *>(m_emptyPanel)->setAlignment(Qt::AlignTop);
    sideLayout->addWidget(m_emptyPanel, 1);

    m_panel = new QWidget(side);
    auto *form = new QVBoxLayout(m_panel);
    form->setContentsMargins(0, 0, 0, 0);
    form->addWidget(caption(tr("Name"), m_panel));
    m_name = new QLineEdit(m_panel);
    form->addWidget(m_name);
    m_ruleEnabled = new QCheckBox(tr("Use this card"), m_panel);
    form->addWidget(m_ruleEnabled);

    m_valuesTitle = caption({}, m_panel);
    form->addWidget(m_valuesTitle);
    m_values = new QListWidget(m_panel);
    m_values->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_values->setMinimumHeight(90);
    form->addWidget(m_values, 1);
    m_valueInput = new QLineEdit(m_panel);
    form->addWidget(m_valueInput);
    auto *valueButtons = new QHBoxLayout;
    m_pick = button(tr("Choose apps..."), "list", m_panel);
    auto *removeValue = button(tr("Remove selected"), "x", m_panel);
    valueButtons->addWidget(m_pick);
    valueButtons->addWidget(removeValue);
    form->addLayout(valueButtons);

    form->addWidget(caption(tr("How it travels"), m_panel));
    auto *paths = new QHBoxLayout;
    paths->setSpacing(4);
    m_path = new QButtonGroup(this);
    const std::pair<Path, QString> choices[] = {{Path::Vpn, tr("VPN")}, {Path::Direct, tr("Direct")}, {Path::Block, tr("Block")}};
    for (const auto &[path, text] : choices) {
        auto *b = button(text, {}, m_panel);
        b->setCheckable(true);
        const auto c = ShellColors::from(qApp->palette());
        b->setStyleSheet(QStringLiteral("QPushButton:checked{background:%1;color:white;border:1px solid %1;border-radius:6px;}")
                             .arg(c.accent.darker(130).name()));
        m_path->addButton(b, int(path));
        paths->addWidget(b);
    }
    form->addLayout(paths);

    form->addWidget(caption(tr("Leaves through"), m_panel));
    m_adapter = new QComboBox(m_panel);
    form->addWidget(m_adapter);

    auto *actions = new QHBoxLayout;
    auto *up = button(QStringLiteral("\u25B2"), {}, m_panel);
    up->setToolTip(tr("Move up: the upper card wins when two match"));
    auto *down = button(QStringLiteral("\u25BC"), {}, m_panel);
    down->setToolTip(tr("Move down"));
    auto *remove = button(tr("Delete card"), "trash-2", m_panel);
    actions->addWidget(up);
    actions->addWidget(down);
    actions->addStretch(1);
    actions->addWidget(remove);
    form->addLayout(actions);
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
    connect(m_apply, &QPushButton::clicked, this, [this] {
        m_dirty = false;
        refresh();
        emit applyRequested();
    });
    connect(addSites, &QPushButton::clicked, this, [this] { addRule({tr("Sites"), true, Match::Sites, {}, Path::Vpn, {}}); });
    connect(addApps, &QPushButton::clicked, this, [this, addApps] {
        QMenu menu(this);
        menu.addAction(tr("Empty card"), this, [this] { addRule({tr("Apps"), true, Match::Apps, {}, Path::Direct, {}}); });
#ifdef Q_OS_WIN
        menu.addAction(QStringLiteral("Valorant"), this, [this] {
            addRule({QStringLiteral("Valorant"), true, Match::Apps,
                     {QStringLiteral("VALORANT-Win64-Shipping.exe"), QStringLiteral("VALORANT.exe"), QStringLiteral("RiotClientServices.exe")},
                     Path::Direct, {}});
        });
#endif
        menu.exec(addApps->mapToGlobal(QPoint(0, addApps->height())));
    });
    connect(m_name, &QLineEdit::textEdited, this, [this](const QString &text) {
        if (auto *rule = current()) {
            rule->name = text;
            commit();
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
        const int index = m_current;
        const auto picked = ProcessPicker::Pick(this, {ProcessPicker::Match::Name, ProcessPicker::Match::Path, ProcessPicker::Match::Folder});
        if (index == m_current) addValues(picked);
    });
    connect(removeValue, &QPushButton::clicked, this, [this] {
        auto *rule = current();
        if (!rule) return;
        for (auto *item : m_values->selectedItems()) rule->values.removeAll(item->text());
        commit();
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
    const auto move = [this](int step) {
        const int to = m_current + step;
        if (!current() || to < 0 || to >= m_rules.size()) return;
        m_rules.swapItemsAt(m_current, to);
        m_current = to;
        commit();
    };
    connect(up, &QPushButton::clicked, this, [move] { move(-1); });
    connect(down, &QPushButton::clicked, this, [move] { move(1); });
    connect(remove, &QPushButton::clicked, this, [this] {
        if (!current()) return;
        m_rules.removeAt(m_current);
        m_current = -1;
        commit();
    });

    reload();
}

void TrafficMapPage::reload() {
    const auto &settings = *Configs::dataManager->settingsRepo;
    m_rules = Configs::Split::Parse(settings.netsplit_rules);
    m_adapters = systemAdapters();
    if (m_current >= m_rules.size()) m_current = -1;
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
}

void TrafficMapPage::hideEvent(QHideEvent *event) {
    QWidget::hideEvent(event);
    m_poll->stop();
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
        m_side->setFixedWidth(width() < 1200 ? 270 : 320);
        m_side->setVisible(true);
    }
}

Rule *TrafficMapPage::current() {
    return m_current >= 0 && m_current < m_rules.size() ? &m_rules[m_current] : nullptr;
}

void TrafficMapPage::addRule(Rule rule) {
    auto &settings = *Configs::dataManager->settingsRepo;
    // The first card turns the map on, or adding it would change nothing.
    if (m_rules.isEmpty()) settings.netsplit_enabled = true;
    m_rules.append(std::move(rule));
    m_current = m_rules.size() - 1;
    commit();
    m_valueInput->setFocus();
}

void TrafficMapPage::addValues(const QStringList &values) {
    auto *rule = current();
    if (!rule) return;
    for (const auto &raw : values) {
        const auto value = rule->match == Match::Sites ? Configs::Split::NormalizeSite(raw) : raw.trimmed();
        if (!value.isEmpty() && !rule->values.contains(value)) rule->values << value;
    }
    commit();
}

void TrafficMapPage::commit() {
    auto &settings = *Configs::dataManager->settingsRepo;
    settings.netsplit_rules = Configs::Split::Serialize(m_rules);
    m_dirty = settings.Save() || m_dirty;
    refresh();
}

void TrafficMapPage::refresh() {
    const auto &settings = *Configs::dataManager->settingsRepo;
    const auto vpn = m_vpnInfo();
    m_loading = true;
    m_enabled->setChecked(settings.netsplit_enabled);
    m_loading = false;
    m_apply->setEnabled(m_dirty && vpn.running);
    m_apply->setToolTip(vpn.running ? tr("Restart the running profile with these cards") : tr("Takes effect the next time you connect"));

    // Adapters a card names but the system no longer has stay on the map, marked as gone.
    auto adapters = m_adapters;
    for (const auto &rule : std::as_const(m_rules)) {
        const bool known = std::any_of(adapters.cbegin(), adapters.cend(), [&](const TrafficAdapter &a) { return a.name == rule.adapter; });
        if (!rule.adapter.isEmpty() && !known) adapters.append({rule.adapter, {}, {}, false, false});
    }
    m_view->setData(m_rules, adapters, vpn.name, settings.netsplit_enabled);
    m_view->select(m_current);

    QStringList notices;
    const auto used = [this](const auto &test) { return std::any_of(m_rules.cbegin(), m_rules.cend(), [&](const Rule &r) { return r.enabled && test(r); }); };
    if (!settings.spmode_vpn && used([](const Rule &r) { return r.match == Match::Apps; }))
        notices << tr("Turn Tun mode on: apps such as games ignore the system proxy, so their cards only work with Tun.");
    if (!vpn.pinnable && used([](const Rule &r) { return r.path == Path::Vpn && !r.adapter.isEmpty(); }))
        notices << tr("This profile cannot be tied to one adapter: its VPN cards leave through the automatic one.");
    m_notice->setText(notices.join(u'\n'));
    m_notice->setVisible(!notices.isEmpty() && settings.netsplit_enabled);
    refreshInspector();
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
    m_valuesTitle->setText(apps ? tr("Apps") : tr("Sites and IP ranges"));
    m_valueInput->setPlaceholderText(apps ? tr("%1, then Enter").arg(QStringLiteral(EXAMPLE_PROGRAM)) : tr("youtube.com, then Enter"));
    m_values->clear();
    m_values->addItems(rule->values);
    m_pick->setVisible(apps);
    if (auto *b = m_path->button(int(rule->path))) b->setChecked(true);
    m_adapter->clear();
    m_adapter->addItem(tr("Automatic"), QString());
    for (const auto &adapter : std::as_const(m_adapters))
        m_adapter->addItem(QStringLiteral("%1 (%2)").arg(adapter.name, adapter.kind), adapter.name);
    if (!rule->adapter.isEmpty() && m_adapter->findData(rule->adapter) < 0)
        m_adapter->addItem(tr("%1 (not connected)").arg(rule->adapter), rule->adapter);
    m_adapter->setCurrentIndex(m_adapter->findData(rule->adapter));
    m_adapter->setEnabled(rule->path != Path::Block);
    m_loading = false;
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
