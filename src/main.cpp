/**
 * @file main.cpp
 * @brief sclInspector - Industrial 3D metrology software
 */

#include <QApplication>
#include "ui/widgets/MainWindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("sclInspector");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("sclInspector");

    MainWindow window;
    window.show();

    return app.exec();
}
