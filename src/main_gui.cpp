#include <QApplication>
#include "MainWindow.h"
#include "Logger.h"

int main(int argc, char *argv[]) {
    Logger::getInstance().info("GUI", "Starting Qt Application...");
    
    QApplication app(argc, argv);
    
    MainWindow w;
    w.show();
    
    return app.exec();
}
