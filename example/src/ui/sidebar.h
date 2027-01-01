#ifndef QT_TODO_APP_SIDEBAR_H
#define QT_TODO_APP_SIDEBAR_H

#include <array>

#include <QFrame>

#include "task.h"
#include "task_filter.h"

class QLabel;
class QPushButton;

class Sidebar : public QFrame
{
    Q_OBJECT

public:
    explicit Sidebar(QWidget *parent = nullptr);

    void setCounts(const std::array<int, statusCount> &counts);
    void setActiveView(BoardView view);

signals:
    void viewSelected(BoardView view);
    void newTaskRequested();

private:
    [[nodiscard]] QPushButton *createNavButton(const QString &text, BoardView view, bool checked);
    [[nodiscard]] QWidget *createListsSection();
    [[nodiscard]] QWidget *createTipCard();
    [[nodiscard]] QWidget *createUserRow();

    QPushButton *navAll_{nullptr};
    QPushButton *navToday_{nullptr};
    QPushButton *navDone_{nullptr};
    std::array<QLabel *, statusCount> countLabels_{};
};

#endif  // QT_TODO_APP_SIDEBAR_H
