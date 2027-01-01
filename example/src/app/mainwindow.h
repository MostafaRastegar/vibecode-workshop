#ifndef QT_TODO_APP_MAINWINDOW_H
#define QT_TODO_APP_MAINWINDOW_H

#include <QMainWindow>

#include "task.h"
#include "task_board.h"
#include "task_filter.h"

class BoardWidget;
class QComboBox;
class QLabel;
class QLineEdit;
class QResizeEvent;
class Sidebar;
class Toast;
class TaskRepository;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(TaskRepository &repository, QWidget *parent = nullptr);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void setupUi();
    void setupShortcuts();
    QWidget *createHeader(QWidget *parent);
    QWidget *createFilterBar(QWidget *parent);

    void openNewTaskDialog();
    void openNewTaskDialogForStatus(Status status);
    void renderBoard(int animateIndex = -1);
    void updateSummary();
    [[nodiscard]] TaskFilter currentFilter() const;

    void handleToggleDone(int index);
    void handleMoveRequested(int index, Status status);
    void handleTaskDropped(int sourceIndex, int targetStatus, int insertPosition);
    void handleDeleteRequested(int index);
    void undoDelete();

    TaskBoard board_;
    BoardView view_{BoardView::all};
    bool hasUndo_{false};
    Task lastDeleted_;
    int lastDeletedIndex_{-1};

    Sidebar *sidebar_{nullptr};
    BoardWidget *boardWidget_{nullptr};
    Toast *toast_{nullptr};
    QLabel *subtitleLabel_{nullptr};
    QLineEdit *searchInput_{nullptr};
    QComboBox *priorityFilter_{nullptr};
};

#endif  // QT_TODO_APP_MAINWINDOW_H
