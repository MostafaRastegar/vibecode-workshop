#include "sidebar.h"

#include <QButtonGroup>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include "task_presentation.h"

namespace {

QLabel *makeSectionLabel(const QString &text, QWidget *parent)
{
    auto *label = new QLabel(text, parent);
    label->setObjectName(QStringLiteral("SectionLabel"));
    return label;
}

}  // namespace

Sidebar::Sidebar(QWidget *parent)
    : QFrame(parent)
{
    setObjectName(QStringLiteral("Sidebar"));
    setFixedWidth(256);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(18, 22, 18, 22);
    layout->setSpacing(14);

    auto *brandRow = new QHBoxLayout();
    brandRow->setSpacing(10);
    auto *brandIcon = new QLabel(QStringLiteral("T"), this);
    brandIcon->setObjectName(QStringLiteral("BrandIcon"));
    brandIcon->setFixedSize(36, 36);
    brandIcon->setAlignment(Qt::AlignCenter);

    auto *brandText = new QVBoxLayout();
    brandText->setSpacing(0);
    auto *brandTitle = new QLabel(QStringLiteral("Trellite"), this);
    brandTitle->setObjectName(QStringLiteral("BrandTitle"));
    brandText->addWidget(brandTitle);
    brandText->addWidget(makeSectionLabel(QStringLiteral("مدیریت وظایف"), this));
    brandRow->addWidget(brandIcon);
    brandRow->addLayout(brandText);
    brandRow->addStretch();
    layout->addLayout(brandRow);
    layout->addSpacing(6);

    layout->addWidget(makeSectionLabel(QStringLiteral("فضای کاری"), this));

    navAll_ = createNavButton(QStringLiteral("🚀  برد وظایف"), BoardView::all, true);
    navToday_ = createNavButton(QStringLiteral("📌  سررسید امروز"), BoardView::today, false);
    navDone_ = createNavButton(QStringLiteral("✅  انجام‌شده‌ها"), BoardView::done, false);
    auto *navGroup = new QButtonGroup(this);
    navGroup->setExclusive(true);
    navGroup->addButton(navAll_);
    navGroup->addButton(navToday_);
    navGroup->addButton(navDone_);
    layout->addWidget(navAll_);
    layout->addWidget(navToday_);
    layout->addWidget(navDone_);

    auto *newTaskButton = new QPushButton(QStringLiteral("＋  وظیفه جدید"), this);
    newTaskButton->setObjectName(QStringLiteral("NewTaskSoft"));
    newTaskButton->setCursor(Qt::PointingHandCursor);
    connect(newTaskButton, &QPushButton::clicked, this, &Sidebar::newTaskRequested);
    layout->addWidget(newTaskButton);

    layout->addSpacing(4);
    layout->addWidget(makeSectionLabel(QStringLiteral("لیست‌های این برد"), this));
    layout->addWidget(createListsSection());
    layout->addStretch();
    layout->addWidget(createTipCard());

    auto *divider = new QFrame(this);
    divider->setFixedHeight(1);
    divider->setStyleSheet(QStringLiteral("background: #F7E3EC; border: none;"));
    layout->addWidget(divider);
    layout->addWidget(createUserRow());
}

QPushButton *Sidebar::createNavButton(const QString &text, BoardView view, bool checked)
{
    auto *button = new QPushButton(text, this);
    button->setObjectName(QStringLiteral("NavButton"));
    button->setCheckable(true);
    button->setChecked(checked);
    button->setCursor(Qt::PointingHandCursor);
    connect(button, &QPushButton::clicked, this, [this, view] {
        emit viewSelected(view);
    });
    return button;
}

QWidget *Sidebar::createListsSection()
{
    auto *section = new QWidget(this);
    auto *layout = new QVBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    const std::array<Status, statusCount> statuses{Status::todo, Status::doing, Status::done};
    for (Status status : statuses) {
        auto *row = new QHBoxLayout();
        row->setSpacing(8);
        auto *dot = new QLabel(section);
        dot->setFixedSize(8, 8);
        dot->setStyleSheet(
            QStringLiteral("background: %1; border-radius: 4px;")
                .arg(taskpresentation::statusDotColor(status)));
        auto *name = new QLabel(taskpresentation::statusName(status), section);
        name->setStyleSheet(QStringLiteral("color: #6B4257; font-size: 12px; font-weight: 600;"));
        auto *count = new QLabel(QStringLiteral("۰"), section);
        count->setStyleSheet(QStringLiteral("color: #A0677F; font-size: 11px; font-weight: 800;"));
        row->addWidget(dot);
        row->addWidget(name);
        row->addStretch();
        row->addWidget(count);
        countLabels_[statusIndex(status)] = count;
        layout->addLayout(row);
    }
    return section;
}

QWidget *Sidebar::createTipCard()
{
    auto *tipCard = new QFrame(this);
    tipCard->setObjectName(QStringLiteral("TipCard"));
    auto *layout = new QVBoxLayout(tipCard);
    layout->setContentsMargins(14, 12, 14, 12);
    layout->setSpacing(4);

    auto *title = new QLabel(QStringLiteral("💡 نکته کوچک"), tipCard);
    title->setObjectName(QStringLiteral("TipTitle"));
    auto *text = new QLabel(
        QStringLiteral("برای جابه‌جایی کارت بین ستون‌ها، کارت را بکش و روی ستون مقصد رها کن."),
        tipCard);
    text->setObjectName(QStringLiteral("TipText"));
    text->setWordWrap(true);
    layout->addWidget(title);
    layout->addWidget(text);
    return tipCard;
}

QWidget *Sidebar::createUserRow()
{
    auto *rowWidget = new QWidget(this);
    auto *row = new QHBoxLayout(rowWidget);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(10);

    auto *avatar = new QLabel(QStringLiteral("ش"), rowWidget);
    avatar->setObjectName(QStringLiteral("Avatar"));
    avatar->setFixedSize(32, 32);
    avatar->setAlignment(Qt::AlignCenter);

    auto *userText = new QVBoxLayout();
    userText->setSpacing(0);
    auto *userName = new QLabel(QStringLiteral("شما"), rowWidget);
    userName->setStyleSheet(QStringLiteral("color: #3D2233; font-size: 12px; font-weight: 800;"));
    auto *userSpace = new QLabel(QStringLiteral("فضای شخصی"), rowWidget);
    userSpace->setStyleSheet(QStringLiteral("color: #A0677F; font-size: 10px; font-weight: 600;"));
    userText->addWidget(userName);
    userText->addWidget(userSpace);

    row->addWidget(avatar);
    row->addLayout(userText);
    row->addStretch();
    return rowWidget;
}

void Sidebar::setCounts(const std::array<int, statusCount> &counts)
{
    for (int i = 0; i < statusCount; ++i) {
        if (countLabels_[i]) {
            countLabels_[i]->setText(taskpresentation::numberText(counts[i]));
        }
    }
}

void Sidebar::setActiveView(BoardView view)
{
    switch (view) {
    case BoardView::all:
        navAll_->setChecked(true);
        break;
    case BoardView::today:
        navToday_->setChecked(true);
        break;
    case BoardView::done:
        navDone_->setChecked(true);
        break;
    }
}
