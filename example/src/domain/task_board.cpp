#include "task_board.h"

#include <algorithm>

TaskBoard::TaskBoard(TaskRepository &repository)
    : repository_(repository)
{
}

void TaskBoard::load()
{
    tasks_ = repository_.load();
}

bool TaskBoard::save()
{
    return repository_.save(tasks_);
}

bool TaskBoard::isValidIndex(int index) const noexcept
{
    return index >= 0 && index < static_cast<int>(tasks_.size());
}

std::array<int, statusCount> TaskBoard::statusCounts() const noexcept
{
    std::array<int, statusCount> counts{};
    for (const Task &task : tasks_) {
        ++counts[statusIndex(task.status)];
    }
    return counts;
}

std::vector<int> TaskBoard::visibleIndices(const TaskFilter &filter) const
{
    std::vector<int> indices;
    const QDate today = QDate::currentDate();
    for (int i = 0; i < static_cast<int>(tasks_.size()); ++i) {
        if (filter.matches(tasks_[i], today)) {
            indices.push_back(i);
        }
    }
    return indices;
}

bool TaskBoard::addTask(Task task)
{
    task.title = task.title.trimmed();
    if (task.title.isEmpty()) {
        return false;
    }
    tasks_.push_back(std::move(task));
    return save();
}

bool TaskBoard::removeTask(int index, Task *removed)
{
    if (!isValidIndex(index)) {
        return false;
    }
    if (removed) {
        *removed = tasks_[index];
    }
    tasks_.erase(tasks_.begin() + index);
    return save();
}

bool TaskBoard::insertTask(int index, Task task)
{
    if (index < 0 || index > static_cast<int>(tasks_.size())) {
        return false;
    }
    tasks_.insert(tasks_.begin() + index, std::move(task));
    return save();
}

bool TaskBoard::setStatus(int index, Status status)
{
    if (!isValidIndex(index)) {
        return false;
    }
    tasks_[index].status = status;
    return save();
}

bool TaskBoard::toggleDone(int index)
{
    if (!isValidIndex(index)) {
        return false;
    }
    Task &task = tasks_[index];
    task.status = task.status == Status::done ? Status::todo : Status::done;
    return save();
}

MoveResult TaskBoard::moveTask(int sourceIndex,
                               Status targetStatus,
                               int insertPosition,
                               const TaskFilter &filter)
{
    if (!isValidIndex(sourceIndex)) {
        return {};
    }

    std::vector<int> targetVisible;
    for (const int index : visibleIndices(filter)) {
        if (tasks_[index].status == targetStatus) {
            targetVisible.push_back(index);
        }
    }

    int beforeIndex = -1;
    int afterIndex = -1;
    if (insertPosition >= 0 && insertPosition < static_cast<int>(targetVisible.size())) {
        beforeIndex = targetVisible[insertPosition];
    } else if (!targetVisible.empty()) {
        afterIndex = targetVisible.back();
    }

    Task moved = tasks_[sourceIndex];
    moved.status = targetStatus;
    tasks_.erase(tasks_.begin() + sourceIndex);

    const auto adjustForRemoval = [sourceIndex](int &index) {
        if (index > sourceIndex) {
            --index;
        }
    };

    int newIndex = 0;
    if (beforeIndex >= 0) {
        adjustForRemoval(beforeIndex);
        newIndex = beforeIndex;
        tasks_.insert(tasks_.begin() + beforeIndex, moved);
    } else if (afterIndex >= 0) {
        adjustForRemoval(afterIndex);
        newIndex = afterIndex + 1;
        tasks_.insert(tasks_.begin() + afterIndex + 1, moved);
    } else {
        newIndex = static_cast<int>(tasks_.size());
        tasks_.push_back(moved);
    }

    save();
    return {true, newIndex};
}
