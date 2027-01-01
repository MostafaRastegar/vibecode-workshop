#ifndef QT_TODO_APP_TASKCARD_H
#define QT_TODO_APP_TASKCARD_H

#include <QFrame>
#include <QPoint>

#include "task.h"

class QMenu;

class TaskCard : public QFrame
{
    Q_OBJECT

public:
    explicit TaskCard(const Task &task, int index, QWidget *parent = nullptr);

signals:
    void toggleDoneRequested(int index);
    void moveRequested(int index, Status status);
    void deleteRequested(int index);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    void setupContent(const Task &task);
    [[nodiscard]] QMenu *createMenu(const Task &task);
    void startDrag();
    void applyShadow();

    int index_{0};
    QPoint pressPosition_;
};

#endif  // QT_TODO_APP_TASKCARD_H
