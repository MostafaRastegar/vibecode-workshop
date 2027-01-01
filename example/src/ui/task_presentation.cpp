#include "task_presentation.h"

#include <QLocale>

namespace taskpresentation {

QString numberText(int value)
{
    return QLocale(QLocale::Persian, QLocale::Iran).toString(value);
}

QString priorityName(Priority priority)
{
    switch (priority) {
    case Priority::high:
        return QStringLiteral("بالا");
    case Priority::medium:
        return QStringLiteral("متوسط");
    case Priority::low:
        return QStringLiteral("پایین");
    }
    return QStringLiteral("متوسط");
}

QString statusName(Status status)
{
    switch (status) {
    case Status::todo:
        return QStringLiteral("برای انجام");
    case Status::doing:
        return QStringLiteral("در حال انجام");
    case Status::done:
        return QStringLiteral("انجام‌شده");
    }
    return QStringLiteral("برای انجام");
}

QString priorityTone(Priority priority)
{
    switch (priority) {
    case Priority::high:
        return QStringLiteral("red");
    case Priority::medium:
        return QStringLiteral("yellow");
    case Priority::low:
        return QStringLiteral("green");
    }
    return QStringLiteral("yellow");
}

QString categoryTone(const QString &category)
{
    static const QStringList tones{
        QStringLiteral("pink"),
        QStringLiteral("green"),
        QStringLiteral("yellow"),
        QStringLiteral("purple"),
        QStringLiteral("gray"),
    };
    return tones.at(static_cast<int>(qHash(category) % static_cast<uint>(tones.size())));
}

QString dueDateText(const Task &task, const QDate &today)
{
    if (task.dueDate == today) {
        return QStringLiteral("امروز");
    }
    if (task.dueDate == today.addDays(1)) {
        return QStringLiteral("فردا");
    }
    return task.dueDate.toString(QStringLiteral("yyyy/MM/dd"));
}

QString dueDateTone(const Task &task, const QDate &today)
{
    if (task.status == Status::done || !task.dueDate.isValid()) {
        return QStringLiteral("gray");
    }
    if (task.dueDate < today) {
        return QStringLiteral("red");
    }
    if (task.dueDate <= today.addDays(1)) {
        return QStringLiteral("yellow");
    }
    return QStringLiteral("pink");
}

QString dueDatePrefix(const Task &task, const QDate &today)
{
    if (task.status == Status::done) {
        return {};
    }
    if (task.dueDate.isValid() && task.dueDate < today) {
        return QStringLiteral("⚠ ");
    }
    return QStringLiteral("📅 ");
}

QString statusDotColor(Status status)
{
    switch (status) {
    case Status::todo:
        return QStringLiteral("#F0559A");
    case Status::doing:
        return QStringLiteral("#F2A31B");
    case Status::done:
        return QStringLiteral("#21B573");
    }
    return QStringLiteral("#F0559A");
}

QString columnObjectName(Status status)
{
    switch (status) {
    case Status::todo:
        return QStringLiteral("ColumnTodo");
    case Status::doing:
        return QStringLiteral("ColumnDoing");
    case Status::done:
        return QStringLiteral("ColumnDone");
    }
    return QStringLiteral("ColumnTodo");
}

}  // namespace taskpresentation
