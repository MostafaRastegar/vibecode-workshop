#include "json_task_repository.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QSaveFile>
#include <QStandardPaths>

#include "task_json.h"

JsonTaskRepository::JsonTaskRepository(QString filePath)
    : filePath_(std::move(filePath))
{
}

QString JsonTaskRepository::defaultFilePath()
{
    const QString directory = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QDir(directory).filePath(QStringLiteral("tasks.json"));
}

std::vector<Task> JsonTaskRepository::load() const
{
    QFile file(filePath_);
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isArray()) {
        return {};
    }

    std::vector<Task> tasks;
    const QJsonArray array = document.array();
    tasks.reserve(static_cast<std::size_t>(array.size()));
    for (const QJsonValue &value : array) {
        if (!value.isObject()) {
            continue;
        }
        if (const std::optional<Task> task = task_json::fromJson(value.toObject())) {
            tasks.push_back(*task);
        }
    }
    return tasks;
}

bool JsonTaskRepository::save(const std::vector<Task> &tasks)
{
    const QString directory = QFileInfo(filePath_).absolutePath();
    if (!QDir().mkpath(directory)) {
        return false;
    }

    QJsonArray array;
    for (const Task &task : tasks) {
        array.append(task_json::toJson(task));
    }

    QSaveFile file(filePath_);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }
    file.write(QJsonDocument(array).toJson(QJsonDocument::Indented));
    return file.commit();
}
