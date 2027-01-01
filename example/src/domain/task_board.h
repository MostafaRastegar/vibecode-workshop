#ifndef QT_TODO_APP_TASK_BOARD_H
#define QT_TODO_APP_TASK_BOARD_H

#include <array>
#include <vector>

#include "task.h"
#include "task_filter.h"
#include "task_repository.h"

struct MoveResult {
    bool moved{false};
    int newIndex{-1};
};

class TaskBoard
{
public:
    explicit TaskBoard(TaskRepository &repository);

    void load();
    bool save();

    [[nodiscard]] const std::vector<Task> &tasks() const noexcept { return tasks_; }
    [[nodiscard]] bool isValidIndex(int index) const noexcept;
    [[nodiscard]] std::array<int, statusCount> statusCounts() const noexcept;
    [[nodiscard]] std::vector<int> visibleIndices(const TaskFilter &filter) const;

    bool addTask(Task task);
    bool removeTask(int index, Task *removed = nullptr);
    bool insertTask(int index, Task task);
    bool setStatus(int index, Status status);
    bool toggleDone(int index);
    [[nodiscard]] MoveResult moveTask(int sourceIndex,
                                      Status targetStatus,
                                      int insertPosition,
                                      const TaskFilter &filter);

private:
    TaskRepository &repository_;
    std::vector<Task> tasks_;
};

#endif  // QT_TODO_APP_TASK_BOARD_H
