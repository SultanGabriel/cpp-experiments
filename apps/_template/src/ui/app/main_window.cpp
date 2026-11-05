#include "main_window.h"

#include "ui/screens/home_screen.h"

#include <QStatusBar>

AppMainWindow::AppMainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setObjectName(QStringLiteral("mainWindow"));
    setWindowTitle(QStringLiteral("SX App Template"));

    m_homeScreen = new AppHomeScreen(this);
    setCentralWidget(m_homeScreen);
    statusBar()->showMessage(QStringLiteral("Ready"));
}
