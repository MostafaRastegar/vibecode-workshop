#ifndef QT_TODO_APP_TASK_H
#define QT_TODO_APP_TASK_H

#include <QDate>
#include <QString>

inline constexpr char taskMimeType[] = "application/x-trellite-task";

enum class Priority {
    high = 0,
    medium = 1,
    low = 2,
};

enum class Status {
    todo = 0,
    doing = 1,
    done = 2,
};

inline constexpr int statusCount = 3;

[[nodiscard]] constexpr int statusIndex(Status status) noexcept
{
    return static_cast<int>(status);
}

struct Task {
    QString title;
    QString description;
    QString category;
    QDate dueDate;
    Priority priority{Priority::medium};
    Status status{Status::todo};
};

#endif  // QT_TODO_APP_TASK_H
