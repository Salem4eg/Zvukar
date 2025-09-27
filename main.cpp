#include "MainWindow.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return app.exec();
}

// прибираю код, що додав, бо виявляється, що мої зміни не потрібні, бо все й так добре працювало