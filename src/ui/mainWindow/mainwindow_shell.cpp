#include "include/ui/split/TrafficMapPage.h"
#include "include/ui/mainWindow/MainWindowInternal.h"
#include <QLibrary>
#include <QPointer>
#include <QWindow>
#include <QMouseEvent>
#include <algorithm>
#include <QGroupBox>
#include <QTimer>
#include "include/ui/widget/DataView.hpp"
#include "include/ui/widget/ElidingLabel.hpp"
#include "include/ui/mainwindow.h"

#include <QApplication>
#include <QClipboard>
#include <QDialog>
#include <QDialogButtonBox>
#include <QCoreApplication>
#include <QMenu>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QToolButton>
#include <QLineEdit>
#include <QShortcut>
#include "include/ui/mainWindow/MainWindowInternal.h"
#include "include/engine/EditLocks.h"
#include "include/engine/services/SettingsService.h"
#include "include/global/Utils.hpp"
#include <QTabWidget>
#include <QAction>
#include <QVBoxLayout>

#include "include/configs/common/Outbound.h"
#include "include/database/ProfilesRepo.h"
#include "include/database/RoutesRepo.h"
#include "include/engine/connection/ConnectionManager.h"
#include "include/global/RunningProfiles.hpp"
#include "include/global/Configs.hpp"
#include "include/ui/setting/ThemeManager.hpp"
#include "include/ui/utils/LucideIcon.h"
#include "include/ui/utils/ShellColors.h"
#include "include/ui/utils/ServerListView.h"
#include "include/ui/widget/ConnectCard.h"
#include "include/ui/widget/SettingsPage.h"


namespace {
    // Popup menus get rounded, shadow-less, translucent windows so the QSS radius shows; default theme only.
    class MenuStyler : public QObject {
    public:
        using QObject::QObject;

    protected:
        bool eventFilter(QObject *watched, QEvent *event) override {
            if (event->type() == QEvent::Polish && themeManager()->current_theme.compare(QStringLiteral("default"), Qt::CaseInsensitive) == 0) {
                if (auto *menu = qobject_cast<QMenu *>(watched); menu != nullptr && !menu->isVisible() && !menu->testAttribute(Qt::WA_TranslucentBackground)) {
                    menu->setWindowFlags(menu->windowFlags() | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);
                    menu->setAttribute(Qt::WA_TranslucentBackground);
                }
            }
            return false;
        }
    };
}

// The window's own chrome: the connect card on Home, the settings list, and the host page that shows
// former dialog windows inside the window.

namespace {
    // A thin strip on a window edge that hands the drag to the system's resize.
    class EdgeGrip : public QWidget {
    public:
        EdgeGrip(Qt::Edges edges, QWidget *window) : QWidget(window), m_edges(edges), m_window(window) {
            setAttribute(Qt::WA_TranslucentBackground);
            const bool horiz = edges & (Qt::LeftEdge | Qt::RightEdge);
            const bool vert = edges & (Qt::TopEdge | Qt::BottomEdge);
            if (horiz && vert) setCursor((edges == (Qt::LeftEdge | Qt::TopEdge) || edges == (Qt::RightEdge | Qt::BottomEdge)) ? Qt::SizeFDiagCursor : Qt::SizeBDiagCursor);
            else setCursor(horiz ? Qt::SizeHorCursor : Qt::SizeVerCursor);
        }

    protected:
        void mousePressEvent(QMouseEvent *e) override {
            if (e->button() == Qt::LeftButton && m_window->windowHandle()) m_window->windowHandle()->startSystemResize(m_edges);
        }

    private:
        Qt::Edges m_edges;
        QWidget *m_window;
    };

    // The title area drags the window and toggles maximize on double click.
    class DragFilter : public QObject {
    public:
        explicit DragFilter(QWidget *window) : QObject(window), m_window(window) {}

    protected:
        bool eventFilter(QObject *, QEvent *e) override {
            if (e->type() == QEvent::MouseButtonPress && static_cast<QMouseEvent *>(e)->button() == Qt::LeftButton) {
                if (m_window->windowHandle()) m_window->windowHandle()->startSystemMove();
                return true;
            }
            if (e->type() == QEvent::MouseButtonDblClick && static_cast<QMouseEvent *>(e)->button() == Qt::LeftButton) {
                if (m_window->isMaximized()) m_window->showNormal();
                else m_window->showMaximized();
                return true;
            }
            return false;
        }

    private:
        QWidget *m_window;
    };
}

// Windows only: our own title bar (the header strip) with minimise/maximise/close, so the sidebar can start at the very top.
void MainWindow::setupFramelessChrome(QHBoxLayout *bar) {
#ifdef Q_OS_WIN
    m_frameless = true;
    setWindowFlag(Qt::FramelessWindowHint, true);
    const auto sc = ShellColors::from(qApp->palette());
    const auto makeButton = [&](const QString &icon, const QString &tip) {
        auto *b = new QToolButton(this);
        b->setObjectName(QStringLiteral("plusButton"));
        b->setIcon(Lucide::icon(icon, sc.muted, sc.text, 16));
        b->setIconSize(QSize(16, 16));
        b->setFixedSize(32, 28);
        b->setToolTip(tip);
        b->setCursor(Qt::ArrowCursor);
        bar->addWidget(b);
        return b;
    };
    auto *minimize = makeButton(QStringLiteral("minus"), tr("Minimize"));
    connect(minimize, &QToolButton::clicked, this, &QWidget::showMinimized);
    m_maxButton = makeButton(QStringLiteral("square"), tr("Maximize"));
    connect(m_maxButton, &QAbstractButton::clicked, this, [this] {
        if (isMaximized()) showNormal();
        else showMaximized();
    });
    auto *close = makeButton(QStringLiteral("x"), tr("Close"));
    connect(close, &QToolButton::clicked, this, &QWidget::close);
    // Windows 11 rounds the corners of a window that asks for it; a frameless one is square otherwise. Older Windows ignores this.
    QTimer::singleShot(0, this, [this] {
        QLibrary dwm(QStringLiteral("dwmapi"));
        using SetAttribute = long(__stdcall *)(void *, unsigned long, const void *, unsigned long);
        if (auto set = reinterpret_cast<SetAttribute>(dwm.resolve("DwmSetWindowAttribute"))) {
            const unsigned long roundCorners = 2;  // DWMWCP_ROUND
            set(reinterpret_cast<void *>(winId()), 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &roundCorners, sizeof(roundCorners));
        }
    });
    for (const Qt::Edges edges : {Qt::Edges(Qt::LeftEdge), Qt::Edges(Qt::RightEdge), Qt::Edges(Qt::TopEdge), Qt::Edges(Qt::BottomEdge), Qt::Edges(Qt::LeftEdge | Qt::TopEdge),
                             Qt::Edges(Qt::RightEdge | Qt::TopEdge), Qt::Edges(Qt::LeftEdge | Qt::BottomEdge), Qt::Edges(Qt::RightEdge | Qt::BottomEdge)}) {
        m_grips << new EdgeGrip(edges, this);
    }
#else
    Q_UNUSED(bar)
#endif
}

void MainWindow::setupShell() {
    qApp->installEventFilter(new MenuStyler(qApp));
    // The old toolbar: everything on it now lives in the settings page, except the three switches below.
    for (QWidget *w : std::initializer_list<QWidget *>{
             ui->toolButton_program, ui->toolButton_preferences, ui->toolButton_testing, ui->toolButton_routing, ui->toolButton_tools,
             ui->toolButton_startstop, ui->checkBox_VPN, ui->checkBox_SystemProxy, ui->data_view}) {
        w->hide();
    }

    // The card belongs to Home only; the other pages use the full height.
    connectCard = new ConnectCard(ui->pageHome);
    {
        // The card and the list share one scroll area, so scrolling the list carries the card away too.
        auto *scroll = new QScrollArea(ui->pageHome);
        scroll->setObjectName(QStringLiteral("homeScroll"));
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        auto *body = new QWidget;
        body->setObjectName(QStringLiteral("homeBody"));
        auto *bl = new QVBoxLayout(body);
        bl->setContentsMargins(0, 4, 6, 10);
        bl->setSpacing(14);
        bl->addWidget(connectCard);
        bl->addWidget(serverList);
        bl->addStretch(1);
        scroll->setWidget(body);
        ui->pageHomeLayout->addWidget(scroll, 1);
    }
    ui->pageHomeLayout->setSpacing(0);

    // Top bar: title and the "+" menu for adding configs and subscriptions.
    {
        auto *bar = new QHBoxLayout;
        bar->setContentsMargins(0, 0, 0, 0);
        auto *scan = new QToolButton(ui->pageHome);
        scan->setObjectName(QStringLiteral("plusButton"));
        scan->setCursor(Qt::PointingHandCursor);
        scan->setToolTip(tr("Scan QR code"));
        scan->setFixedSize(30, 30);
        const auto paintScan = [scan] {
            const auto c = ShellColors::from(qApp->palette());
            scan->setIcon(Lucide::icon(QStringLiteral("scan-line"), c.text, c.accent, 18));
            scan->setIconSize(QSize(18, 18));
        };
        paintScan();
        connect(themeManager(), &ThemeManager::themeChanged, scan, paintScan);
        connect(scan, &QToolButton::clicked, ui->menu_scan_qr, &QAction::trigger);
        bar->addWidget(scan);
        bar->addStretch(1);
        auto *title = new QLabel(software_name, ui->pageHome);
        homeTitle = title;
        title->setObjectName(QStringLiteral("appTitle"));
        title->setAlignment(Qt::AlignCenter);
        bar->addWidget(title);
        bar->addStretch(1);
        auto *plus = new QToolButton(ui->pageHome);
        plus->setObjectName(QStringLiteral("plusButton"));
        plus->setCursor(Qt::PointingHandCursor);
        plus->setToolTip(tr("Add"));
        plus->setFixedSize(30, 30);
        const auto paintPlus = [plus] {
            const auto c = ShellColors::from(qApp->palette());
            plus->setIcon(Lucide::icon(QStringLiteral("plus"), c.text, c.accent, 18));
            plus->setIconSize(QSize(18, 18));
        };
        paintPlus();
        connect(themeManager(), &ThemeManager::themeChanged, plus, paintPlus);
        connect(plus, &QToolButton::clicked, this, [this, plus] {
            QMenu menu(this);
            const QColor fg = palette().color(QPalette::WindowText);
            const auto add = [&](const QString &icon, const QString &text, QAction *action) {
                auto *entry = menu.addAction(Lucide::icon(icon, fg, fg, 16), text);
                entry->setEnabled(action->isEnabled());
                connect(entry, &QAction::triggered, action, &QAction::trigger);
            };
            add(QStringLiteral("clipboard-paste"), tr("Paste from clipboard"), ui->menu_add_from_clipboard);
            add(QStringLiteral("keyboard"), tr("Enter manually"), ui->menu_add_from_input);
            add(QStringLiteral("file-up"), tr("Import from file"), ui->actionAdd_profile_from_File);
            add(QStringLiteral("scan-line"), tr("Scan QR code"), ui->menu_scan_qr);
            menu.addSeparator();
            add(QStringLiteral("rss"), tr("Add subscription"), ui->menu_add_subscription);
            add(QStringLiteral("folders"), tr("New group"), ui->actionAdd_New_Group);
            menu.exec(plus->mapToGlobal(QPoint(plus->width() - menu.sizeHint().width(), plus->height() + 4)));
        });
        // Search: a button beside "+" that turns the title into a search field; the list below is filtered as you type.
        homeSearch = new QLineEdit(ui->pageHome);
        homeSearch->setObjectName(QStringLiteral("homeSearch"));
        homeSearch->setPlaceholderText(tr("Search configs"));
        homeSearch->setToolTip(tr("Find configs by name, address or type"));
        homeSearch->setMaximumWidth(420);
        homeSearch->hide();
        bar->insertWidget(bar->indexOf(title), homeSearch, 3);
        const auto closeSearch = [this, title] {
            homeSearch->clear();
            homeSearch->hide();
            title->show();
        };
        connect(homeSearch, &QLineEdit::textChanged, this, [this](const QString &text) {
            // Take the pending reload before reset signals can queue more work.
            // Keep the timer running to handle current-group changes and expansion.
            const bool pendingReload = m_serverSync == ServerSync::Groups;
            if (pendingReload) m_serverSync = ServerSync::None;
            const bool reloaded = serverModel->setFilter(text);
            if (pendingReload && !reloaded) m_serverSync = ServerSync::Groups;
            for (const int gid : std::as_const(m_serverExpanded)) serverList->expandGroup(gid);
        });
        {
            auto *esc = new QShortcut(QKeySequence(Qt::Key_Escape), homeSearch);
            esc->setContext(Qt::WidgetShortcut);
            connect(esc, &QShortcut::activated, this, closeSearch);
            auto *icon = new QAction(homeSearch);
            const auto paintIcon = [icon] {
                const auto c = ShellColors::from(qApp->palette());
                icon->setIcon(Lucide::icon(QStringLiteral("search"), c.muted, c.muted, 16));
            };
            paintIcon();
            connect(themeManager(), &ThemeManager::themeChanged, homeSearch, paintIcon);
            homeSearch->addAction(icon, QLineEdit::LeadingPosition);
            auto *close = new QAction(homeSearch);
            const auto paintClose = [close] {
                const auto c = ShellColors::from(qApp->palette());
                close->setIcon(Lucide::icon(QStringLiteral("x"), c.muted, c.muted, 16));
            };
            paintClose();
            connect(themeManager(), &ThemeManager::themeChanged, homeSearch, paintClose);
            connect(close, &QAction::triggered, this, closeSearch);
            homeSearch->addAction(close, QLineEdit::TrailingPosition);
        }
        homeSearchButton = new QToolButton(ui->pageHome);
        homeSearchButton->setObjectName(QStringLiteral("plusButton"));
        homeSearchButton->setCursor(Qt::PointingHandCursor);
        homeSearchButton->setToolTip(tr("Search"));
        homeSearchButton->setFixedSize(30, 30);
        const auto paintSearchButton = [this] {
            const auto c = ShellColors::from(qApp->palette());
            homeSearchButton->setIcon(Lucide::icon(QStringLiteral("search"), c.text, c.accent, 18));
            homeSearchButton->setIconSize(QSize(18, 18));
        };
        paintSearchButton();
        connect(themeManager(), &ThemeManager::themeChanged, homeSearchButton, paintSearchButton);
        connect(homeSearchButton, &QToolButton::clicked, this, [this, title] {
            title->hide();
            homeSearch->show();
            homeSearch->setFocus();
        });
        bar->addWidget(homeSearchButton);
        bar->addWidget(plus);
        auto *header = new QWidget(ui->contentPane);
        header->setObjectName(QStringLiteral("headerBar"));
        auto *row = new QHBoxLayout(header);
        row->setContentsMargins(10, 6, 6, 6);
        auto *homeTools = new QWidget(header);
        homeTools->setLayout(bar);
        row->addWidget(homeTools, 1);
        // Keep the Windows title buttons and draggable area on every page.
        row->addStretch(0);
        setupFramelessChrome(row);
        if (m_frameless) header->installEventFilter(new DragFilter(this));
        ui->verticalLayout_3->insertWidget(1, header);
        const auto syncHeader = [this, header, homeTools] {
            const bool home = ui->pages->currentWidget() == ui->pageHome;
            homeTools->setVisible(home);
            header->setVisible(home || m_frameless);
        };
        connect(ui->pages, &QStackedWidget::currentChanged, this, syncHeader);
        syncHeader();
        applyHomeView();
        ui->verticalLayout_3->setContentsMargins(0, 0, 0, 0);
        ui->verticalLayout_3->setSpacing(0);
    }

    connect(connectCard, &ConnectCard::routingClicked, this, [this] {
        QMenu menu(this);
        const QColor fg = palette().color(QPalette::WindowText);
        const int current = Configs::ActiveRouteId();
        for (const auto &route : Configs::dataManager->routesRepo->GetAllRouteProfiles()) {
            auto *entry = menu.addAction(route->id == current ? Lucide::icon(QStringLiteral("check"), fg, fg, 16) : QIcon(), route->name);
            connect(entry, &QAction::triggered, this, [this, id = route->id] {
                connection()->chooseRoute(id);
                updateConnectCard();
            });
        }
        if (menu.isEmpty()) menu.addAction(tr("No routing profiles"))->setEnabled(false);
        auto *row = connectCard->routingRow();
        menu.exec(row->mapToGlobal(QPoint(row->width() - menu.sizeHint().width() - 8, row->height())));
    });

    // Retain the running profile and exit address when the sidebar folds to icons.
    m_compactStatus = new ElidingLabel(ui->contentPane);
    m_compactExitIp = new QLabel(ui->contentPane);
    m_compactExitIp->setWordWrap(true);
    for (auto *label : {m_compactStatus, m_compactExitIp}) {
        label->setTextFormat(Qt::PlainText);
        label->setObjectName(QStringLiteral("cardSubtitle"));
        label->setMargin(3);
        label->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Minimum);
        label->hide();
        ui->verticalLayout_3->addWidget(label);
    }

    // Running state, inbound address and traffic live in the sidebar now.
    {
        // A short window can run out of space during tests. Scroll the status
        // area instead of squeezing the labels below their line heights.
        auto *status = new QScrollArea(ui->sidebar);
        m_sidebarStatus = status;
        status->setFrameShape(QFrame::NoFrame);
        status->setWidgetResizable(true);
        status->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        status->setStyleSheet(QStringLiteral("QScrollArea { background: transparent; }"));
        auto *body = new QWidget;
        status->setWidget(body);
        body->setAutoFillBackground(false);
        auto *stack = new QVBoxLayout(body);
        stack->setContentsMargins(0, 0, 0, 0);
        stack->setSpacing(0);
        stack->addStretch();
        auto *box = new QFrame(body);
        box->setObjectName(QStringLiteral("sidebarStatus"));
        stack->addWidget(box);
        auto *sl = new QVBoxLayout(box);
        sl->setContentsMargins(7, 6, 7, 6);
        sl->setSpacing(3);
        for (QLabel *l : {static_cast<QLabel *>(ui->label_running), ui->label_inbound, ui->label_speed}) {
            l->setParent(box);
            l->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Minimum);
            l->setWordWrap(l != static_cast<QLabel *>(ui->label_running));
            sl->addWidget(l);
        }
        m_runningExitIp = new QLabel(box);
        m_runningExitIp->setTextFormat(Qt::PlainText);
        m_runningExitIp->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Minimum);
        m_runningExitIp->setWordWrap(true);
        m_runningExitIp->setContextMenuPolicy(Qt::ActionsContextMenu);
        auto *copyExit = new QAction(tr("Copy"), m_runningExitIp);
        m_runningExitIp->addAction(copyExit);
        connect(copyExit, &QAction::triggered, this, [this] {
            if (const auto running = runningSnapshot(); running && !running->runningExitIp.isEmpty())
                QApplication::clipboard()->setText(running->runningExitIp);
        });
        m_runningExitIp->hide();
        sl->insertWidget(1, m_runningExitIp);
        auto *divider = new QFrame(box);
        divider->setObjectName(QStringLiteral("cardSeparator"));
        divider->setFixedHeight(1);
        sl->insertWidget(sl->indexOf(ui->label_speed), divider);
        // What the app is busy with (tests, downloads, scans) with its progress; hidden while idle.
        auto *activity = new DataView(box);
        m_sidebarActivity = activity;
        activity->setObjectName(QStringLiteral("sidebarActivity"));
        activity->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Minimum);
        activity->hide();
        // Its links (stop tests, restart…) go through the same handler as the top bar's view.
        connect(activity, &DataView::actionTriggered, ui->data_view, &DataView::actionTriggered);
        sl->addWidget(activity);
        // The latest test failure (e.g. a timeout); clears itself.
        auto *testError = new QLabel(box);
        m_sidebarTestError = testError;
        testError->setObjectName(QStringLiteral("sidebarTestError"));
        testError->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Minimum);
        testError->setWordWrap(true);
        testError->setTextFormat(Qt::RichText);
        testError->hide();
        sl->addWidget(testError);
        // Where the last tested config really exits: IP and country.
        auto *exitInfo = new QLabel(box);
        m_sidebarExitInfo = exitInfo;
        exitInfo->setObjectName(QStringLiteral("sidebarExitInfo"));
        exitInfo->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Minimum);
        exitInfo->setWordWrap(true);
        exitInfo->setTextFormat(Qt::PlainText);
        exitInfo->hide();
        sl->addWidget(exitInfo);
        ui->label_running->setProperty("statusRole", "title");
        ui->sidebarLayout->setContentsMargins(7, 8, 7, 8);
        ui->sidebarLayout->setSpacing(4);
        ui->sidebarLayout->removeWidget(ui->sideBtn_settings);
        ui->sidebarSpacer->changeSize(0, 0, QSizePolicy::Minimum, QSizePolicy::Fixed);
        ui->sidebarLayout->addWidget(status, 1);
        ui->sidebarLayout->addWidget(ui->sideBtn_settings);
        ui->horizontalLayout->setContentsMargins(0, 0, 0, 0);
    }
    // Settings pages need room: the old 800x600 floor clips the wider dialogs.
    // Small floor so the window fits phones-sized and landscape screens; below ~720px the sidebar folds to icons.
    setMinimumSize(360, 480);
    resize(qMax(width(), 1040), qMax(height(), 720));
    ui->sidebar->setFixedWidth(200);
    connect(connectCard->startSwitch(), &QAbstractButton::clicked, ui->toolButton_startstop, &QAbstractButton::click);
    connect(connectCard->proxySwitch(), &QAbstractButton::clicked, ui->checkBox_SystemProxy, &QAbstractButton::click);
    connect(connectCard->tunSwitch(), &QAbstractButton::clicked, ui->checkBox_VPN, &QAbstractButton::click);
    connect(ui->checkBox_SystemProxy, &QCheckBox::toggled, connectCard->proxySwitch(), [this](bool on) { connectCard->proxySwitch()->setOn(on); });
    connect(ui->checkBox_VPN, &QCheckBox::toggled, connectCard->tunSwitch(), [this](bool on) { connectCard->tunSwitch()->setOn(on); });
    connectCard->proxySwitch()->setOn(ui->checkBox_SystemProxy->isChecked(), false);
    connectCard->tunSwitch()->setOn(ui->checkBox_VPN->isChecked(), false);

    // Same dialog as Integration settings, opened on its Shortcuts tab.
    auto *shortcutsAction = new QAction(tr("Keyboard shortcuts"), this);
    shortcutsAction->setObjectName(QStringLiteral("menu_keyboard_shortcuts"));
    connect(shortcutsAction, &QAction::triggered, this, [this] {
        on_menu_integration_settings_triggered();
        if (auto *d = qobject_cast<QDialog *>(dialogScroll->widget())) {
            if (auto *tabs = d->findChild<QTabWidget *>(QStringLiteral("tabWidget"))) {
                for (int i = 0; i < tabs->count(); i++)
                    if (tabs->tabText(i) == tr("Shortcuts") || tabs->tabText(i) == QStringLiteral("Shortcuts")) tabs->setCurrentIndex(i);
            }
        }
    });

    // Kill switch: the same setting as Basic settings > Protection, one tap away.
    m_killSwitchAction = new QAction(tr("Kill switch"), this);
    m_killSwitchAction->setObjectName(QStringLiteral("actionKill_switch"));
    m_killSwitchAction->setCheckable(true);
    m_killSwitchAction->setChecked(Configs::dataManager->settingsRepo->kill_switch);
    m_killSwitchAction->setToolTip(tr("Block all traffic outside RebConnect while it runs, even with no profile on."));
    auto *killSwitchAction = m_killSwitchAction;
    connect(killSwitchAction, &QAction::triggered, this, [this, killSwitchAction](bool checked) {
        if (Engine::IsBeingEdited(Engine::EditTarget::Settings)) {
            killSwitchAction->setChecked(!checked);
            MessageBoxWarning(killSwitchAction->text(), tr("A settings window is open; close it and try again."));
            return;
        }
        Engine::SettingsService::Update([checked](Configs::SettingsValues &values) { values.kill_switch = checked; }, {.interactive = true});
    });

    QList<QAction *> categories;
    const auto addCategory = [this, &categories](const QString &page, const QString &title, const QString &icon, const QString &detail) {
        auto *action = new QAction(title, this);
        action->setObjectName(page);
        action->setProperty("settingsIcon", icon);
        action->setProperty("settingsDetail", detail);
        connect(action, &QAction::triggered, this, [this, page] { openBasicSettings(page); });
        categories.append(action);
    };
    addCategory(QStringLiteral("tab_general"), QCoreApplication::translate("DialogBasicSettings", "General"), QStringLiteral("settings"), tr("Language and startup"));
    addCategory(QStringLiteral("tab_appearance"), QCoreApplication::translate("DialogBasicSettings", "Appearance"), QStringLiteral("palette"), tr("Theme, fonts and icons"));
    addCategory(QStringLiteral("tab_connection"), QCoreApplication::translate("DialogBasicSettings", "Connection"), QStringLiteral("network"), tr("Local proxy and ports"));
    addCategory(QStringLiteral("tab_testing"), QCoreApplication::translate("DialogBasicSettings", "Testing"), QStringLiteral("gauge"), tr("Latency and speed tests"));
    addCategory(QStringLiteral("tab_subscriptions"), QCoreApplication::translate("DialogBasicSettings", "Subscriptions"), QStringLiteral("rss"), tr("Automatic updates and filters"));
    addCategory(QStringLiteral("tab_core"), QCoreApplication::translate("DialogBasicSettings", "Core"), QStringLiteral("wrench"), tr("Traffic statistics and time sync"));
    addCategory(QStringLiteral("tab_logs"), QCoreApplication::translate("DialogBasicSettings", "Logs"), QStringLiteral("scroll-text"), tr("Log levels, fonts and history"));
    addCategory(QStringLiteral("tab_security"), QCoreApplication::translate("DialogBasicSettings", "Security"), QStringLiteral("shield-check"), tr("Kill switch and certificates"));
    addCategory(QStringLiteral("tab_backup"), QCoreApplication::translate("DialogBasicSettings", "Backup"), QStringLiteral("folders"), tr("Create or restore a backup"));
    addCategory(QStringLiteral("tab_diagnostics"), QCoreApplication::translate("DialogBasicSettings", "Diagnostics"), QStringLiteral("activity"), tr("Troubleshoot the connection"));

    commandPaletteAction->setProperty("settingsDetail", tr("Find a setting or command with Ctrl+K"));
    ui->menu_vpn_settings->setProperty("settingsDetail", tr("IPv6, routing and TUN addresses"));
    ui->menu_preset_settings->setProperty("settingsDetail", tr("Defaults for multiplexing and TLS fragmentation"));
    ui->menu_integration_settings->setProperty("settingsDetail", tr("Global hotkeys and the RebConnect API"));
    shortcutsAction->setProperty("settingsDetail", tr("Customize keys for in-app commands"));
    ui->menu_otp_manager->setProperty("settingsDetail", tr("Import accounts and generate one-time codes"));
    ui->actionAllow_LAN->setProperty("settingsDetail", tr("Share the local proxy on your network"));
    killSwitchAction->setProperty("settingsDetail", tr("Block traffic outside RebConnect while it runs"));
    ui->actionRemember_last_proxy->setProperty("settingsDetail", tr("Reconnect on launch if connected at exit"));
    ui->actionStart_with_system->setProperty("settingsDetail", tr("Launch RebConnect when you sign in"));
    ui->actionRestart_Proxy->setProperty("settingsDetail", tr("Reload the core without closing the app"));
    ui->actionAuto_Selector->setProperty("settingsDetail", tr("Compare profiles in automatic selection groups"));
    ui->menu_open_dashboard->setProperty("settingsDetail", tr("Monitor connections in your browser"));
    ui->actionTraffic_Stats->setProperty("settingsDetail", tr("Usage history by profile and app"));
    ui->actionRule_Tester->setProperty("settingsDetail", tr("See which rule matches a destination"));
    ui->actionUpdate_Rule_Sets->setProperty("settingsDetail", tr("Download the latest routing rules"));
    ui->actionHide_window->setProperty("settingsDetail", tr("Keep RebConnect running in the background"));

    auto *cardDetails = new QAction(tr("Show config details on cards"), this);
    cardDetails->setProperty("settingsDetail", tr("Server address, port and exit IP"));
    cardDetails->setProperty("settingsIcon", QStringLiteral("info"));
    cardDetails->setCheckable(true);
    cardDetails->setChecked(Configs::dataManager->settingsRepo->home_card_details);
    connect(cardDetails, &QAction::toggled, this, [this](bool show) {
        auto &settings = *Configs::dataManager->settingsRepo;
        settings.home_card_details = show;
        settings.Save();
        serverList->setShowDetails(show);
    });

    auto *settingsPage = new SettingsPage(
        {
            {tr("Quick settings"), {cardDetails, commandPaletteAction}, true},
            {tr("Preferences"), categories},
            {tr("More settings"), {ui->menu_vpn_settings, ui->menu_preset_settings, ui->menu_integration_settings, shortcutsAction, ui->menu_otp_manager}},
            {tr("Network"), {ui->actionAllow_LAN, killSwitchAction, ui->actionRemember_last_proxy, ui->actionStart_with_system, ui->actionRestart_Proxy}},
            {tr("Tools"), {ui->actionAuto_Selector, ui->menu_open_dashboard, ui->actionTraffic_Stats, ui->actionRule_Tester, ui->actionUpdate_Rule_Sets, ui->menu_open_config_folder}},
            {tr("About"), {ui->actionCheck_For_Update, ui->actionAbout, ui->actionHide_window, ui->actionRestart_Program, ui->menu_exit}},
        },
        ui->pages);
    pageSettings = settingsPage;
    settingsPage->setCurrentTheme(themeManager()->current_theme);
    connect(ui->pages, &QStackedWidget::currentChanged, settingsPage, [this, settingsPage] {
        if (ui->pages->currentWidget() == settingsPage) settingsPage->setCurrentTheme(themeManager()->current_theme);
    });
    connect(themeManager(), &ThemeManager::themeChanged, settingsPage, [settingsPage](const QString &theme) {
        settingsPage->setCurrentTheme(theme);
    });
    connect(settingsPage, &SettingsPage::themePicked, this, [](const QString &theme) {
        themeManager()->ApplyTheme(theme);
        Configs::dataManager->settingsRepo->theme = theme;
        Configs::dataManager->settingsRepo->Save();
    });
    settingsPage->setHomeLayoutTable(Configs::dataManager->settingsRepo->home_table_view);
    connect(settingsPage, &SettingsPage::homeLayoutPicked, this, [this](bool table) {
        auto &settings = *Configs::dataManager->settingsRepo;
        settings.home_table_view = table;
        settings.Save();
        applyHomeView();
    });
    ui->pages->addWidget(pageSettings);
    setupRoutingPage();
    setupSubscriptionsPage();
    auto *traffic = new TrafficMapPage(
        [this] {
            TrafficMapPage::VpnInfo info;
            auto profile = runningSnapshot();
            info.running = profile != nullptr;
            if (!profile) profile = Configs::dataManager->profilesRepo->GetProfile(Configs::dataManager->settingsRepo->remember_id);
            if (!profile || !profile->outbound) return info;
            info.name = profile->outbound->DisplayName();
            info.pinnable = profile->type != "autoselector" && profile->type != "custom" && !profile->outbound->IsEndpoint() &&
                            !profile->outbound->IsXray() && !profile->outbound->IsExtraCore();
            return info;
        },
        ui->pages);
    connect(traffic, &TrafficMapPage::applyRequested, this, [this] {
        if (const auto running = runningSnapshot()) profile_start(running->id);
    });
    // A location that stopped answering is said above the status card, where it is seen from any page.
    connect(traffic, &TrafficMapPage::brokenChanged, this, [this](const QStringList &names) {
        if (m_brokenRoutes == nullptr) {
            m_brokenRoutes = new QLabel(ui->sidebar);
            m_brokenRoutes->setObjectName(QStringLiteral("sidebarBrokenRoutes"));
            m_brokenRoutes->setWordWrap(true);
            m_brokenRoutes->setContentsMargins(10, 6, 10, 6);
            m_brokenRoutes->setStyleSheet(QStringLiteral("font-size:11px;"));
            connect(m_brokenRoutes, &QLabel::linkActivated, this, [this] { sideBtnTraffic->click(); });
            ui->sidebarLayout->insertWidget(ui->sidebarLayout->indexOf(m_sidebarStatus), m_brokenRoutes);
        }
        const auto text = tr("A route is broken and needs repair: %1").arg(names.join(QStringLiteral(", ")));
        m_brokenRoutes->setText(QStringLiteral("<a href=\"map\" style=\"color:#FF453A;\">%1</a>").arg(text.toHtmlEscaped()));
        m_brokenRoutes->setProperty("broken", !names.isEmpty());
        m_brokenRoutes->setVisible(!names.isEmpty() && m_sidebarStatus->isVisibleTo(ui->sidebar));
        if (!names.isEmpty()) MW_show_log(text);
    });
    pageTraffic = traffic;
    ui->pages->addWidget(pageTraffic);
    ui->rootLayout->setContentsMargins(0, 0, 0, 0);
    ui->rootLayout->setSpacing(0);

    // Host page for dialogs.
    pageDialog = new QWidget(ui->pages);
    auto *v = new QVBoxLayout(pageDialog);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(6);
    auto *bar = new QHBoxLayout;
    auto *back = new QPushButton(tr("Back"), pageDialog);
    back->setObjectName(QStringLiteral("backButton"));
    back->setCursor(Qt::PointingHandCursor);
    back->setIcon(Lucide::icon(QStringLiteral("arrow-left"), palette().color(QPalette::Link), palette().color(QPalette::Link), 16));
    dialogTitle = new QLabel(pageDialog);
    dialogTitle->setObjectName(QStringLiteral("pageTitle"));
    dialogTitle->setAlignment(Qt::AlignCenter);
    dialogApply = new QPushButton(tr("Apply"), pageDialog);
    dialogApply->setObjectName(QStringLiteral("dialogApply"));
    dialogApply->setCursor(Qt::PointingHandCursor);
    dialogApply->setDefault(false);
    dialogApply->setAutoDefault(false);
    back->setMinimumWidth(84);
    dialogApply->setMinimumWidth(84);
    {
        auto sp = dialogApply->sizePolicy();
        sp.setRetainSizeWhenHidden(true);
        dialogApply->setSizePolicy(sp);
    }
    dialogApply->hide();
    bar->addWidget(back);
    bar->addWidget(dialogTitle, 1);
    bar->addWidget(dialogApply);
    v->addLayout(bar);
    dialogScroll = new QScrollArea(pageDialog);
    dialogScroll->setObjectName(QStringLiteral("dialogScroll"));
    dialogScroll->setWidgetResizable(true);
    dialogScroll->setFrameShape(QFrame::NoFrame);
    v->addWidget(dialogScroll, 1);
    ui->pages->addWidget(pageDialog);
    connect(back, &QPushButton::clicked, this, [this] {
        if (auto *d = qobject_cast<QDialog *>(dialogScroll->widget())) d->reject();
        else syncSidebar();
    });

    // Leaving the dialog page any other way than Back (a sidebar click) closes the dialog, or it would keep the
    // one-settings-dialog slot taken and every Settings entry would stop opening.
    {
        auto last = std::make_shared<QPointer<QWidget>>(ui->pages->currentWidget());
        connect(ui->pages, &QStackedWidget::currentChanged, this, [this, last] {
            const bool leaving = last->data() == pageDialog && ui->pages->currentWidget() != pageDialog;
            *last = ui->pages->currentWidget();
            if (!leaving) return;
            QPointer<QDialog> editor = qobject_cast<QDialog *>(dialogScroll->widget());
            if (!editor || editor->isHidden()) return;
            editor->reject();
            // The page is hidden already, but Keep editing leaves the editor itself open.
            if (editor && !editor->isHidden() && dialogScroll->widget() == editor) {
                ui->pages->setCurrentWidget(pageDialog);
                syncSidebar();
            }
        });
    }

    // Sidebar: Lucide line icons, muted until the page is active; recoloured when the theme changes.
    struct Entry { QPushButton *button; const char *icon; QString text; };
    const QList<Entry> entries = {
        {ui->sideBtn_home, "house", tr("Home")},
        {ui->sideBtn_config, "route", tr("Routing")},
        {sideBtnTraffic, "network", tr("Traffic Map")},
        {ui->sideBtn_data, "rss", tr("Subscriptions")},
        {ui->sideBtn_logs, "scroll-text", tr("Logs")},
        {sideBtnConnections, "activity", tr("Connections")},
        {ui->sideBtn_settings, "settings", tr("Settings")},
    };
    const auto paintIcons = [entries] {
        const auto sc = ShellColors::from(qApp->palette());
        for (const auto &e : entries) {
            e.button->setIcon(Lucide::icon(QString::fromLatin1(e.icon), sc.muted, sc.accent, 18));
            e.button->setIconSize(QSize(18, 18));
        }
    };
    QPushButton *previous = nullptr;
    for (const auto &e : entries) {
        // Qt treats auto-exclusive siblings as a single Tab stop.
        e.button->setAutoExclusive(false);
        if (previous) QWidget::setTabOrder(previous, e.button);
        previous = e.button;
        connect(e.button, &QPushButton::clicked, this, &MainWindow::syncSidebar);
        e.button->setText(e.text);
        e.button->setAccessibleName(e.text);
        e.button->setFocusPolicy(Qt::StrongFocus);
        e.button->installEventFilter(this);
        e.button->setCursor(Qt::PointingHandCursor);
    }
    paintIcons();
    connect(themeManager(), &ThemeManager::themeChanged, this, paintIcons);
    // A little air between the sidebar and every page, as in the rest of the app.
    for (int i = 0; i < ui->pages->count(); ++i) {
        if (auto *l = ui->pages->widget(i)->layout()) {
            const auto m = l->contentsMargins();
            l->setContentsMargins(m.left() + 10, m.top() + 10, m.right() + 8, m.bottom() + 6);
        }
    }
    updateConnectCard();
}

void MainWindow::resizeEvent(QResizeEvent *event) {
    QMainWindow::resizeEvent(event);
    applyCompactSidebar();
}

// Narrow window: the sidebar keeps only its icons, like a phone's tab bar.
void MainWindow::applyCompactSidebar() {
    if (!m_grips.isEmpty()) {
        const int t = 6, w = width(), h = height();
        const bool max = isMaximized();
        const QList<QRect> rects = {{0, t, t, h - 2 * t}, {w - t, t, t, h - 2 * t}, {t, 0, w - 2 * t, t}, {t, h - t, w - 2 * t, t},
                                    {0, 0, t, t}, {w - t, 0, t, t}, {0, h - t, t, t}, {w - t, h - t, t, t}};
        for (int i = 0; i < m_grips.size(); ++i) {
            m_grips[i]->setGeometry(rects[i]);
            m_grips[i]->setVisible(!max);
            m_grips[i]->raise();
        }
    }
    const bool compact = width() < 720;
    if (compact == m_compactSidebar && ui->sidebar->width() != 0) return;
    m_compactSidebar = compact;
    for (auto *b : {ui->sideBtn_home, ui->sideBtn_config, sideBtnTraffic, ui->sideBtn_data, ui->sideBtn_logs, sideBtnConnections, ui->sideBtn_settings}) {
        if (b->property("fullText").isNull()) b->setProperty("fullText", b->text());
        b->setToolTip(b->property("fullText").toString());
        b->setText(compact ? QString() : b->property("fullText").toString());
        b->setStyleSheet(compact ? QStringLiteral("padding:8px 0px;text-align:center;") : QString());
    }
    ui->sidebar->setFixedWidth(compact ? 64 : 200);
    if (m_sidebarStatus != nullptr) m_sidebarStatus->setVisible(!compact);
    if (m_compactStatus) m_compactStatus->setVisible(compact);
    if (m_compactExitIp) m_compactExitIp->setVisible(compact && !m_compactExitIp->text().isEmpty());
    ui->sidebarSpacer->changeSize(0, 0, QSizePolicy::Minimum, compact ? QSizePolicy::Expanding : QSizePolicy::Fixed);
    if (m_brokenRoutes != nullptr) m_brokenRoutes->setVisible(!compact && m_brokenRoutes->property("broken").toBool());
}

void MainWindow::syncSidebar() {
    QWidget *page = ui->pages->currentWidget();
    if (page == pageDialog) page = pageBeforeDialog;
    ui->sideBtn_home->setChecked(page == ui->pageHome);
    ui->sideBtn_settings->setChecked(page == pageSettings);
    ui->sideBtn_config->setChecked(page == pageRouting);
    sideBtnTraffic->setChecked(page == pageTraffic);
    ui->sideBtn_data->setChecked(page == pageSubscriptions);
    sideBtnConnections->setChecked(page == pageConnections);
    ui->sideBtn_logs->setChecked(page == ui->pageLogs);
}

namespace {
    // Keeps the header's Apply button enabled exactly when the dialog's own accept button is.
    class EnableMirror : public QObject {
    public:
        EnableMirror(QAbstractButton *source, QAbstractButton *mirror) : QObject(source), m_mirror(mirror) {
            source->installEventFilter(this);
            mirror->setEnabled(source->isEnabled());
        }

    protected:
        bool eventFilter(QObject *watched, QEvent *event) override {
            if (event->type() == QEvent::EnabledChange && m_mirror) m_mirror->setEnabled(static_cast<QWidget *>(watched)->isEnabled());
            return false;
        }

    private:
        QPointer<QAbstractButton> m_mirror;
    };
}

// The dialog's OK/Cancel row is replaced by the header: Back cancels, Apply saves. Apply on an existing item
// keeps the dialog open; on a new item it is the one save, so it returns like OK always did.
void MainWindow::attachApplyButton(QDialog *dialog) {
    disconnect(dialogApplyConn);
    dialogApply->hide();
    QAbstractButton *accept = nullptr;
    for (auto *box : dialog->findChildren<QDialogButtonBox *>()) {
        for (auto *b : box->buttons()) {
            const auto role = box->buttonRole(b);
            if (role == QDialogButtonBox::AcceptRole || role == QDialogButtonBox::ApplyRole) {
                if (accept == nullptr) accept = b;
                b->hide();
            } else if (role == QDialogButtonBox::RejectRole) {
                b->hide();
            }
        }
        bool anyLeft = false;
        for (auto *b : box->buttons()) anyLeft = anyLeft || !b->isHidden();
        if (!anyLeft) box->hide();
    }
    if (accept == nullptr) return;
    new EnableMirror(accept, dialogApply);
    dialogApply->show();
    dialogApplyConn = connect(dialogApply, &QPushButton::clicked, dialog, [this, dialog, accept] {
        const bool stay = !dialog->property("rebconnectCreates").toBool();
        const bool wasUsing = dialog_is_using;
        dialogStayAfterAccept = stay;
        accept->click();
        dialogStayAfterAccept = false;
        if (stay && dialog->result() == QDialog::Accepted && dialogStayPending) {
            dialogStayPending = false;
            if (wasUsing) setDialogInUse(true);
        }
    });
}

void MainWindow::embedDialog(QDialog *dialog) {
    if (pageDialog == nullptr) {
        dialog->show();
        return;
    }
    dialog->setWindowFlags(Qt::Widget);
    dialog->setWindowModality(Qt::NonModal);
    dialog->setSizeGripEnabled(false);
    dialogTitle->setText(dialog->windowTitle());
    connect(dialog, &QWidget::windowTitleChanged, dialogTitle, &QLabel::setText);

    if (ui->pages->currentWidget() != pageDialog) pageBeforeDialog = ui->pages->currentWidget();
    // Never scroll sideways: the dialog takes the page's width and its content squeezes to fit.
    dialogScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    if (auto *l = dialog->layout()) l->setSizeConstraint(QLayout::SetNoConstraint);
    dialog->setMinimumWidth(0);
    dialog->setSizePolicy(QSizePolicy::Ignored, dialog->sizePolicy().verticalPolicy());
    dialogScroll->setWidget(dialog);
    dialog->setAutoFillBackground(false);
    attachApplyButton(dialog);
    ui->pages->setCurrentWidget(pageDialog);
    dialog->show();

    connect(dialog, &QDialog::finished, this, [this, dialog] {
        // Apply on an existing item: the callers' handlers already ran (and queued the dialog's deletion); keep it.
        if (dialogStayAfterAccept) {
            QCoreApplication::removePostedEvents(dialog, QEvent::DeferredDelete);
            dialog->show();
            dialogStayPending = true;
            return;
        }
        // Leaving through the sidebar already moved on; do not drag the user back.
        if (ui->pages->currentWidget() != pageDialog) return;
        ui->pages->setCurrentWidget(pageBeforeDialog != nullptr ? pageBeforeDialog : ui->pageHome);
        syncSidebar();
    });
}


void MainWindow::updateConnectCard() {
    if (connectCard == nullptr) return;
    const auto running = runningSnapshot();
    const auto state = connection()->connectionState();
    const bool connecting = state == ConnectionState::Connecting;
    const bool disconnecting = state == ConnectionState::Stopping;
    const auto &settings = Configs::dataManager->settingsRepo;

    QString title;
    QString subtitle;
    if (connecting) title = tr("Connecting…");
    else if (disconnecting) title = tr("Disconnecting…");
    else if (running != nullptr) title = running->outbound != nullptr ? running->outbound->DisplayName() : running->name;
    else title = tr("Not Connected");

    if (running != nullptr && !connecting && !disconnecting) {
        subtitle = settings->spmode_vpn ? tr("Tun mode") : settings->spmode_system_proxy ? tr("System proxy") : tr("Local proxy only");
    }
    if (m_compactStatus) {
        m_compactStatus->setText(subtitle.isEmpty() ? title : title + QStringLiteral(" · ") + subtitle);
        m_compactStatus->setToolTip(title.toHtmlEscaped());
    }
    {
        auto name = Configs::dataManager->routesRepo->GetRouteProfileName(Configs::ActiveRouteId());
        if (!name) name = Configs::dataManager->routesRepo->GetRouteProfileName(settings->current_route_id);
        connectCard->setRoutingName(name ? *name : QString());
    }
    connectCard->setConnection(running != nullptr || connecting, connecting || disconnecting, title, subtitle);
}
