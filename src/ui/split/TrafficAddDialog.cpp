#include "include/ui/split/TrafficAddDialog.h"

#include "include/api/RPC.h"
#include "include/configs/ProcessRules.h"
#include "include/global/Utils.hpp"
#include "include/stats/connections/connectionLister.hpp"
#include "include/ui/setting/ProcessPicker.h"
#include "include/ui/utils/NativeFileDialog.h"
#include "include/ui/utils/ProcessIcon.h"
#include "include/ui/utils/ShellColors.h"
#include "include/ui/utils/SiteIcon.h"

#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QHash>
#include <QHostAddress>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPointer>
#include <QPushButton>
#include <QRegularExpression>
#include <QTabBar>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>

using Configs::Split::Match;
using Configs::Split::Path;
using Configs::Split::Rule;

namespace {
    constexpr int kValueRole = Qt::UserRole;
    constexpr int kSearchRole = Qt::UserRole + 1;
    constexpr int kHostRole = Qt::UserRole + 2;

    struct Site {
        QSet<QString> hosts;
        QSet<QString> programs;
        bool active = false;
    };
}

QString TrafficAddDialog::ProgramValue(const QString &name, const QString &path) {
#ifdef Q_OS_MACOS
    // A .app talks through helpers with other names, so the whole bundle is matched.
    if (path.contains(QLatin1String(".app/"), Qt::CaseInsensitive)) return Configs::ProcessRules::FolderPattern(path);
#else
    Q_UNUSED(path)
#endif
    return name;
}

TrafficAddDialog::TrafficAddDialog(const Request &request, const QList<Rule> &rules, const QList<TrafficAdapter> &adapters, QWidget *parent)
    : QDialog(parent), m_request(request), m_rules(rules) {
    setWindowTitle(tr("Add to Traffic Map"));
    resize(560, 620);
    auto *root = new QVBoxLayout(this);

    m_tabs = new QTabBar(this);
    m_tabs->addTab(tr("Apps"));
    m_tabs->addTab(tr("Sites"));
    m_tabs->setExpanding(false);
    m_tabs->setDrawBase(false);
    m_tabs->setCurrentIndex(request.match == Match::Apps ? 0 : 1);
    m_tabs->setVisible(request.card < 0);
    root->addWidget(m_tabs);

    auto *entry = new QHBoxLayout;
    m_input = new QLineEdit(this);
    m_input->setClearButtonEnabled(true);
    auto *typed = new QPushButton(tr("Add typed"), this);
    typed->setAutoDefault(false);
    m_browse = new QPushButton(tr("Choose file..."), this);
    m_browse->setAutoDefault(false);
    entry->addWidget(m_input, 1);
    entry->addWidget(typed);
    entry->addWidget(m_browse);
    root->addLayout(entry);

    m_list = new QListWidget(this);
    m_list->setIconSize({20, 20});
    m_list->setSelectionMode(QAbstractItemView::NoSelection);
    m_list->setTextElideMode(Qt::ElideRight);
    m_list->setUniformItemSizes(true);
    root->addWidget(m_list, 1);

    auto *cardRow = new QHBoxLayout;
    cardRow->addWidget(new QLabel(tr("Add to:"), this));
    m_card = new QComboBox(this);
    cardRow->addWidget(m_card, 1);
    root->addLayout(cardRow);

    m_newCard = new QWidget(this);
    auto *options = new QHBoxLayout(m_newCard);
    options->setContentsMargins(0, 0, 0, 0);
    m_path = new QButtonGroup(this);
    const auto colors = ShellColors::from(qApp->palette());
    const std::pair<Path, QString> choices[] = {{Path::Vpn, tr("VPN")}, {Path::Direct, tr("Direct")}, {Path::Block, tr("Block")}};
    for (const auto &[path, text] : choices) {
        auto *b = new QPushButton(text, m_newCard);
        b->setCheckable(true);
        b->setAutoDefault(false);
        b->setStyleSheet(QStringLiteral("QPushButton:checked{background:%1;color:white;border:1px solid %1;border-radius:6px;}")
                             .arg(colors.accent.darker(130).name()));
        m_path->addButton(b, int(path));
        options->addWidget(b);
    }
    m_adapter = new QComboBox(m_newCard);
    m_adapter->addItem(tr("Automatic"), QString());
    for (const auto &adapter : adapters) m_adapter->addItem(QStringLiteral("%1 (%2)").arg(adapter.name, adapter.kind), adapter.name);
    options->addWidget(m_adapter, 1);
    root->addWidget(m_newCard);

    auto *tunNote = new QLabel(tr("Turn Tun mode on: apps such as games ignore the system proxy, so their cards only work with Tun."), this);
    tunNote->setWordWrap(true);
    m_tunNote = tunNote;
    root->addWidget(tunNote);

    m_apply = new QCheckBox(tr("Apply now (reconnects)"), this);
    m_apply->setVisible(request.running);
    root->addWidget(m_apply);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Cancel, this);
    m_add = buttons->addButton(tr("Add"), QDialogButtonBox::AcceptRole);
    m_add->setAutoDefault(false);
    buttons->button(QDialogButtonBox::Cancel)->setAutoDefault(false);
    root->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(m_tabs, &QTabBar::currentChanged, this, [this] { switchKind(); });
    connect(m_input, &QLineEdit::textChanged, this, [this] { applyFilter(); });
    connect(m_input, &QLineEdit::returnPressed, this, [this] { addTyped(); });
    connect(typed, &QPushButton::clicked, this, [this] { addTyped(); });
    connect(m_browse, &QPushButton::clicked, this, [this] { browse(); });
    connect(m_card, &QComboBox::currentIndexChanged, this, [this] { updateState(); });
    // A click anywhere on the row ticks it; a click on the box itself has already done so.
    connect(m_list, &QListWidget::itemPressed, this, [this](QListWidgetItem *item) { m_pressedState = item->checkState(); });
    connect(m_list, &QListWidget::itemClicked, this, [this](QListWidgetItem *item) {
        if (item->checkState() == m_pressedState) item->setCheckState(m_pressedState == Qt::Checked ? Qt::Unchecked : Qt::Checked);
    });
    connect(m_list, &QListWidget::itemChanged, this, [this](QListWidgetItem *item) {
        if (m_filling) return;
        auto &set = m_checked[m_tabs->currentIndex()];
        const auto value = item->data(kValueRole).toString();
        if (item->checkState() == Qt::Checked) set.insert(value);
        else set.remove(value);
        updateState();
    });
    connect(&SiteIcon::instance(), &SiteIcon::iconReady, this, [this](const QString &host) {
        m_filling = true;
        for (int i = 0; i < m_list->count(); ++i) {
            if (m_list->item(i)->data(kHostRole).toString() == host) m_list->item(i)->setIcon(SiteIcon::instance().forHost(host));
        }
        m_filling = false;
    });

    for (const auto &value : request.preset) m_checked[m_tabs->currentIndex()].insert(value);
    switchKind();
    if (request.card >= 0) m_card->setCurrentIndex(m_card->findData(request.card));

    auto *timer = new QTimer(this);
    timer->setInterval(2500);
    connect(timer, &QTimer::timeout, this, [this] { poll(); });
    timer->start();
    poll();
    m_input->setFocus();
}

Match TrafficAddDialog::match() const {
    return m_tabs->currentIndex() == 0 ? Match::Apps : Match::Sites;
}

void TrafficAddDialog::switchKind() {
    const bool apps = match() == Match::Apps;
    m_input->setPlaceholderText(apps ? tr("Search, or type a program name and press Enter") : tr("Search, or type a site and press Enter"));
    m_browse->setVisible(apps);

    m_card->blockSignals(true);
    m_card->clear();
    m_card->addItem(tr("A new card"), -1);
    for (int i = 0; i < m_rules.size(); ++i) {
        if (m_rules[i].match == match()) m_card->addItem(m_rules[i].name, i);
    }
    m_card->blockSignals(false);
    if (auto *b = m_path->button(int(apps ? Path::Direct : Path::Vpn))) b->setChecked(true);

    m_list->clear();
    const int kind = m_tabs->currentIndex();
    auto pending = m_checked[kind];
    for (const auto &found : std::as_const(m_found[kind])) {
        put(found, m_checked[kind].contains(found.value));
        pending.remove(found.value);
    }
    // Ticked ahead of being seen (right-clicked, typed): on top, so it is plain what will be added.
    for (const auto &value : std::as_const(pending)) {
        const Found found{value, Configs::Split::DisplayValue(value), {}, apps ? QString() : value, false};
        m_found[kind].append(found);
        put(found, true, 0);
    }
    applyFilter();
    updateState();
}

QListWidgetItem *TrafficAddDialog::put(const Found &found, bool isChecked, int row) {
    m_filling = true;
    auto *item = new QListWidgetItem;
    QStringList parts{found.title};
    if (!found.detail.isEmpty()) parts << found.detail;
    if (const auto card = cardHolding(found.value); !card.isEmpty()) parts << tr("on card \"%1\"").arg(card);
    item->setText(parts.join(QStringLiteral("  ·  ")));
    item->setToolTip(parts.join(u'\n'));
    item->setData(kValueRole, found.value);
    item->setData(kSearchRole, found.value + u' ' + found.title + u' ' + found.detail);
    if (match() == Match::Apps) {
        item->setIcon(ProcessIcon::ForPath(found.iconSource));
    } else {
        item->setData(kHostRole, found.iconSource);
        item->setIcon(SiteIcon::instance().forHost(found.iconSource));
    }
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
    item->setCheckState(isChecked ? Qt::Checked : Qt::Unchecked);
    m_list->insertItem(row < 0 ? m_list->count() : row, item);
    m_filling = false;
    return item;
}

QString TrafficAddDialog::cardHolding(const QString &value) const {
    for (const auto &rule : m_rules) {
        if (rule.match == match() && rule.values.contains(value, Qt::CaseInsensitive)) return rule.name;
    }
    return {};
}

void TrafficAddDialog::poll() {
    if (m_polling) return;
    m_polling = true;
    const Match kind = match();
    const QPointer<TrafficAddDialog> self(this);
    const QString used = tr("used by %1");
    const QString live = tr("Connected now");
    runOnNewThread([self, kind, used, live] {
        QList<Found> found;
        if (kind == Match::Apps) {
            for (const auto &program : ProcessPicker::RunningPrograms()) {
                const auto value = ProgramValue(program.name, program.path);
                if (value.isEmpty() || std::any_of(found.cbegin(), found.cend(), [&](const Found &f) { return f.value == value; })) continue;
                const auto title = value.startsWith(u'^') ? Configs::Split::DisplayValue(value) : program.name;
                found.append({value, title, program.status, program.path, program.connectedNow});
            }
        } else if (API::defaultClient != nullptr && API::defaultClient->IsConnected()) {
            QHash<QString, Site> sites;
            const auto connections = API::defaultClient->QueryConnections();
            const auto take = [&sites](const auto &list, bool active) {
                for (const auto &conn : list) {
                    auto host = QString::fromStdString(conn.domain.value_or(""));
                    if (host.isEmpty()) host = Stats::EndpointHost(QString::fromStdString(conn.dest.value_or("")));
                    host = host.toLower();
                    const QHostAddress address(host);
                    if (host.isEmpty() || host == QLatin1String("localhost") || address.isLoopback() || address.isMulticast() ||
                        address.isBroadcast()) continue;
                    auto &site = sites[Configs::Split::BaseDomain(host)];
                    site.hosts.insert(host);
                    site.active = site.active || active;
                    if (const auto program = QString::fromStdString(conn.process.value_or("")); !program.isEmpty()) site.programs.insert(program);
                }
            };
            take(connections.active, true);
            take(connections.closed, false);
            for (auto it = sites.cbegin(); it != sites.cend(); ++it) {
                QStringList detail;
                QStringList hosts = it->hosts.values();
                hosts.removeAll(it.key());
                hosts.sort();
                if (!hosts.isEmpty()) detail << hosts.mid(0, 3).join(QStringLiteral(", "));
                if (!it->programs.isEmpty()) detail << used.arg(QStringList(it->programs.values()).mid(0, 3).join(QStringLiteral(", ")));
                if (it->active) detail << live;
                found.append({it.key(), it.key(), detail.join(QStringLiteral("  ·  ")), it.key(), it->active});
            }
        }
        std::sort(found.begin(), found.end(), [](const Found &a, const Found &b) {
            if (a.active != b.active) return a.active;
            return a.title.compare(b.title, Qt::CaseInsensitive) < 0;
        });
        runOnUiThread([self, kind, found] {
            if (!self) return;
            self->m_polling = false;
            self->merge(kind, found);
            // The tab changed while this was loading.
            if (kind != self->match()) self->poll();
        });
    });
}

// Rows are only ever added or updated, so nothing moves or vanishes under the pointer.
void TrafficAddDialog::merge(Match kind, const QList<Found> &found) {
    const int index = kind == Match::Apps ? 0 : 1;
    const bool shown = kind == match();
    bool added = false;
    for (const auto &item : found) {
        const auto same = std::find_if(m_found[index].begin(), m_found[index].end(),
                                       [&](const Found &f) { return f.value.compare(item.value, Qt::CaseInsensitive) == 0; });
        if (same == m_found[index].end()) {
            m_found[index].append(item);
            if (shown) put(item, m_checked[index].contains(item.value));
            added = true;
        } else if (same->detail.isEmpty() && !item.detail.isEmpty()) {
            const auto value = same->value;
            *same = item;
            same->value = value;
            if (!shown) continue;
            for (int row = 0; row < m_list->count(); ++row) {
                if (m_list->item(row)->data(kValueRole).toString() != value) continue;
                delete m_list->takeItem(row);
                put(*same, m_checked[index].contains(value), row);
                break;
            }
        }
    }
    if (added && shown) applyFilter();
}

void TrafficAddDialog::addTyped() {
    const bool apps = match() == Match::Apps;
    // Program names may hold spaces, sites never do.
    const QRegularExpression separators(apps ? QStringLiteral("[,;]+") : QStringLiteral("[\\s,;]+"));
    const int kind = m_tabs->currentIndex();
    // Enter after a search should pick what was found, not add the few letters typed to find it.
    QList<QListWidgetItem *> visible;
    for (int i = 0; i < m_list->count(); ++i) {
        if (!m_list->item(i)->isHidden()) visible << m_list->item(i);
    }
    const auto text = m_input->text().trimmed();
    const bool partial = apps ? visible.size() == 1 : !text.contains(u'.') && !text.contains(u':') && !visible.isEmpty();
    if (!text.isEmpty() && partial) {
        visible.first()->setCheckState(Qt::Checked);
        m_input->clear();
        return;
    }
    bool any = false;
    for (const auto &raw : m_input->text().split(separators, Qt::SkipEmptyParts)) {
        auto value = apps ? raw.trimmed() : Configs::Split::NormalizeSite(raw);
        if (value.isEmpty()) continue;
#ifdef Q_OS_WIN
        if (apps && !value.contains(u'.') && !value.contains(u'\\')) value += QStringLiteral(".exe");
#endif
        m_checked[kind].insert(value);
        const bool listed = std::any_of(m_found[kind].cbegin(), m_found[kind].cend(),
                                        [&](const Found &f) { return f.value.compare(value, Qt::CaseInsensitive) == 0; });
        if (!listed) m_found[kind].prepend({value, Configs::Split::DisplayValue(value), {}, apps ? QString() : value, false});
        any = true;
    }
    if (!any) return;
    m_input->clear();
    m_list->clear();
    for (const auto &found : std::as_const(m_found[kind])) put(found, m_checked[kind].contains(found.value));
    applyFilter();
    updateState();
}

void TrafficAddDialog::browse() {
#ifdef Q_OS_WIN
    const QString filters = tr("Programs (*.exe);;All files (*)");
    const QString start = qEnvironmentVariable("ProgramFiles");
#elif defined(Q_OS_MACOS)
    const QString filters = tr("Applications (*.app);;All files (*)");
    const QString start = QStringLiteral("/Applications");
#else
    const QString filters;
    const QString start = QStringLiteral("/usr/bin");
#endif
    const QString file = NativeFileDialog::getOpenFileName(this, tr("Choose a program"), start, filters);
    if (file.isEmpty()) return;
#ifdef Q_OS_MACOS
    const QString value = file.endsWith(QStringLiteral(".app"), Qt::CaseInsensitive)
                              ? Configs::ProcessRules::FolderPattern(file + QStringLiteral("/Contents/MacOS/app"))
                              : QFileInfo(file).fileName();
#else
    const QString value = QFileInfo(file).fileName();
#endif
    m_input->setText(value);
    addTyped();
}

void TrafficAddDialog::applyFilter() {
    const auto needle = m_input->text().trimmed();
    for (int i = 0; i < m_list->count(); ++i) {
        auto *item = m_list->item(i);
        item->setHidden(!needle.isEmpty() && !item->data(kSearchRole).toString().contains(needle, Qt::CaseInsensitive));
    }
}

void TrafficAddDialog::updateState() {
    const int count = int(m_checked[m_tabs->currentIndex()].size());
    m_add->setEnabled(count > 0);
    m_add->setText(count > 0 ? tr("Add (%1)").arg(count) : tr("Add"));
    m_newCard->setVisible(m_card->currentData().toInt() < 0);
    m_tunNote->setVisible(!m_request.tun && match() == Match::Apps);
}

QStringList TrafficAddDialog::checked() const {
    const int kind = m_tabs->currentIndex();
    QStringList values;
    for (const auto &found : m_found[kind]) {
        if (m_checked[kind].contains(found.value)) values << found.value;
    }
    return values;
}

Configs::Split::Addition TrafficAddDialog::addition() const {
    return {match(), checked(), m_card->currentData().toInt(), {}, Path(m_path->checkedId()), m_adapter->currentData().toString()};
}

bool TrafficAddDialog::applyNow() const {
    return m_request.running && m_apply->isChecked();
}
