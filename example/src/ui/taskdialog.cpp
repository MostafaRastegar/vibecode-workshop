#include "taskdialog.h"

#include <QComboBox>
#include <QDateEdit>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>

#include "task_presentation.h"

TaskDialog::TaskDialog(Status initialStatus, QWidget *parent)
    : QDialog(parent)
{
    setObjectName(QStringLiteral("TaskDialog"));
    setWindowTitle(QStringLiteral("وظیفه جدید"));
    setModal(true);
    setFixedWidth(460);
    setLayoutDirection(Qt::RightToLeft);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(24, 22, 24, 22);
    root->setSpacing(12);

    auto *titleLabel = new QLabel(QStringLiteral("وظیفه جدید"), this);
    titleLabel->setObjectName(QStringLiteral("DialogTitle"));
    root->addWidget(titleLabel);

    auto *form = new QFormLayout();
    form->setHorizontalSpacing(12);
    form->setVerticalSpacing(10);
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);

    auto makeLabel = [this](const QString &text) {
        auto *label = new QLabel(text, this);
        label->setObjectName(QStringLiteral("FieldLabel"));
        return label;
    };

    titleInput_ = new QLineEdit(this);
    titleInput_->setObjectName(QStringLiteral("DialogInput"));
    titleInput_->setPlaceholderText(QStringLiteral("عنوان وظیفه..."));

    descriptionInput_ = new QTextEdit(this);
    descriptionInput_->setObjectName(QStringLiteral("DialogInput"));
    descriptionInput_->setPlaceholderText(QStringLiteral("توضیحات (اختیاری)"));
    descriptionInput_->setFixedHeight(74);

    categoryInput_ = new QLineEdit(this);
    categoryInput_->setObjectName(QStringLiteral("DialogInput"));
    categoryInput_->setPlaceholderText(QStringLiteral("مثلاً طراحی، برنامه‌نویسی، عملیات"));

    dueDateInput_ = new QDateEdit(QDate::currentDate(), this);
    dueDateInput_->setObjectName(QStringLiteral("DialogInput"));
    dueDateInput_->setCalendarPopup(true);
    dueDateInput_->setDisplayFormat(QStringLiteral("yyyy/MM/dd"));
    dueDateInput_->setMinimumDate(QDate(2000, 1, 1));

    priorityInput_ = new QComboBox(this);
    priorityInput_->setObjectName(QStringLiteral("DialogInput"));
    for (Priority priority : {Priority::high, Priority::medium, Priority::low}) {
        priorityInput_->addItem(taskpresentation::priorityName(priority), static_cast<int>(priority));
    }
    priorityInput_->setCurrentIndex(priorityInput_->findData(static_cast<int>(Priority::medium)));

    statusInput_ = new QComboBox(this);
    statusInput_->setObjectName(QStringLiteral("DialogInput"));
    for (Status status : {Status::todo, Status::doing, Status::done}) {
        statusInput_->addItem(taskpresentation::statusName(status), static_cast<int>(status));
    }
    statusInput_->setCurrentIndex(statusInput_->findData(static_cast<int>(initialStatus)));

    form->addRow(makeLabel(QStringLiteral("عنوان")), titleInput_);
    form->addRow(makeLabel(QStringLiteral("توضیحات")), descriptionInput_);
    form->addRow(makeLabel(QStringLiteral("دسته")), categoryInput_);
    form->addRow(makeLabel(QStringLiteral("سررسید")), dueDateInput_);
    form->addRow(makeLabel(QStringLiteral("اولویت")), priorityInput_);
    form->addRow(makeLabel(QStringLiteral("وضعیت")), statusInput_);
    root->addLayout(form);

    errorLabel_ = new QLabel(QStringLiteral("عنوان وظیفه را وارد کنید."), this);
    errorLabel_->setObjectName(QStringLiteral("ErrorLabel"));
    errorLabel_->hide();
    root->addWidget(errorLabel_);

    auto *buttons = new QHBoxLayout();
    buttons->setSpacing(8);
    buttons->addStretch();
    auto *cancelButton = new QPushButton(QStringLiteral("انصراف"), this);
    cancelButton->setObjectName(QStringLiteral("DialogCancel"));
    cancelButton->setCursor(Qt::PointingHandCursor);
    auto *addButton = new QPushButton(QStringLiteral("افزودن وظیفه"), this);
    addButton->setObjectName(QStringLiteral("DialogPrimary"));
    addButton->setCursor(Qt::PointingHandCursor);
    addButton->setDefault(true);
    buttons->addWidget(cancelButton);
    buttons->addWidget(addButton);
    root->addLayout(buttons);

    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(addButton, &QPushButton::clicked, this, &TaskDialog::submit);
    connect(titleInput_, &QLineEdit::returnPressed, this, &TaskDialog::submit);
    connect(titleInput_, &QLineEdit::textChanged, this, [this] {
        errorLabel_->hide();
    });
}

void TaskDialog::submit()
{
    if (titleInput_->text().trimmed().isEmpty()) {
        errorLabel_->show();
        titleInput_->setFocus();
        return;
    }
    accept();
}

Task TaskDialog::task() const
{
    Task task;
    task.title = titleInput_->text().trimmed();
    task.description = descriptionInput_->toPlainText().trimmed();
    task.category = categoryInput_->text().trimmed();
    task.dueDate = dueDateInput_->date();
    task.priority = static_cast<Priority>(priorityInput_->currentData().toInt());
    task.status = static_cast<Status>(statusInput_->currentData().toInt());
    return task;
}
