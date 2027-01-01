#include "boardwidget.h"

#include <QAction>
#include <QDate>
#include <QEasingCurve>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QScrollArea>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

#include "task_presentation.h"
#include "taskcard.h"
#include "taskcolumn.h"

BoardWidget::BoardWidget(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(16);
    for (Status status : {Status::todo, Status::doing, Status::done}) {
        layout->addWidget(createColumn(status), 1);
    }
}

QWidget *BoardWidget::createColumn(Status status)
{
    auto *frame = new TaskColumn(status, this);
    frame->setObjectName(taskpresentation::columnObjectName(status));
    auto *layout = new QVBoxLayout(frame);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(12);

    auto *headerRow = new QHBoxLayout();
    headerRow->setSpacing(8);
    auto *dot = new QLabel(frame);
    dot->setFixedSize(10, 10);
    dot->setStyleSheet(
        QStringLiteral("background: %1; border-radius: 5px;")
            .arg(taskpresentation::statusDotColor(status)));
    auto *title = new QLabel(taskpresentation::statusName(status), frame);
    title->setObjectName(QStringLiteral("ColumnTitle"));
    auto *count = new QLabel(QStringLiteral("۰"), frame);
    count->setObjectName(QStringLiteral("CountBadge"));
    count->setAlignment(Qt::AlignCenter);

    auto *menuButton = new QToolButton(frame);
    menuButton->setObjectName(QStringLiteral("ColumnMenuButton"));
    menuButton->setText(QStringLiteral("⋯"));
    menuButton->setPopupMode(QToolButton::InstantPopup);
    menuButton->setCursor(Qt::PointingHandCursor);
    auto *menu = new QMenu(menuButton);
    auto *addHere = menu->addAction(QStringLiteral("＋ افزودن کارت به این ستون"));
    connect(addHere, &QAction::triggered, this, [this, status] {
        emit addCardRequested(status);
    });
    menuButton->setMenu(menu);

    headerRow->addWidget(dot);
    headerRow->addWidget(title);
    headerRow->addWidget(count);
    headerRow->addStretch();
    headerRow->addWidget(menuButton);
    layout->addLayout(headerRow);

    auto *scroll = new QScrollArea(frame);
    scroll->setObjectName(QStringLiteral("ColumnScroll"));
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setStyleSheet(
        QStringLiteral("QScrollArea { background: transparent; border: none; }"
                       "QScrollArea > QWidget > QWidget { background: transparent; }"));
    scroll->viewport()->setAutoFillBackground(false);

    auto *container = new QWidget(scroll);
    container->setAutoFillBackground(false);
    auto *cardsLayout = new QVBoxLayout(container);
    cardsLayout->setContentsMargins(0, 0, 4, 0);
    cardsLayout->setSpacing(12);
    cardsLayout->setAlignment(Qt::AlignTop);
    scroll->setWidget(container);
    layout->addWidget(scroll, 1);

    auto *addCardButton = new QPushButton(QStringLiteral("＋  افزودن کارت"), frame);
    addCardButton->setObjectName(QStringLiteral("AddCardButton"));
    addCardButton->setCursor(Qt::PointingHandCursor);
    connect(addCardButton, &QPushButton::clicked, this, [this, status] {
        emit addCardRequested(status);
    });
    layout->addWidget(addCardButton);

    frame->setCardsLayout(cardsLayout);
    connect(frame, &TaskColumn::taskDropped, this, &BoardWidget::taskDropped, Qt::QueuedConnection);

    columns_[statusIndex(status)] = ColumnUi{status, frame, cardsLayout, count};
    return frame;
}

void BoardWidget::render(const std::vector<Task> &tasks, const TaskFilter &filter, int animateIndex)
{
    for (ColumnUi &column : columns_) {
        if (column.cardsLayout) {
            clearLayout(column.cardsLayout);
        }
    }

    std::array<int, statusCount> totals{};
    for (const Task &task : tasks) {
        ++totals[statusIndex(task.status)];
    }
    for (const ColumnUi &column : columns_) {
        column.countLabel->setText(taskpresentation::numberText(totals[statusIndex(column.status)]));
    }

    std::array<int, statusCount> visible{};
    const QDate today = QDate::currentDate();
    for (int i = 0; i < static_cast<int>(tasks.size()); ++i) {
        const Task &task = tasks[static_cast<std::size_t>(i)];
        if (!filter.matches(task, today)) {
            continue;
        }

        auto *card = new TaskCard(task, i);
        connect(card, &TaskCard::toggleDoneRequested, this, &BoardWidget::toggleDoneRequested);
        connect(card, &TaskCard::moveRequested, this, &BoardWidget::moveRequested);
        connect(card, &TaskCard::deleteRequested, this, &BoardWidget::deleteRequested);

        ColumnUi &column = columns_[statusIndex(task.status)];
        column.cardsLayout->addWidget(card);
        ++visible[statusIndex(task.status)];
        if (i == animateIndex) {
            animateCardIn(card);
        }
    }

    for (const ColumnUi &column : columns_) {
        if (visible[statusIndex(column.status)] == 0) {
            auto *empty = new QLabel(QStringLiteral("کارتی برای نمایش نیست"), column.column);
            empty->setObjectName(QStringLiteral("EmptyLabel"));
            empty->setAlignment(Qt::AlignCenter);
            column.cardsLayout->addWidget(empty);
        }
    }
}

void BoardWidget::clearLayout(QLayout *layout)
{
    while (QLayoutItem *item = layout->takeAt(0)) {
        if (QWidget *widget = item->widget()) {
            widget->hide();
            widget->setParent(nullptr);
            widget->deleteLater();
        }
        delete item;
    }
}

void BoardWidget::animateCardIn(QWidget *card)
{
    card->setMaximumHeight(0);
    QTimer::singleShot(0, card, [card] {
        auto *animation = new QPropertyAnimation(card, "maximumHeight", card);
        animation->setDuration(240);
        animation->setStartValue(0);
        animation->setEndValue(card->sizeHint().height());
        animation->setEasingCurve(QEasingCurve::OutCubic);
        QObject::connect(animation, &QPropertyAnimation::finished, card, [card] {
            card->setMaximumHeight(QWIDGETSIZE_MAX);
        });
        animation->start(QAbstractAnimation::DeleteWhenStopped);
    });
}
