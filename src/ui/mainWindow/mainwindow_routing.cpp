#include "include/ui/mainwindow.h"
#include "include/configs/ExitThrough.h"
#include "include/configs/sub/RouteUpdater.hpp"

#include <QAction>
#include <QApplication>
#include <QClipboard>
#include <QComboBox>
#include <QDateTime>
#include <QLocale>
#include <QPointer>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QSet>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPushButton>
#include <QScrollArea>
#include <QToolButton>
#include <QVBoxLayout>
#include <functional>

#include "include/configs/ExitThrough.h"
#include "include/database/GroupsRepo.h"
#include "include/database/ProfilesRepo.h"
#include "include/database/RoutesRepo.h"
#include "include/engine/EngineEvents.h"
#include "include/engine/connection/ConnectionManager.h"
#include "include/engine/services/RouteService.h"
#include "include/global/Configs.hpp"
#include "include/global/RunningProfiles.hpp"
#include "include/ui/mainWindow/MainWindowInternal.h"
#include "include/ui/utils/LucideIcon.h"
#include "include/ui/utils/ShellColors.h"
#include "include/ui/widget/SettingsPage.h"

// The Routing page: pick the active routing profile, add, copy, share or remove profiles, and reach the
// advanced pieces (DNS, WARP, rule editor) without a maze of tabs. Rule editing itself still uses the
// full rule editor, embedded in the window.

void MainWindow::syncRoutingActionStates() {
    const auto &settings = *Configs::dataManager->settingsRepo;
    const auto exit = Configs::ExitOf(settings.exit_through);
    ui->actionAdblock->setChecked(settings.adblock_enable);
    ui->menu_exit_server->setChecked(exit == Configs::ExitThrough::Server);
    ui->menu_exit_warp->setChecked(exit == Configs::ExitThrough::Warp);
    ui->actionWarp->setChecked(exit == Configs::ExitThrough::Warp);
}

void MainWindow::setupRoutingPage() {
    pageRouting = SettingsPage::newScrollPage(ui->pages, routingBody);
    // Rebuilt every time the page is shown: profiles change from the editor, the API and the connect card.
    connect(ui->pages, &QStackedWidget::currentChanged, this, [this] {
        if (ui->pages->currentWidget() == pageRouting) rebuildRoutingPage();
    });
}

void MainWindow::rebuildRoutingPage() {
    if (routingBody == nullptr) return;
    SettingsPage::clearPage(routingBody);
    auto *body = routingBody->parentWidget();
    const auto &repo = Configs::dataManager->routesRepo;
    const int activeId = Configs::ActiveRouteId();
    const auto sc = ShellColors::from(qApp->palette());

    // Header: title, what this is, and how to add a profile.
    auto *top = new QHBoxLayout;
    auto *titleCol = new QVBoxLayout;
    auto *title = new QLabel(tr("Routing"), body);
    title->setObjectName(QStringLiteral("pageTitle"));
    auto *hint = new QLabel(tr("A routing profile decides which traffic goes through the proxy, which goes direct and which is blocked."), body);
    hint->setObjectName(QStringLiteral("cardSubtitle"));
    hint->setWordWrap(true);
    titleCol->addWidget(title);
    titleCol->addWidget(hint);
    top->addLayout(titleCol, 1);

    auto *newBtn = new QPushButton(tr("New"), body);
    newBtn->setIcon(Lucide::icon(QStringLiteral("plus"), sc.text, sc.text, 16));
    newBtn->setCursor(Qt::PointingHandCursor);
    connect(newBtn, &QPushButton::clicked, this, [this, newBtn] {
        QMenu menu(this);
        const QColor fg = palette().color(QPalette::WindowText);
        menu.addAction(Lucide::icon(QStringLiteral("sliders-horizontal"), fg, fg, 16), tr("Rule list"));
        auto *raw = menu.addAction(Lucide::icon(QStringLiteral("file-code"), fg, fg, 16), tr("Raw JSON"));
        auto *remote = menu.addAction(Lucide::icon(QStringLiteral("cloud-download"), fg, fg, 16), tr("From URL (remote)"));
        menu.addSeparator();
        auto *import = menu.addAction(Lucide::icon(QStringLiteral("clipboard-paste"), fg, fg, 16), tr("Import from clipboard"));
        auto *chosen = menu.exec(newBtn->mapToGlobal(QPoint(newBtn->width() - menu.sizeHint().width(), newBtn->height() + 4)));
        if (chosen == nullptr) return;
        if (chosen == import) {
            const QString clip = QApplication::clipboard()->text().trimmed();
            QString fatal, warnings;
            bool wasOld = false;
            int newEndpoints = 0;
            auto profile = Configs::RouteProfile::FromShareInput(clip, &fatal, &warnings, &wasOld, false, &newEndpoints);
            if (!profile) {
                QMessageBox::warning(this, tr("Import"), tr("The clipboard does not hold a routing profile.") + (fatal.isEmpty() ? QString() : "\n" + fatal));
                return;
            }
            if (QMessageBox::question(this, tr("Import"), tr("Import routing profile \"%1\"?").arg(profile->name)) != QMessageBox::Yes) return;
            if (newEndpoints > 0) profile = Configs::RouteProfile::FromShareInput(clip, &fatal, &warnings, &wasOld);
            if (profile == nullptr) return;
            if (const auto error = Engine::RouteService::Add(profile)) MW_show_log(error->message);
            rebuildRoutingPage();
            return;
        }
        openNewRouteProfileEditor(chosen == raw ? 1 : chosen == remote ? 2 : 0);
    });
    top->addWidget(newBtn, 0, Qt::AlignTop);
    routingBody->addLayout(top);
    routingBody->addSpacing(6);

    // Profiles.
    routingBody->addWidget(SettingsPage::heading(tr("Profiles"), body));
    auto *card = SettingsPage::newCard(body);
    auto *cl = static_cast<QVBoxLayout *>(card->layout());
    const auto profiles = repo->GetAllRouteProfiles();
    bool first = true;
    for (const auto &route : profiles) {
        if (!first) {
            SettingsPage::addCardSeparator(cl, 50);
        }
        first = false;
        QStringList bits;
        bits << (route->isRaw ? tr("Raw JSON") : tr("%n rule(s)", nullptr, int(route->Rules.size())));
        if (route->isRemote) bits << tr("Remote");
        const int id = route->id;
        const bool active = id == activeId;
        const auto sc = ShellColors::from(qApp->palette());
        auto *row = new ListRow(Lucide::pixmap(active ? QStringLiteral("circle-check") : QStringLiteral("circle"), active ? sc.accent : sc.muted, 20),
                                route->name, bits.join(QStringLiteral("  ·  ")), 54, false, active ? tr("Active") : QString(), card);
        row->onClick = [this, id] {
            connection()->chooseRoute(id);
            updateConnectCard();
            rebuildRoutingPage();
        };
        auto *edit = row->addButton(QStringLiteral("pencil"), tr("Edit rules"));
        connect(edit, &QToolButton::clicked, this, [this, id] { openRouteProfileEditor(id); });
        auto *more = row->addButton(QStringLiteral("ellipsis"), tr("More"));
        connect(more, &QToolButton::clicked, this, [this, more, id, route] {
            QMenu menu(this);
            const QColor fg = palette().color(QPalette::WindowText);
            auto *dup = menu.addAction(Lucide::icon(QStringLiteral("copy"), fg, fg, 16), tr("Duplicate"));
            auto *share = menu.addAction(Lucide::icon(QStringLiteral("link"), fg, fg, 16), tr("Copy share link"));
            menu.addSeparator();
            auto *del = menu.addAction(Lucide::icon(QStringLiteral("trash-2"), fg, fg, 16), tr("Delete"));
            auto *chosen = menu.exec(more->mapToGlobal(QPoint(more->width() - menu.sizeHint().width(), more->height() + 2)));
            if (chosen == nullptr) return;
            if (chosen == dup) {
                auto copy = std::make_shared<Configs::RouteProfile>(*route);
                copy->name += tr(" copy");
                copy->id = -1;
                copy->source_gid = -1;
                if (const auto error = Engine::RouteService::Commit({copy}, {})) MW_show_log(error->message);
            } else if (chosen == share) {
                QString warnings;
                QApplication::clipboard()->setText(route->ToShareLink(&warnings));
            } else if (chosen == del) {
                if (Configs::dataManager->routesRepo->GetAllRouteProfileIds().size() <= 1) {
                    QMessageBox::warning(this, tr("Routing"), tr("There must be at least one routing profile."));
                    return;
                }
                if (QMessageBox::question(this, tr("Delete"), tr("Delete routing profile \"%1\"?").arg(route->name)) != QMessageBox::Yes) return;
                if (const auto error = Engine::RouteService::Delete(id)) MW_show_log(error->message);
            }
            updateConnectCard();
            rebuildRoutingPage();
        });
        cl->addWidget(row);
    }
    routingBody->addWidget(card);

    // Presets: the downloadable country profiles live in the old routing menu.
    QList<QAction *> presets;
    for (QAction *a : ui->menuRouting_Menu->actions()) {
        if (a->menu() != nullptr && a->menu()->title() == tr("Download routing profile")) presets = a->menu()->actions();
    }
    if (!presets.isEmpty()) {
        routingBody->addSpacing(8);
        routingBody->addWidget(SettingsPage::heading(tr("Download a ready-made profile"), body));
        auto *presetCard = SettingsPage::newCard(body);
        auto *pl = static_cast<QVBoxLayout *>(presetCard->layout());
        for (QAction *preset : std::as_const(presets)) {
            if (preset != presets.first()) SettingsPage::addCardSeparator(pl, 50);
            const QString country = preset->data().toString();
            const auto downloaded = presetProfiles(country);
            const bool have = !downloaded.isEmpty();
            qint64 updatedAt = 0;
            for (const auto &route : downloaded) updatedAt = std::max(updatedAt, route->remoteLastUpdate);
            QString detail = tr("Not downloaded");
            if (!preset->isEnabled()) detail = have ? tr("Checking for updates...") : tr("Downloading...");
            else if (have && updatedAt == 0) detail = tr("Downloaded, never updated");
            else if (have) detail = tr("Downloaded · last checked %1").arg(QLocale().toString(QDateTime::fromSecsSinceEpoch(updatedAt), QLocale::ShortFormat));
            auto *row = new ListRow(Lucide::pixmap(have ? QStringLiteral("circle-check") : QStringLiteral("cloud-download"), have ? sc.accent : sc.muted, 20),
                                    preset->property("presetName").toString(), detail, 54, false, QString(), presetCard);
            const QPointer<QAction> action(preset);
            const auto run = [action] { if (action) action->trigger(); };
            row->onClick = run;
            auto *button = row->addButton(have ? QStringLiteral("refresh-cw") : QStringLiteral("cloud-download"), have ? tr("Check for updates") : tr("Download"));
            button->setEnabled(preset->isEnabled());
            // Queued: the action rebuilds this page, the button included.
            connect(button, &QToolButton::clicked, this, run, Qt::QueuedConnection);
            pl->addWidget(row);
        }
        routingBody->addWidget(presetCard);
    }

    // Traffic that leaves through another config than the selected one, all inside the same running core.
    routingBody->addSpacing(8);
    routingBody->addWidget(SettingsPage::heading(tr("Through other configs"), body));
    {
        auto *viaCard = SettingsPage::newCard(body);
        auto *vl = static_cast<QVBoxLayout *>(viaCard->layout());
        const auto active = repo->GetRouteProfile(activeId);
        QHash<int, QString> names;
        for (const auto &[pid, pname] : Configs::dataManager->profilesRepo->GetAllProfileIDNameMapped()) names.insert(pid, pname);
        int shown = 0;
        if (active != nullptr) {
            for (qsizetype i = 0; i < active->Rules.size(); ++i) {
                const auto &rule = active->Rules[i];
                if (rule->outboundID < 0 || rule->disabled || rule->remote || rule->action != QLatin1String("route")) continue;
                QStringList what;
                for (const auto &list : {rule->domain, rule->domain_suffix, rule->domain_keyword, rule->ip_cidr, rule->rule_set, rule->process_name}) what << list;
                if (what.isEmpty()) continue;
                if (shown++ > 0) SettingsPage::addCardSeparator(vl, 50);
                const QString target = names.value(rule->outboundID, tr("(missing config)"));
                auto *row = new ListRow(Lucide::pixmap(QStringLiteral("route"), sc.accent, 20), what.join(QStringLiteral(", ")),
                                        tr("goes through %1").arg(target), 54, false, QString(), viaCard);
                auto *del = row->addButton(QStringLiteral("trash-2"), tr("Remove"));
                connect(del, &QToolButton::clicked, this, [this, i] {
                    if (const auto blocker = routeRuleAppendBlocker(); !blocker.isEmpty()) { MW_show_log(blocker); return; }
                    const auto stored = Configs::dataManager->routesRepo->GetRouteProfile(Configs::ActiveRouteId());
                    if (!stored || i >= stored->Rules.size()) return;
                    const auto copy = std::make_shared<Configs::RouteProfile>(*stored);
                    copy->Rules.removeAt(i);
                    if (Engine::RouteService::Save(copy)) MW_show_log(tr("Failed to save routing rule"));
                    rebuildRoutingPage();
                });
                vl->addWidget(row);
            }
        }
        if (shown > 0) SettingsPage::addCardSeparator(vl, 50);
        auto *addRow = new ListRow(Lucide::pixmap(QStringLiteral("plus"), sc.accent, 20), tr("Send traffic through another config"),
                                   tr("Pick a site, address or app and the config it should use; the rest keeps using the selected one"), 54, true, QString(), viaCard);
        addRow->onClick = [this] {
            if (const auto blocker = routeRuleAppendBlocker(); !blocker.isEmpty()) { QMessageBox::warning(this, tr("Routing"), blocker); return; }
            const auto profileNames = Configs::dataManager->profilesRepo->GetAllProfileIDNameMapped();
            const auto selectors = Configs::dataManager->profilesRepo->GetProfileIdsByType(QStringLiteral("autoselector"));
            QDialog dialog(this);
            dialog.setWindowTitle(tr("Send traffic through another config"));
            dialog.setMinimumWidth(440);
            auto *form = new QFormLayout(&dialog);
            auto *kind = new QComboBox(&dialog);
            kind->addItem(tr("Domain and its sub-domains"), QStringLiteral("suffix:"));
            kind->addItem(tr("Exact domain"), QStringLiteral("domain:"));
            kind->addItem(tr("Domain contains"), QStringLiteral("keyword:"));
            kind->addItem(tr("IP address or range"), QStringLiteral("ip:"));
            kind->addItem(tr("App name"), QStringLiteral("processName:"));
            auto *value = new QLineEdit(&dialog);
            value->setPlaceholderText(tr("example.com"));
            auto *config = new QComboBox(&dialog);
            for (const auto &[pid, pname] : profileNames) {
                if (selectors.contains(pid)) continue;
                config->addItem(pname, pid);
            }
            form->addRow(tr("Match"), kind);
            form->addRow(tr("Value"), value);
            form->addRow(tr("Config"), config);
            auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
            connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
            connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
            form->addRow(buttons);
            if (dialog.exec() != QDialog::Accepted || config->currentIndex() < 0) return;
            const QString raw = kind->currentData().toString() + value->text().trimmed();
            if (value->text().trimmed().isEmpty()) return;
            const auto stored = Configs::dataManager->routesRepo->GetRouteProfile(Configs::ActiveRouteId());
            if (!stored) return;
            const auto copy = std::make_shared<Configs::RouteProfile>(*stored);
            if (!copy->AppendSimpleRule(raw, Configs::SimpleTarget{Configs::proxy, config->currentData().toInt()})) {
                const QString why = Configs::RouteProfile::CheckSimpleRule(raw).message;
                QMessageBox::warning(this, tr("Routing"), why.isEmpty() ? tr("Failed to add routing rule: %1").arg(raw) : why);
                return;
            }
            if (Engine::RouteService::Save(copy)) QMessageBox::warning(this, tr("Routing"), tr("Failed to save routing rule: %1").arg(raw));
            rebuildRoutingPage();
        };
        vl->addWidget(addRow);
        routingBody->addWidget(viaCard);
    }

    // Options and the advanced window.
    auto *advanced = new QAction(tr("DNS, WARP and IP lists"), body);
    advanced->setObjectName(QStringLiteral("menu_routing_settings"));
    connect(advanced, &QAction::triggered, this, [this] { on_menu_routing_settings_triggered(); });
    routingBody->addSpacing(8);
    routingBody->addWidget(SettingsPage::heading(tr("Options"), body));
    routingBody->addWidget(SettingsPage::cardOf({ui->actionAdblock, ui->actionWarp, ui->actionRule_Tester, ui->actionUpdate_Rule_Sets, advanced}, body));

    // Where the traffic leaves: through the selected profile, or through Cloudflare WARP.
    routingBody->addSpacing(8);
    routingBody->addWidget(SettingsPage::heading(tr("Exit through"), body));
    routingBody->addWidget(SettingsPage::cardOf({ui->menu_exit_server, ui->menu_exit_warp}, body));
    for (QAction *action : {ui->menu_exit_server, ui->menu_exit_warp, ui->actionWarp, ui->actionAdblock})
        connect(action, &QAction::triggered, this, [this] { syncRoutingActionStates(); }, Qt::QueuedConnection);
    connect(ui->pages, &QStackedWidget::currentChanged, this, [this](int) { syncRoutingActionStates(); });
    syncRoutingActionStates();
    routingBody->addStretch(1);
}

QList<std::shared_ptr<Configs::RouteProfile>> MainWindow::presetProfiles(const QString &country) const {
    QList<std::shared_ptr<Configs::RouteProfile>> found;
    for (const auto &route : Configs::dataManager->routesRepo->GetAllRouteProfiles()) {
        const QString url = route->remoteURL.trimmed();
        // ".../routeprofiles/profile/Proxy_China_Blocked" belongs to China.
        if (route->isRemote && url.contains(QStringLiteral("/routeprofiles/")) && url.section('/', -1).split('_').contains(country)) found << route;
    }
    return found;
}

void MainWindow::checkPresetUpdates(const QString &country, const QString &label, const QByteArray &manifest) {
    const auto originals = presetProfiles(country);
    QList<std::shared_ptr<Configs::RouteProfile>> copies;
    for (const auto &route : originals) copies << std::make_shared<Configs::RouteProfile>(*route);

    // The source may have added a profile to this country since the download.
    bool isLink = false;
    bool hasNew = false;
    QString ignored;
    for (const auto &offered : Configs::RouteProfile::FromRemoteRoutesLink(QString::fromUtf8(manifest), &isLink, &ignored)) {
        bool known = false;
        for (const auto &route : Configs::dataManager->routesRepo->GetAllRouteProfiles()) {
            known = known || (route->isRemote && route->remoteURL.trimmed() == offered->remoteURL.trimmed());
        }
        hasNew = hasNew || !known;
    }

    QPointer<QAction> action;
    for (QAction *menuAction : ui->menuRouting_Menu->actions()) {
        if (menuAction->menu() == nullptr) continue;
        for (QAction *item : menuAction->menu()->actions()) {
            if (item->data().toString() == country) action = item;
        }
    }
    const QString title = tr("Routing profile: %1").arg(label);
    if (action) action->setEnabled(false);
    if (ui->pages->currentWidget() == pageRouting) rebuildRoutingPage();

    runOnNewThread([this, originals, copies, manifest, hasNew, action, title] {
        QStringList errors;
        QList<int> fetched;
        for (int i = 0; i < copies.size(); ++i) {
            if (const QString error = RouteUpdate::UpdateProfile(copies[i], nullptr); !error.isEmpty()) errors << copies[i]->name + ": " + error;
            else fetched << i;
        }
        runOnUiThread([this, originals, copies, manifest, hasNew, action, title, errors, fetched] {
            QStringList failures = errors;
            QStringList newer;
            const auto commit = [&](int i) {
                if (const QString error = RouteUpdate::CommitFetched(originals[i], copies[i]); !error.isEmpty()) failures << copies[i]->name + ": " + error;
            };
            for (const int i : fetched) {
                if (copies[i]->SameRouting(*originals[i])) commit(i);
                else newer << copies[i]->name;
            }
            const bool update = !newer.isEmpty()
                && QMessageBox::question(this, title, tr("A newer version is published:\n%1\n\nUpdate now?").arg(newer.join('\n'))) == QMessageBox::Yes;
            if (update) {
                for (const int i : fetched) {
                    if (newer.contains(copies[i]->name)) commit(i);
                }
            }
            Engine::EngineEvents::RoutesChanged();
            if (action) action->setEnabled(true);
            if (!failures.isEmpty()) MessageBoxWarning(title, failures.join('\n'));
            else if (newer.isEmpty() && !hasNew) MessageBoxInfo(title, tr("No update has been published; you already have the latest version."));
            if (hasNew) handle_add_remote_routes(QString::fromUtf8(manifest));
            if (ui->pages->currentWidget() == pageRouting) rebuildRoutingPage();
        });
    });
}
