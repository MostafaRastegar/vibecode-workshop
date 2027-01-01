#include <QApplication>
#include <QFont>
#include <QFontDatabase>

#include "json_task_repository.h"
#include "mainwindow.h"
#include "style.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("QtTodoApp"));
    QApplication::setApplicationVersion(QStringLiteral("0.3.0"));
    QApplication::setOrganizationName(QStringLiteral("VibecodeWorkshop"));

    const QStringList families = QFontDatabase::families();
    const QString fontFamily = families.contains(QStringLiteral("Vazirmatn"))
        ? QStringLiteral("Vazirmatn")
        : QStringLiteral("Noto Sans Arabic");
    if (families.contains(fontFamily)) {
        QFont font(fontFamily);
        font.setPointSize(10);
        QApplication::setFont(font);
    }

    app.setStyleSheet(appStyleSheet());

    JsonTaskRepository repository;
    MainWindow window(repository);
    window.show();
    return QApplication::exec();
}
