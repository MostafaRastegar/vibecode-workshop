#ifndef QT_TODO_APP_TASKCOLUMN_H
#define QT_TODO_APP_TASKCOLUMN_H

#include <QFrame>

#include "task.h"

class QDragEnterEvent;
class QDragLeaveEvent;
class QDragMoveEvent;
class QDropEvent;
class QVBoxLayout;

class TaskColumn : public QFrame
{
    Q_OBJECT

public:
    explicit TaskColumn(Status status, QWidget *parent = nullptr);

    void setCardsLayout(QVBoxLayout *layout);
    void hideIndicator();

signals:
    void taskDropped(int sourceIndex, int targetStatus, int insertPosition);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void dragLeaveEvent(QDragLeaveEvent *event) override;
    void dropEvent(QDropEvent *event) override;

private:
    [[nodiscard]] int insertionIndexAt(const QPoint &globalPos) const;
    void updateIndicator(const QPoint &globalPos);

    Status status_;
    QVBoxLayout *cardsLayout_{nullptr};
    QFrame *indicator_{nullptr};
};

#endif  // QT_TODO_APP_TASKCOLUMN_H
