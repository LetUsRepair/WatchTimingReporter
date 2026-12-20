#include "MainWindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Positional Timing Reporter");
    app.setApplicationVersion(APP_VERSION);

    MainWindow window;
    window.show();

    return app.exec();
}
