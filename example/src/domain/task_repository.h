#ifndef QT_TODO_APP_TASK_REPOSITORY_H
#define QT_TODO_APP_TASK_REPOSITORY_H

#include <vector>

#include "task.h"

class TaskRepository
{
public:
    virtual ~TaskRepository() = default;

    TaskRepository(const TaskRepository &) = delete;
    TaskRepository &operator=(const TaskRepository &) = delete;

    [[nodiscard]] virtual std::vector<Task> load() const = 0;
    virtual bool save(const std::vector<Task> &tasks) = 0;

protected:
    TaskRepository() = default;
};

#endif  // QT_TODO_APP_TASK_REPOSITORY_H
