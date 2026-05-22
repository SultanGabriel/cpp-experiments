// sx-world-sphere.cpp : Defines the entry point for the application.
//

#include "sx-world-sphere.h"
#include "window_main.h"

#include <QApplication>

using namespace std;

int main(int argc, char* argv[]) {
    QApplication a(argc, argv);

    MainWindow w;
    w.resize(1400, 800);
    w.show();

    return a.exec();
}
