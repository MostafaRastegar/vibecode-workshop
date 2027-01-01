#ifndef QT_TODO_APP_TOAST_H
#define QT_TODO_APP_TOAST_H

#include <QFrame>

class QLabel;
class QPushButton;
class QTimer;

class Toast : public QFrame
{
    Q_OBJECT

public:
    explicit Toast(QWidget *parent = nullptr);

    void showMessage(const QString &message, bool undoAvailable);
    void hideToast();
    void reposition();

signals:
    void undoRequested();
    void dismissed();

private:
    QLabel *label_{nullptr};
    QPushButton *undoButton_{nullptr};
    QTimer *timer_{nullptr};
};

#endif  // QT_TODO_APP_TOAST_H
