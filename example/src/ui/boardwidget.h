#ifndef QT_TODO_APP_BOARDWIDGET_H
#define QT_TODO_APP_BOARDWIDGET_H

#include <array>
#include <vector>

#include <QWidget>

#include "task.h"
#include "task_filter.h"

class QLabel;
class QVBoxLayout;
class TaskColumn;

class BoardWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BoardWidget(QWidget *parent = nullptr);

    void render(const std::vector<Task> &tasks, const TaskFilter &filter, int animateIndex = -1);

signals:
    void toggleDoneRequested(int index);
    void moveRequested(int index, Status status);
    void deleteRequested(int index);
    void taskDropped(int sourceIndex, int targetStatus, int insertPosition);
    void addCardRequested(Status status);

private:
    struct ColumnUi {
        Status status{Status::todo};
        TaskColumn *column{nullptr};
        QVBoxLayout *cardsLayout{nullptr};
        QLabel *countLabel{nullptr};
    };

    QWidget *createColumn(Status status);
    void clearLayout(QLayout *layout);
    void animateCardIn(QWidget *card);

    std::array<ColumnUi, statusCount> columns_{};
};

#endif  // QT_TODO_APP_BOARDWIDGET_H
