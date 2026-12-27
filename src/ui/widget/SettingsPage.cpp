#include "include/ui/widget/SettingsPage.h"
#include <QApplication>

#include <QApplication>
#include <QAbstractButton>
#include <QComboBox>
#include <QCursor>
#include <QStyleFactory>
#include <QAction>
#include <QFrame>
#include <QFormLayout>
#include <QHash>
#include <functional>
#include <QHBoxLayout>
#include <QLabel>
#include <QKeyEvent>
#include <QMenu>
#include <QMouseEvent>
#include <QPainter>
#include <QPointer>
#include <QScrollArea>
#include <QStackedWidget>
#include <QToolButton>
#include <QVBoxLayout>

#include "include/ui/utils/LucideIcon.h"
#include "include/ui/utils/ShellColors.h"
#include "include/ui/widget/ConnectCard.h"

namespace {
    // Lucide icon per well-known action; anything else gets a generic one so the text still lines up.
    QString iconFor(const QString &name) {
        static const QHash<QString, QString> map = {
            {"searchSettings", "search"},
            {"menu_basic_settings", "settings"},        {"menu_routing_settings", "route"},     {"menu_vpn_settings", "shield-check"},
            {"menu_preset_settings", "puzzle"},         {"menu_integration_settings", "link"},  {"menu_otp_manager", "key-round"}, {"menu_keyboard_shortcuts", "keyboard"},
            {"menu_manage_groups", "folders"},          {"menu_add_subscription", "rss"},       {"actionAdd_New_Group", "plus"},
            {"actionUpdate_All_Subscriptions", "refresh-cw"}, {"menu_update_subscription", "refresh-cw"}, {"actionEdit_Group", "pencil"},
            {"actionDelete_Group", "trash-2"},          {"actionTraffic_Stats", "chart-column"}, {"menu_exit", "log-out"},
            {"menu_scan_qr", "scan-line"},              {"menu_add_from_clipboard", "clipboard-paste"}, {"menu_add_from_input", "keyboard"},
            {"actionUrl_Test_Group", "zap"},            {"actionSpeedtest_Group", "gauge"},     {"actionAdblock", "ban"},
            {"actionAdd_profile_from_File", "file-up"}, {"actionAuto_Selector", "wand-sparkles"}, {"menu_open_dashboard", "layout-dashboard"},
            {"actionRule_Tester", "flask-conical"},     {"actionUpdate_Rule_Sets", "cloud-download"}, {"actionRestart_Proxy", "rotate-cw"},
            {"menu_open_config_folder", "folder-open"}, {"actionAllow_LAN", "wifi"},            {"actionStart_with_system", "power"},
            {"actionRemember_last_proxy", "history"},   {"actionKill_switch", "shield-alert"},   {"actionCheck_For_Update", "download"}, {"actionAbout", "info"},
            {"actionHide_window", "eye-off"},           {"actionRestart_Program", "rotate-cw"}, {"menu_add_from_input", "keyboard"},
        };
        return map.value(name, QStringLiteral("sliders-horizontal"));
    }

    QString cleaned(QString text) {
        text.remove(QLatin1Char('&'));
        while (text.endsWith(QLatin1Char('.')) ) text.chop(1);
        return text.trimmed();
    }

    class SettingsScrollArea : public QScrollArea {
    public:
        using QScrollArea::QScrollArea;

    protected:
        void scrollContentsBy(int dx, int dy) override {
            // Qt can move cached pixels without sending a mouse move to the rows.
            const QPoint pos = viewport()->mapFromGlobal(QCursor::pos());
            QPointer<QWidget> previous = viewport()->childAt(pos);
            QScrollArea::scrollContentsBy(dx, dy);
            auto *current = viewport()->childAt(pos);
            if (previous == current) return;
            if (previous) previous->update();
            if (current) current->update();
        }
    };

    class Row : public QAbstractButton {
    public:
        Row(QAction *action, QWidget *parent) : QAbstractButton(parent), m_action(action) {
            setCursor(Qt::PointingHandCursor);
            setFocusPolicy(Qt::StrongFocus);
            setAttribute(Qt::WA_Hover);
            m_detail = action->property("settingsDetail").toString();
            m_icon = action->property("settingsIcon").toString();
            if (m_icon.isEmpty()) m_icon = iconFor(action->objectName());
            setMinimumHeight(sizeHint().height());
            setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            if (action->isCheckable()) {
                m_toggle = new ToggleSwitch(this);
                m_toggle->setOn(action->isChecked(), false);
                m_toggle->setAttribute(Qt::WA_TransparentForMouseEvents);
                connect(action, &QAction::toggled, m_toggle, [this](bool on) { m_toggle->setOn(on); });
            }
            connect(action, &QAction::changed, this, [this] { sync(); });
            connect(this, &QAbstractButton::clicked, action, [action] { action->trigger(); });
            sync();
        }

        QSize sizeHint() const override { return {200, 54}; }

    protected:
        bool event(QEvent *event) override {
            if (event->type() == QEvent::ShortcutOverride || event->type() == QEvent::KeyPress) {
                auto *key = static_cast<QKeyEvent *>(event);
                if (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter) {
                    event->accept();
                    if (event->type() == QEvent::KeyPress && !key->isAutoRepeat()) click();
                    return true;
                }
            }
            return QAbstractButton::event(event);
        }

        void paintEvent(QPaintEvent *) override {
            QPainter p(this);
            p.setRenderHint(QPainter::Antialiasing);
            const bool hovered = window()->underMouse() && rect().contains(mapFromGlobal(QCursor::pos()));
            if (hovered || isDown()) {
                p.fillRect(rect(), isDown() ? ShellColors::from(palette()).border : ShellColors::from(palette()).hover);
            }
            if (hasFocus()) {
                p.setPen(QPen(palette().color(QPalette::Link), 2));
                p.drawRoundedRect(rect().adjusted(2, 2, -2, -2), 7, 7);
            }
            const QColor text = isEnabled() ? palette().color(QPalette::Text) : palette().color(QPalette::PlaceholderText);
            QFont f = font();
            f.setPixelSize(13);
            p.setFont(f);
            p.setPen(text);
            const bool rtl = isRightToLeft();
            p.drawPixmap(rtl ? width() - 32 : 14, (height() - 18) / 2,
                         Lucide::pixmap(m_icon, palette().color(QPalette::Link), 18, devicePixelRatioF()));
            const int end = m_toggle ? 60 : 40;
            const int available = qMax(0, width() - 44 - end);
            const int left = rtl ? end : 44;
            const auto align = Qt::AlignLeading | Qt::AlignVCenter;
            p.drawText(QRect(left, m_detail.isEmpty() ? 0 : 6, available, m_detail.isEmpty() ? height() : 21), align,
                       p.fontMetrics().elidedText(m_label, Qt::ElideRight, available));
            if (!m_detail.isEmpty()) {
                f.setPixelSize(11);
                p.setFont(f);
                p.setPen(ShellColors::from(palette()).muted);
                p.drawText(QRect(left, 27, available, 20), align, p.fontMetrics().elidedText(m_detail, Qt::ElideRight, available));
            }
            if (!m_toggle) {
                if (rtl) {
                    p.translate(width(), 0);
                    p.scale(-1, 1);
                }
                p.drawPixmap(width() - 30, (height() - 16) / 2,
                             Lucide::pixmap(QStringLiteral("chevron-right"), palette().color(QPalette::PlaceholderText), 16, devicePixelRatioF()));
            }
        }

        void resizeEvent(QResizeEvent *) override {
            if (m_toggle) m_toggle->move(isRightToLeft() ? 12 : width() - m_toggle->width() - 12, (height() - m_toggle->height()) / 2);
        }

    private:
        void sync() {
            m_label = cleaned(m_action->text());
            setAccessibleName(m_label);
            setAccessibleDescription(m_detail);
            if (!m_detail.isEmpty()) setToolTip(m_detail);
            setEnabled(m_action->isEnabled());
            setVisible(m_action->isVisible());
            update();
        }

        QPointer<QAction> m_action;
        ToggleSwitch *m_toggle = nullptr;
        QString m_label, m_detail, m_icon;
    };
}

QLabel *SettingsPage::heading(const QString &text, QWidget *parent) {
    auto *label = new QLabel(text.toUpper(), parent);
    label->setObjectName(QStringLiteral("settingsHeading"));
    return label;
}

QFrame *SettingsPage::newCard(QWidget *parent) {
    auto *frame = new QFrame(parent);
    frame->setObjectName(QStringLiteral("settingsCard"));
    auto *layout = new QVBoxLayout(frame);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    return frame;
}

void SettingsPage::addCardSeparator(QVBoxLayout *card, int leftMargin) {
    auto *sep = new QFrame;
    sep->setObjectName(QStringLiteral("cardSeparator"));
    sep->setFixedHeight(1);
    auto *wrap = new QHBoxLayout;
    const bool rtl = card->parentWidget()->isRightToLeft();
    wrap->setContentsMargins(rtl ? 0 : leftMargin, 0, rtl ? leftMargin : 0, 0);
    wrap->addWidget(sep);
    card->addLayout(wrap);
}

QWidget *SettingsPage::newScrollPage(QStackedWidget *pages, QVBoxLayout *&body) {
    auto *page = new QWidget(pages);
    page->setObjectName(QStringLiteral("settingsPage"));
    auto *outer = new QVBoxLayout(page);
    outer->setContentsMargins(0, 0, 0, 0);
    auto *scroll = new SettingsScrollArea(page);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    outer->addWidget(scroll);
    auto *content = new QWidget;
    content->setObjectName(QStringLiteral("settingsBody"));
    body = new QVBoxLayout(content);
    body->setContentsMargins(0, 4, 6, 16);
    body->setSpacing(6);
    scroll->setWidget(content);
    pages->addWidget(page);
    return page;
}

void SettingsPage::clearPage(QVBoxLayout *body) {
    while (auto *item = body->takeAt(0)) {
        if (auto *w = item->widget()) w->deleteLater();
        if (auto *l = item->layout()) {
            while (auto *sub = l->takeAt(0)) {
                if (auto *sw = sub->widget()) sw->deleteLater();
                delete sub;
            }
        }
        delete item;
    }
}

SettingsPage::SettingsPage(const QList<Section> &sections, QWidget *parent) : QWidget(parent) {
    setObjectName(QStringLiteral("settingsPage"));
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);

    auto *scroll = new SettingsScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    outer->addWidget(scroll);

    auto *body = new QWidget;
    body->setObjectName(QStringLiteral("settingsBody"));
    auto *lay = new QVBoxLayout(body);
    lay->setContentsMargins(0, 4, 6, 16);
    lay->setSpacing(6);
    scroll->setWidget(body);

    for (const auto &section : sections) {
        lay->addSpacing(8);
        lay->addWidget(heading(section.title, body));
        auto *frame = SettingsPage::newCard(body);
    auto *card = static_cast<QVBoxLayout *>(frame->layout());
        lay->addWidget(frame);

        bool first = true;
        const auto addSeparator = [&] {
            SettingsPage::addCardSeparator(card, 44);
        };

        if (section.themePicker) {
            const auto addPicker = [this, frame, card](const QString &iconName, const QString &title) {
                auto *row = new QWidget(frame);
                row->setMinimumHeight(54);
                auto *form = new QFormLayout(row);
                form->setContentsMargins(14, 4, 12, 4);
                form->setHorizontalSpacing(10);
                form->setVerticalSpacing(4);
                form->setRowWrapPolicy(QFormLayout::WrapLongRows);
                form->setFormAlignment(Qt::AlignLeading | Qt::AlignVCenter);
                form->setLabelAlignment(Qt::AlignLeading | Qt::AlignVCenter);
                form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
                auto *label = new QWidget(row);
                auto *line = new QHBoxLayout(label);
                line->setContentsMargins(0, 0, 0, 0);
                line->setSpacing(10);
                auto *icon = new QLabel(label);
                icon->setPixmap(Lucide::pixmap(iconName, palette().color(QPalette::Link), 18, devicePixelRatioF()));
                icon->setFixedWidth(22);
                line->addWidget(icon);
                line->addWidget(new QLabel(title, label));
                auto *field = new QWidget(row);
                auto *controls = new QHBoxLayout(field);
                controls->setContentsMargins(0, 0, 0, 0);
                controls->addStretch();
                auto *combo = new QComboBox(field);
                combo->setMinimumWidth(150);
                combo->setMaximumWidth(170);
                combo->setAccessibleName(title);
                controls->addWidget(combo);
                form->addRow(label, field);
                card->addWidget(row);
                return combo;
            };
            themeCombo = addPicker(QStringLiteral("palette"), tr("Theme"));
            themeCombo->addItem(QStringLiteral("Default"));
            themeCombo->addItem(QStringLiteral("System"));
            themeCombo->addItems(QStyleFactory::keys());
            themeCombo->addItems({QStringLiteral("QDarkStyle"), QStringLiteral("FlatGray"), QStringLiteral("LightBlue"),
                                  QStringLiteral("SoftPink"), QStringLiteral("BlackSoft")});
            connect(themeCombo, &QComboBox::activated, this, [this](int i) { emit themePicked(themeCombo->itemText(i)); });
            first = false;
            addSeparator();
            homeLayoutCombo = addPicker(QStringLiteral("layout-dashboard"), tr("Home layout"));
            homeLayoutCombo->addItem(tr("Cards"));
            homeLayoutCombo->addItem(tr("Table"));
            homeLayoutCombo->setToolTip(tr("Table adds sorting, filters and choosable columns"));
            connect(homeLayoutCombo, &QComboBox::activated, this, [this](int i) { emit homeLayoutPicked(i == 1); });
        }
        for (QAction *action : section.actions) {
            if (action == nullptr) continue;
            if (!first) addSeparator();
            card->addWidget(new Row(action, body));
            first = false;
        }
    }
    lay->addStretch(1);
}

void SettingsPage::setHomeLayoutTable(bool table) {
    if (homeLayoutCombo != nullptr) homeLayoutCombo->setCurrentIndex(table ? 1 : 0);
}

void SettingsPage::setCurrentTheme(const QString &theme) {
    if (themeCombo == nullptr) return;
    const int i = themeCombo->findText(theme, Qt::MatchFixedString);
    if (i >= 0) themeCombo->setCurrentIndex(i);
}

QWidget *SettingsPage::cardOf(const QList<QAction *> &actions, QWidget *parent) {
    auto *frame = SettingsPage::newCard(parent);
    auto *card = static_cast<QVBoxLayout *>(frame->layout());
    bool first = true;
    for (QAction *action : actions) {
        if (action == nullptr) continue;
        if (!first) {
            SettingsPage::addCardSeparator(card, 44);
        }
        card->addWidget(new Row(action, frame));
        first = false;
    }
    return frame;
}

ListRow::ListRow(const QPixmap &leading, const QString &title, const QString &detail, int minHeight, bool wrapDetail,
                 const QString &badge, QWidget *parent) : QWidget(parent) {
    setCursor(Qt::PointingHandCursor);
    setObjectName(QStringLiteral("listRow"));
    setAttribute(Qt::WA_StyledBackground);
    setMinimumHeight(qMax(54, minHeight));
    auto *h = new QHBoxLayout(this);
    h->setContentsMargins(14, 6, 8, 6);
    h->setSpacing(12);
    auto *icon = new QLabel(this);
    icon->setPixmap(leading);
    icon->setFixedWidth(24);
    h->addWidget(icon);
    auto *col = new QVBoxLayout;
    col->setSpacing(3);
    auto *titleLabel = new QLabel(title, this);
    titleLabel->setObjectName(QStringLiteral("cardTitle"));
    auto *sub = new QLabel(detail, this);
    sub->setObjectName(QStringLiteral("cardSubtitle"));
    sub->setWordWrap(wrapDetail);
    col->addWidget(titleLabel);
    col->addWidget(sub);
    h->addLayout(col, 1);
    if (!badge.isEmpty()) {
        auto *badgeLabel = new QLabel(badge, this);
        badgeLabel->setObjectName(QStringLiteral("activeBadge"));
        h->addWidget(badgeLabel);
    }
    for (auto *child : findChildren<QLabel *>()) child->setAttribute(Qt::WA_TransparentForMouseEvents);
}

QToolButton *ListRow::addButton(const QString &iconName, const QString &tip) {
    const auto sc = ShellColors::from(qApp->palette());
    auto *b = new QToolButton(this);
    b->setIcon(Lucide::icon(iconName, sc.muted, sc.text, 16));
    b->setIconSize(QSize(16, 16));
    b->setToolTip(tip);
    b->setFixedSize(30, 30);
    b->setCursor(Qt::PointingHandCursor);
    layout()->addWidget(b);
    return b;
}

void ListRow::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && onClick) onClick();
}
