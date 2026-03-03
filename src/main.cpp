#include <QApplication>
#include <QMainWindow>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // 设置应用程序信息
    QApplication::setApplicationName("USB Protocol Analyzer");
    QApplication::setApplicationVersion("1.0.0");
    QApplication::setOrganizationName("YourCompany");
    
    MainWindow window;
    window.show();
    
    return app.exec();
}