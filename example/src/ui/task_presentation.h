#ifndef QT_TODO_APP_TASK_PRESENTATION_H
#define QT_TODO_APP_TASK_PRESENTATION_H

#include <QDate>
#include <QString>

#include "task.h"

namespace taskpresentation {

[[nodiscard]] QString numberText(int value);
[[nodiscard]] QString priorityName(Priority priority);
[[nodiscard]] QString statusName(Status status);
[[nodiscard]] QString priorityTone(Priority priority);
[[nodiscard]] QString categoryTone(const QString &category);
[[nodiscard]] QString dueDateText(const Task &task, const QDate &today);
[[nodiscard]] QString dueDateTone(const Task &task, const QDate &today);
[[nodiscard]] QString dueDatePrefix(const Task &task, const QDate &today);
[[nodiscard]] QString statusDotColor(Status status);
[[nodiscard]] QString columnObjectName(Status status);

}  // namespace taskpresentation

#endif  // QT_TODO_APP_TASK_PRESENTATION_H
