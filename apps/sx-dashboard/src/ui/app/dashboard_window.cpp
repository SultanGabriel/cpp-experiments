#include "dashboard_window.h"

#include "ui/screens/dashboard_home_screen.h"

DashboardWindow::DashboardWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setObjectName(QStringLiteral("dashboardWindow"));
    setWindowTitle(QStringLiteral("SX Dashboard"));

    m_homeScreen = new DashboardHomeScreen(this);
    setCentralWidget(m_homeScreen);
}
