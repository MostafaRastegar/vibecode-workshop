#ifndef QT_TODO_APP_TASK_JSON_H
#define QT_TODO_APP_TASK_JSON_H

#include <optional>

#include <QJsonObject>

#include "task.h"

namespace task_json {

[[nodiscard]] QJsonObject toJson(const Task &task);
[[nodiscard]] std::optional<Task> fromJson(const QJsonObject &object);

}  // namespace task_json

#endif  // QT_TODO_APP_TASK_JSON_H
