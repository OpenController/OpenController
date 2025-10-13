#include <QApplication>
#include "ui/MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    QApplication::setApplicationName("OpenController");
    QApplication::setApplicationVersion("1.0.0");
    QApplication::setOrganizationName("OpenController");
    
    // DO NOT set style - use system default
    // DO NOT set palette - use system default
    
    MainWindow window;
    window.show();
    
    return app.exec();
}