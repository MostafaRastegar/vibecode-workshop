#include "taskcard.h"

#include <QAction>
#include <QApplication>
#include <QCursor>
#include <QDate>
#include <QDrag>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsOpacityEffect>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QMimeData>
#include <QMouseEvent>
#include <QPainter>
#include <QPixmap>
#include <QPushButton>
#include <QToolButton>
#include <QVBoxLayout>

#include "task_presentation.h"

namespace {

QLabel *makeChip(const QString &text, const QString &tone)
{
    auto *chip = new QLabel(text);
    chip->setObjectName(QStringLiteral("Chip"));
    chip->setProperty("tone", tone);
    chip->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    chip->setAttribute(Qt::WA_TransparentForMouseEvents);
    return chip;
}

QLabel *makeLabel(const QString &text, const char *objectName)
{
    auto *label = new QLabel(text);
    label->setObjectName(QString::fromLatin1(objectName));
    label->setWordWrap(true);
    label->setAttribute(Qt::WA_TransparentForMouseEvents);
    return label;
}

}  // namespace

TaskCard::TaskCard(const Task &task, int index, QWidget *parent)
    : QFrame(parent)
    , index_(index)
{
    setObjectName(QStringLiteral("TaskCard"));
    setCursor(Qt::OpenHandCursor);
    applyShadow();
    setupContent(task);
}

void TaskCard::setupContent(const Task &task)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(14, 13, 14, 13);
    layout->setSpacing(8);

    auto *topRow = new QHBoxLayout();
    topRow->setSpacing(6);
    if (!task.category.isEmpty()) {
        topRow->addWidget(makeChip(task.category, taskpresentation::categoryTone(task.category)));
    }
    topRow->addWidget(makeChip(taskpresentation::priorityName(task.priority),
                               taskpresentation::priorityTone(task.priority)));
    topRow->addStretch();

    auto *menuButton = new QToolButton(this);
    menuButton->setObjectName(QStringLiteral("CardMenuButton"));
    menuButton->setText(QStringLiteral("⋯"));
    menuButton->setPopupMode(QToolButton::InstantPopup);
    menuButton->setCursor(Qt::PointingHandCursor);
    menuButton->setMenu(createMenu(task));
    topRow->addWidget(menuButton);
    layout->addLayout(topRow);

    layout->addWidget(makeLabel(task.title, "CardTitle"));
    if (!task.description.isEmpty()) {
        layout->addWidget(makeLabel(task.description, "CardDescription"));
    }

    auto *footerRow = new QHBoxLayout();
    footerRow->setSpacing(8);

    auto *checkButton = new QPushButton(QStringLiteral("✓"), this);
    checkButton->setObjectName(QStringLiteral("CheckButton"));
    checkButton->setCheckable(true);
    checkButton->setChecked(task.status == Status::done);
    checkButton->setFixedSize(22, 22);
    checkButton->setCursor(Qt::PointingHandCursor);
    checkButton->setToolTip(QStringLiteral("علامت‌گذاری به‌عنوان انجام‌شده"));
    connect(checkButton, &QPushButton::clicked, this, [this] {
        emit toggleDoneRequested(index_);
    });
    footerRow->addWidget(checkButton);

    const QDate today = QDate::currentDate();
    const QString dueLabel = taskpresentation::dueDatePrefix(task, today)
        + taskpresentation::dueDateText(task, today);
    footerRow->addWidget(makeChip(dueLabel, taskpresentation::dueDateTone(task, today)));
    footerRow->addStretch();
    layout->addLayout(footerRow);
}

QMenu *TaskCard::createMenu(const Task &task)
{
    auto *menu = new QMenu(this);

    if (task.status == Status::done) {
        auto *reopen = menu->addAction(QStringLiteral("↩ بازگردانی به «برای انجام»"));
        connect(reopen, &QAction::triggered, this, [this] {
            emit moveRequested(index_, Status::todo);
        });
    } else {
        if (task.status == Status::todo) {
            auto *start = menu->addAction(QStringLiteral("▶ شروع کار (در حال انجام)"));
            connect(start, &QAction::triggered, this, [this] {
                emit moveRequested(index_, Status::doing);
            });
        }
        auto *finish = menu->addAction(QStringLiteral("✓ علامت انجام‌شده"));
        connect(finish, &QAction::triggered, this, [this] {
            emit moveRequested(index_, Status::done);
        });
        if (task.status == Status::doing) {
            auto *back = menu->addAction(QStringLiteral("↩ بازگردانی به «برای انجام»"));
            connect(back, &QAction::triggered, this, [this] {
                emit moveRequested(index_, Status::todo);
            });
        }
    }

    menu->addSeparator();
    auto *remove = menu->addAction(QStringLiteral("🗑 حذف"));
    connect(remove, &QAction::triggered, this, [this] {
        emit deleteRequested(index_);
    });
    return menu;
}

void TaskCard::applyShadow()
{
    auto *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(24);
    shadow->setOffset(0, 6);
    shadow->setColor(QColor(190, 60, 120, 28));
    setGraphicsEffect(shadow);
}

void TaskCard::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        pressPosition_ = event->position().toPoint();
        event->accept();
        return;
    }
    QFrame::mousePressEvent(event);
}

void TaskCard::mouseMoveEvent(QMouseEvent *event)
{
    if (!(event->buttons() & Qt::LeftButton)) {
        QFrame::mouseMoveEvent(event);
        return;
    }
    const QPoint delta = event->position().toPoint() - pressPosition_;
    if (delta.manhattanLength() < QApplication::startDragDistance()) {
        event->accept();
        return;
    }
    event->accept();
    startDrag();
}

void TaskCard::startDrag()
{
    const QPoint hotSpot = mapFromGlobal(QCursor::pos());
    auto *drag = new QDrag(this);
    auto *mime = new QMimeData();
    mime->setData(QLatin1String(taskMimeType), QByteArray::number(index_));
    drag->setMimeData(mime);

    const QPixmap source = grab();
    QPixmap preview(source.size());
    preview.fill(Qt::transparent);
    QPainter painter(&preview);
    painter.setOpacity(0.92);
    painter.drawPixmap(0, 0, source);
    painter.end();
    drag->setPixmap(preview);
    drag->setHotSpot(hotSpot);

    auto *dim = new QGraphicsOpacityEffect(this);
    dim->setOpacity(0.35);
    setGraphicsEffect(dim);
    setCursor(Qt::ClosedHandCursor);

    drag->exec(Qt::MoveAction);

    setCursor(Qt::OpenHandCursor);
    applyShadow();
}
