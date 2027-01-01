#include "mainwindow.h"

#include <algorithm>

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QResizeEvent>
#include <QShortcut>
#include <QVBoxLayout>

#include "boardwidget.h"
#include "sidebar.h"
#include "task_presentation.h"
#include "taskdialog.h"
#include "toast.h"

namespace {

constexpr int allPrioritiesValue = -1;

}  // namespace

MainWindow::MainWindow(TaskRepository &repository, QWidget *parent)
    : QMainWindow(parent)
    , board_(repository)
{
    setWindowTitle(QStringLiteral("Trellite — مدیریت وظایف"));
    resize(1400, 880);
    setMinimumSize(1120, 700);
    setLayoutDirection(Qt::RightToLeft);

    setupUi();
    setupShortcuts();
    board_.load();
    renderBoard();
}

void MainWindow::setupUi()
{
    auto *central = new QWidget(this);
    auto *rootLayout = new QHBoxLayout(central);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    sidebar_ = new Sidebar(central);
    connect(sidebar_, &Sidebar::viewSelected, this, [this](BoardView view) {
        view_ = view;
        sidebar_->setActiveView(view);
        renderBoard();
    });
    connect(sidebar_, &Sidebar::newTaskRequested, this, &MainWindow::openNewTaskDialog);
    rootLayout->addWidget(sidebar_, 0);

    auto *mainArea = new QWidget(central);
    mainArea->setObjectName(QStringLiteral("MainArea"));
    auto *mainLayout = new QVBoxLayout(mainArea);
    mainLayout->setContentsMargins(28, 24, 28, 24);
    mainLayout->setSpacing(16);
    mainLayout->addWidget(createHeader(mainArea));
    mainLayout->addWidget(createFilterBar(mainArea));

    boardWidget_ = new BoardWidget(mainArea);
    connect(boardWidget_, &BoardWidget::toggleDoneRequested, this, &MainWindow::handleToggleDone);
    connect(boardWidget_, &BoardWidget::moveRequested, this, &MainWindow::handleMoveRequested);
    connect(boardWidget_, &BoardWidget::deleteRequested, this, &MainWindow::handleDeleteRequested);
    connect(boardWidget_, &BoardWidget::taskDropped, this, &MainWindow::handleTaskDropped);
    connect(boardWidget_, &BoardWidget::addCardRequested, this, &MainWindow::openNewTaskDialogForStatus);
    mainLayout->addWidget(boardWidget_, 1);
    rootLayout->addWidget(mainArea, 1);

    setCentralWidget(central);
    toast_ = new Toast(central);
    connect(toast_, &Toast::undoRequested, this, &MainWindow::undoDelete);
    connect(toast_, &Toast::dismissed, this, [this] {
        hasUndo_ = false;
    });
}

QWidget *MainWindow::createHeader(QWidget *parent)
{
    auto *header = new QWidget(parent);
    auto *layout = new QHBoxLayout(header);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto *titleBlock = new QVBoxLayout();
    titleBlock->setSpacing(2);
    auto *title = new QLabel(QStringLiteral("برنامه کارها 🚀"), header);
    title->setObjectName(QStringLiteral("PageTitle"));
    subtitleLabel_ = new QLabel(header);
    subtitleLabel_->setObjectName(QStringLiteral("PageSubtitle"));
    titleBlock->addWidget(title);
    titleBlock->addWidget(subtitleLabel_);
    layout->addLayout(titleBlock);
    layout->addStretch();

    auto *addButton = new QPushButton(QStringLiteral("＋  وظیفه جدید"), header);
    addButton->setObjectName(QStringLiteral("PrimaryButton"));
    addButton->setCursor(Qt::PointingHandCursor);
    connect(addButton, &QPushButton::clicked, this, &MainWindow::openNewTaskDialog);
    layout->addWidget(addButton);
    return header;
}

QWidget *MainWindow::createFilterBar(QWidget *parent)
{
    auto *bar = new QWidget(parent);
    auto *layout = new QHBoxLayout(bar);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    searchInput_ = new QLineEdit(bar);
    searchInput_->setObjectName(QStringLiteral("SearchInput"));
    searchInput_->setPlaceholderText(QStringLiteral("🔍  جستجو در کارت‌ها..."));
    searchInput_->setClearButtonEnabled(true);
    searchInput_->setMinimumWidth(320);
    searchInput_->setMaximumWidth(420);
    connect(searchInput_, &QLineEdit::textChanged, this, [this] {
        renderBoard();
    });

    priorityFilter_ = new QComboBox(bar);
    priorityFilter_->setObjectName(QStringLiteral("FilterCombo"));
    priorityFilter_->addItem(QStringLiteral("همه اولویت‌ها"), allPrioritiesValue);
    for (Priority priority : {Priority::high, Priority::medium, Priority::low}) {
        priorityFilter_->addItem(taskpresentation::priorityName(priority), static_cast<int>(priority));
    }
    priorityFilter_->setCursor(Qt::PointingHandCursor);
    connect(priorityFilter_, &QComboBox::currentIndexChanged, this, [this] {
        renderBoard();
    });

    layout->addWidget(searchInput_);
    layout->addWidget(priorityFilter_);
    layout->addStretch();
    return bar;
}

void MainWindow::setupShortcuts()
{
    auto *newShortcut = new QShortcut(QKeySequence(QStringLiteral("Ctrl+N")), this);
    connect(newShortcut, &QShortcut::activated, this, &MainWindow::openNewTaskDialog);

    auto *findShortcut = new QShortcut(QKeySequence::Find, this);
    connect(findShortcut, &QShortcut::activated, this, [this] {
        searchInput_->setFocus();
        searchInput_->selectAll();
    });

    auto *saveShortcut = new QShortcut(QKeySequence::Save, this);
    connect(saveShortcut, &QShortcut::activated, this, [this] {
        board_.save();
    });
}

TaskFilter MainWindow::currentFilter() const
{
    TaskFilter filter;
    filter.view = view_;
    filter.query = searchInput_ ? searchInput_->text() : QString();
    const int priorityValue = priorityFilter_ ? priorityFilter_->currentData().toInt() : allPrioritiesValue;
    if (priorityValue >= 0) {
        filter.priority = static_cast<Priority>(priorityValue);
    }
    return filter;
}

void MainWindow::renderBoard(int animateIndex)
{
    boardWidget_->render(board_.tasks(), currentFilter(), animateIndex);
    updateSummary();
}

void MainWindow::updateSummary()
{
    sidebar_->setCounts(board_.statusCounts());
    subtitleLabel_->setText(
        QStringLiteral("%1 کارت • %2 لیست • ذخیره محلی")
            .arg(taskpresentation::numberText(static_cast<int>(board_.tasks().size())),
                 taskpresentation::numberText(statusCount)));
}

void MainWindow::openNewTaskDialog()
{
    openNewTaskDialogForStatus(Status::todo);
}

void MainWindow::openNewTaskDialogForStatus(Status status)
{
    TaskDialog dialog(status, this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    board_.addTask(dialog.task());
    renderBoard();
}

void MainWindow::handleToggleDone(int index)
{
    board_.toggleDone(index);
    renderBoard();
}

void MainWindow::handleMoveRequested(int index, Status status)
{
    board_.setStatus(index, status);
    renderBoard(index);
}

void MainWindow::handleTaskDropped(int sourceIndex, int targetStatus, int insertPosition)
{
    const MoveResult result = board_.moveTask(
        sourceIndex,
        static_cast<Status>(targetStatus),
        insertPosition,
        currentFilter());
    if (result.moved) {
        renderBoard(result.newIndex);
    }
}

void MainWindow::handleDeleteRequested(int index)
{
    Task removed;
    if (!board_.removeTask(index, &removed)) {
        return;
    }
    lastDeleted_ = removed;
    lastDeletedIndex_ = index;
    hasUndo_ = true;
    renderBoard();
    toast_->showMessage(QStringLiteral("🗑 «%1» حذف شد").arg(removed.title), true);
}

void MainWindow::undoDelete()
{
    if (!hasUndo_) {
        return;
    }
    const int position = std::clamp(lastDeletedIndex_, 0, static_cast<int>(board_.tasks().size()));
    board_.insertTask(position, lastDeleted_);
    hasUndo_ = false;
    toast_->hideToast();
    renderBoard(position);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    if (toast_) {
        toast_->reposition();
    }
}
