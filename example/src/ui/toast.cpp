#include "toast.h"

#include <algorithm>

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTimer>

namespace {
constexpr int toastTimeoutMs = 6000;
constexpr int bottomMargin = 28;
}

Toast::Toast(QWidget *parent)
    : QFrame(parent)
{
    setObjectName(QStringLiteral("Toast"));
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(14, 8, 10, 8);
    layout->setSpacing(12);

    label_ = new QLabel(this);
    label_->setObjectName(QStringLiteral("ToastLabel"));
    undoButton_ = new QPushButton(QStringLiteral("بازگردانی"), this);
    undoButton_->setObjectName(QStringLiteral("ToastUndo"));
    undoButton_->setCursor(Qt::PointingHandCursor);
    layout->addWidget(label_);
    layout->addWidget(undoButton_);
    hide();

    timer_ = new QTimer(this);
    timer_->setSingleShot(true);
    connect(timer_, &QTimer::timeout, this, &Toast::hideToast);
    connect(undoButton_, &QPushButton::clicked, this, &Toast::undoRequested);
}

void Toast::showMessage(const QString &message, bool undoAvailable)
{
    label_->setText(message);
    undoButton_->setVisible(undoAvailable);
    adjustSize();
    reposition();
    show();
    raise();
    timer_->start(toastTimeoutMs);
}

void Toast::hideToast()
{
    if (!isVisible()) {
        return;
    }
    hide();
    timer_->stop();
    emit dismissed();
}

void Toast::reposition()
{
    QWidget *parent = parentWidget();
    if (!parent) {
        return;
    }
    adjustSize();
    const int x = (parent->width() - width()) / 2;
    const int y = parent->height() - height() - bottomMargin;
    move(std::max(0, x), std::max(0, y));
}
