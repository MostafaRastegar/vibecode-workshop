#include "taskcolumn.h"

#include <algorithm>

#include <QDragEnterEvent>
#include <QDragLeaveEvent>
#include <QDragMoveEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QVBoxLayout>

#include "taskcard.h"

TaskColumn::TaskColumn(Status status, QWidget *parent)
    : QFrame(parent)
    , status_(status)
{
    setAcceptDrops(true);

    indicator_ = new QFrame(this);
    indicator_->setObjectName(QStringLiteral("DropIndicator"));
    indicator_->setFixedHeight(4);
    indicator_->setAttribute(Qt::WA_TransparentForMouseEvents);
    indicator_->hide();
}

void TaskColumn::setCardsLayout(QVBoxLayout *layout)
{
    cardsLayout_ = layout;
}

void TaskColumn::hideIndicator()
{
    if (indicator_) {
        indicator_->hide();
    }
}

void TaskColumn::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasFormat(QLatin1String(taskMimeType))) {
        event->setDropAction(Qt::MoveAction);
        event->accept();
    } else {
        event->ignore();
    }
}

void TaskColumn::dragMoveEvent(QDragMoveEvent *event)
{
    if (!event->mimeData()->hasFormat(QLatin1String(taskMimeType))) {
        event->ignore();
        return;
    }
    event->setDropAction(Qt::MoveAction);
    event->accept();
    updateIndicator(mapToGlobal(event->position().toPoint()));
}

void TaskColumn::dragLeaveEvent(QDragLeaveEvent *event)
{
    hideIndicator();
    QFrame::dragLeaveEvent(event);
}

void TaskColumn::dropEvent(QDropEvent *event)
{
    if (!event->mimeData()->hasFormat(QLatin1String(taskMimeType))) {
        event->ignore();
        return;
    }
    bool ok = false;
    const int sourceIndex = event->mimeData()->data(QLatin1String(taskMimeType)).toInt(&ok);
    if (!ok) {
        event->ignore();
        return;
    }

    const int insertPosition = insertionIndexAt(mapToGlobal(event->position().toPoint()));
    hideIndicator();
    event->setDropAction(Qt::MoveAction);
    event->accept();
    emit taskDropped(sourceIndex, static_cast<int>(status_), insertPosition);
}

int TaskColumn::insertionIndexAt(const QPoint &globalPos) const
{
    if (!cardsLayout_) {
        return 0;
    }

    int index = 0;
    for (int i = 0; i < cardsLayout_->count(); ++i) {
        QLayoutItem *item = cardsLayout_->itemAt(i);
        auto *card = item ? qobject_cast<TaskCard *>(item->widget()) : nullptr;
        if (!card) {
            continue;
        }
        const QPoint topLeft = card->mapToGlobal(QPoint(0, 0));
        const QPoint bottomRight = card->mapToGlobal(QPoint(card->width(), card->height()));
        if (globalPos.y() >= bottomRight.y()) {
            ++index;
            continue;
        }
        if (globalPos.y() <= topLeft.y()) {
            break;
        }
        if (globalPos.y() > (topLeft.y() + bottomRight.y()) / 2) {
            ++index;
        }
        break;
    }
    return index;
}

void TaskColumn::updateIndicator(const QPoint &globalPos)
{
    if (!indicator_ || !cardsLayout_) {
        return;
    }

    const int index = insertionIndexAt(globalPos);
    QList<TaskCard *> cards;
    cards.reserve(cardsLayout_->count());
    for (int i = 0; i < cardsLayout_->count(); ++i) {
        QLayoutItem *item = cardsLayout_->itemAt(i);
        if (auto *card = item ? qobject_cast<TaskCard *>(item->widget()) : nullptr) {
            cards.append(card);
        }
    }

    int y = 84;
    if (!cards.isEmpty()) {
        if (index < cards.size()) {
            y = cards.at(index)->mapTo(this, QPoint(0, 0)).y() - 8;
        } else {
            TaskCard *last = cards.last();
            y = last->mapTo(this, QPoint(0, last->height())).y() + 4;
        }
    }
    y = std::clamp(y, 70, std::max(70, height() - 74));

    const int margin = 18;
    indicator_->setGeometry(margin, y, std::max(24, width() - margin * 2), 4);
    indicator_->show();
    indicator_->raise();
}
