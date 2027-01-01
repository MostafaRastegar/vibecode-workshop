#include "task_json.h"

#include <QJsonValue>

namespace {

QString priorityToKey(Priority priority)
{
    switch (priority) {
    case Priority::high:
        return QStringLiteral("high");
    case Priority::medium:
        return QStringLiteral("medium");
    case Priority::low:
        return QStringLiteral("low");
    }
    return QStringLiteral("medium");
}

Priority priorityFromKey(const QString &key)
{
    if (key == QStringLiteral("high")) {
        return Priority::high;
    }
    if (key == QStringLiteral("low")) {
        return Priority::low;
    }
    return Priority::medium;
}

QString statusToKey(Status status)
{
    switch (status) {
    case Status::todo:
        return QStringLiteral("todo");
    case Status::doing:
        return QStringLiteral("doing");
    case Status::done:
        return QStringLiteral("done");
    }
    return QStringLiteral("todo");
}

Status statusFromKey(const QString &key)
{
    if (key == QStringLiteral("doing")) {
        return Status::doing;
    }
    if (key == QStringLiteral("done")) {
        return Status::done;
    }
    return Status::todo;
}

}  // namespace

namespace task_json {

QJsonObject toJson(const Task &task)
{
    QJsonObject object;
    object.insert(QStringLiteral("title"), task.title);
    object.insert(QStringLiteral("description"), task.description);
    object.insert(QStringLiteral("category"), task.category);
    object.insert(QStringLiteral("dueDate"), task.dueDate.toString(Qt::ISODate));
    object.insert(QStringLiteral("priority"), priorityToKey(task.priority));
    object.insert(QStringLiteral("status"), statusToKey(task.status));
    object.insert(QStringLiteral("done"), task.status == Status::done);
    return object;
}

std::optional<Task> fromJson(const QJsonObject &object)
{
    Task task;
    task.title = object.value(QStringLiteral("title")).toString();
    if (task.title.isEmpty()) {
        return std::nullopt;
    }
    task.description = object.value(QStringLiteral("description")).toString();
    task.category = object.value(QStringLiteral("category")).toString();
    task.dueDate = QDate::fromString(object.value(QStringLiteral("dueDate")).toString(), Qt::ISODate);
    task.priority = priorityFromKey(object.value(QStringLiteral("priority")).toString());
    if (object.contains(QStringLiteral("status"))) {
        task.status = statusFromKey(object.value(QStringLiteral("status")).toString());
    } else {
        const bool done = object.value(QStringLiteral("done")).toBool(false);
        task.status = done ? Status::done : Status::todo;
    }
    return task;
}

}  // namespace task_json
