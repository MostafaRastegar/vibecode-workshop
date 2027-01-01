#include "task_filter.h"

bool TaskFilter::matches(const Task &task, const QDate &today) const
{
    switch (view) {
    case BoardView::all:
        break;
    case BoardView::today:
        if (task.dueDate != today || task.status == Status::done) {
            return false;
        }
        break;
    case BoardView::done:
        if (task.status != Status::done) {
            return false;
        }
        break;
    }

    const QString needle = query.trimmed();
    if (!needle.isEmpty()
        && !task.title.contains(needle, Qt::CaseInsensitive)
        && !task.description.contains(needle, Qt::CaseInsensitive)
        && !task.category.contains(needle, Qt::CaseInsensitive)) {
        return false;
    }

    if (priority.has_value() && task.priority != *priority) {
        return false;
    }
    return true;
}
