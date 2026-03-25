#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication application(argc, argv);
    application.setApplicationName(QStringLiteral("AddressBookManagement"));
    application.setOrganizationName(QStringLiteral("Assignment"));

    MainWindow window;
    window.show();

    return application.exec();
}
