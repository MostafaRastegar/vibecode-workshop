#ifndef QT_TODO_APP_TASK_FILTER_H
#define QT_TODO_APP_TASK_FILTER_H

#include <optional>

#include <QDate>
#include <QString>

#include "task.h"

enum class BoardView {
    all,
    today,
    done,
};

struct TaskFilter {
    BoardView view{BoardView::all};
    QString query;
    std::optional<Priority> priority;

    [[nodiscard]] bool matches(const Task &task, const QDate &today) const;
};

#endif  // QT_TODO_APP_TASK_FILTER_H
