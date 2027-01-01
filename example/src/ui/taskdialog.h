#ifndef QT_TODO_APP_TASKDIALOG_H
#define QT_TODO_APP_TASKDIALOG_H

#include <QDialog>

#include "task.h"

class QComboBox;
class QDateEdit;
class QLabel;
class QLineEdit;
class QTextEdit;

class TaskDialog : public QDialog
{
    Q_OBJECT

public:
    explicit TaskDialog(Status initialStatus, QWidget *parent = nullptr);

    [[nodiscard]] Task task() const;

private:
    void submit();

    QLineEdit *titleInput_{nullptr};
    QTextEdit *descriptionInput_{nullptr};
    QLineEdit *categoryInput_{nullptr};
    QDateEdit *dueDateInput_{nullptr};
    QComboBox *priorityInput_{nullptr};
    QComboBox *statusInput_{nullptr};
    QLabel *errorLabel_{nullptr};
};

#endif  // QT_TODO_APP_TASKDIALOG_H
