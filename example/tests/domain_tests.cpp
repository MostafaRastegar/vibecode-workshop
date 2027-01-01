#include <cstdio>
#include <vector>

#include <QDate>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>

#include "json_task_repository.h"
#include "task_board.h"
#include "task_filter.h"
#include "task_json.h"

namespace {

int failures = 0;

void expect(bool condition, const char *message)
{
    if (!condition) {
        ++failures;
        std::printf("FAIL: %s\n", message);
    }
}

Task makeTask(const QString &title, Status status = Status::todo, Priority priority = Priority::medium)
{
    Task task;
    task.title = title;
    task.description = QStringLiteral("description");
    task.category = QStringLiteral("دسته");
    task.dueDate = QDate(2026, 6, 15);
    task.priority = priority;
    task.status = status;
    return task;
}

void testJsonMapping()
{
    Task task = makeTask(QStringLiteral("کار آزمایشی"), Status::doing, Priority::high);
    const QJsonObject object = task_json::toJson(task);
    expect(object.value(QStringLiteral("status")).toString() == QStringLiteral("doing"),
           "json encodes status key");
    expect(object.value(QStringLiteral("priority")).toString() == QStringLiteral("high"),
           "json encodes priority key");

    const auto restored = task_json::fromJson(object);
    expect(restored.has_value(), "json decodes a valid task");
    if (restored) {
        expect(restored->title == task.title, "json round-trip title");
        expect(restored->status == Status::doing, "json round-trip status");
        expect(restored->priority == Priority::high, "json round-trip priority");
        expect(restored->dueDate == task.dueDate, "json round-trip due date");
    }

    QJsonObject legacy;
    legacy.insert(QStringLiteral("title"), QStringLiteral("قدیمی"));
    legacy.insert(QStringLiteral("done"), true);
    const auto migrated = task_json::fromJson(legacy);
    expect(migrated && migrated->status == Status::done, "legacy done flag migrates to done status");

    expect(!task_json::fromJson(QJsonObject{}).has_value(), "empty object is rejected");
}

void testRepository(const QString &directory)
{
    const QString path = directory + QStringLiteral("/nested/tasks.json");
    JsonTaskRepository repository(path);
    std::vector<Task> tasks{makeTask(QStringLiteral("اول")), makeTask(QStringLiteral("دوم"), Status::done)};
    expect(repository.save(tasks), "repository saves tasks");

    const std::vector<Task> loaded = repository.load();
    expect(loaded.size() == 2, "repository loads saved tasks");
    if (loaded.size() == 2) {
        expect(loaded[0].title == QStringLiteral("اول"), "repository preserves order");
        expect(loaded[1].status == Status::done, "repository preserves status");
    }

    expect(JsonTaskRepository(directory + QStringLiteral("/missing.json")).load().empty(),
           "missing file loads as empty");

    const QString corruptPath = directory + QStringLiteral("/corrupt.json");
    QFile corrupt(corruptPath);
    if (corrupt.open(QIODevice::WriteOnly)) {
        corrupt.write("{ not valid json");
    }
    expect(JsonTaskRepository(corruptPath).load().empty(), "corrupt file loads as empty");
}

void testFilter()
{
    const QDate today(2026, 6, 15);
    Task task = makeTask(QStringLiteral("طراحی صفحه"), Status::todo, Priority::high);
    task.dueDate = today;

    TaskFilter filter;
    expect(filter.matches(task, today), "empty filter matches");

    filter.view = BoardView::today;
    expect(filter.matches(task, today), "today view matches due-today task");
    Task doneToday = task;
    doneToday.status = Status::done;
    expect(!filter.matches(doneToday, today), "today view excludes done tasks");

    filter = {};
    filter.view = BoardView::done;
    expect(filter.matches(doneToday, today) && !filter.matches(task, today), "done view filters by status");

    filter = {};
    filter.query = QStringLiteral("  طراحی  ");
    expect(filter.matches(task, today), "query matches title after trimming");
    filter.query = QStringLiteral("DESCRIPTION");
    expect(filter.matches(task, today), "query matches description case-insensitively");
    filter.query = QStringLiteral("ناموجود");
    expect(!filter.matches(task, today), "query mismatch excludes task");

    filter = {};
    filter.priority = Priority::low;
    expect(!filter.matches(task, today), "priority mismatch excludes task");
    filter.priority = Priority::high;
    expect(filter.matches(task, today), "priority match includes task");
}

void testBoard(const QString &directory)
{
    const QString path = directory + QStringLiteral("/board.json");
    JsonTaskRepository repository(path);
    TaskBoard board(repository);
    board.load();
    expect(board.tasks().empty(), "board starts empty when file is missing");

    expect(!board.addTask(makeTask(QStringLiteral("   "))), "empty title is rejected");
    expect(board.addTask(makeTask(QStringLiteral("A"))), "add task A");
    expect(board.addTask(makeTask(QStringLiteral("B"))), "add task B");
    expect(board.addTask(makeTask(QStringLiteral("C"), Status::doing)), "add task C");

    const auto counts = board.statusCounts();
    expect(counts[statusIndex(Status::todo)] == 2 && counts[statusIndex(Status::doing)] == 1
               && counts[statusIndex(Status::done)] == 0,
           "status counts are correct");

    const TaskFilter allFilter;
    expect(board.visibleIndices(allFilter).size() == 3, "all filter shows every task");

    expect(board.toggleDone(0), "toggle done succeeds");
    expect(board.tasks()[0].status == Status::done, "toggle moves todo to done");
    expect(board.setStatus(0, Status::todo), "set status succeeds");
    expect(board.tasks()[0].status == Status::todo, "set status restores todo");

    const MoveResult crossColumn = board.moveTask(0, Status::doing, 0, allFilter);
    expect(crossColumn.moved && crossColumn.newIndex == 1, "cross-column drop computes new index");
    expect(board.tasks()[1].title == QStringLiteral("A") && board.tasks()[1].status == Status::doing,
           "cross-column drop inserts at target position");
    expect(board.tasks()[0].title == QStringLiteral("B"), "remaining tasks keep order");

    const MoveResult reorder = board.moveTask(1, Status::doing, 2, allFilter);
    expect(reorder.moved && reorder.newIndex == 2, "same-column reorder moves to bottom");
    expect(board.tasks()[1].title == QStringLiteral("C") && board.tasks()[2].title == QStringLiteral("A"),
           "same-column reorder updates order");

    Task removed;
    expect(board.removeTask(0, &removed) && removed.title == QStringLiteral("B"), "remove returns removed task");
    expect(board.tasks().size() == 2, "remove shrinks task list");
    expect(board.insertTask(0, removed), "insert restores removed task");
    expect(board.tasks()[0].title == QStringLiteral("B"), "insert restores at requested position");

    TaskBoard reloaded(repository);
    reloaded.load();
    expect(reloaded.tasks().size() == board.tasks().size(), "persistence keeps task count");
    expect(reloaded.tasks().size() == 3 && reloaded.tasks()[2].title == QStringLiteral("A"),
           "persistence keeps order and status");
}

}  // namespace

int main()
{
    QTemporaryDir tempDir;
    expect(tempDir.isValid(), "temporary directory is available");
    if (!tempDir.isValid()) {
        return 1;
    }

    testJsonMapping();
    testRepository(tempDir.path());
    testFilter();
    testBoard(tempDir.path());

    if (failures == 0) {
        std::printf("All domain tests passed.\n");
        return 0;
    }
    std::printf("%d domain test(s) failed.\n", failures);
    return 1;
}
