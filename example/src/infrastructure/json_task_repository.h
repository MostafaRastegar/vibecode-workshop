#ifndef QT_TODO_APP_JSON_TASK_REPOSITORY_H
#define QT_TODO_APP_JSON_TASK_REPOSITORY_H

#include <QString>

#include "task_repository.h"

class JsonTaskRepository final : public TaskRepository
{
public:
    explicit JsonTaskRepository(QString filePath = defaultFilePath());

    [[nodiscard]] std::vector<Task> load() const override;
    bool save(const std::vector<Task> &tasks) override;

    [[nodiscard]] static QString defaultFilePath();
    [[nodiscard]] const QString &filePath() const noexcept { return filePath_; }

private:
    QString filePath_;
};

#endif  // QT_TODO_APP_JSON_TASK_REPOSITORY_H
