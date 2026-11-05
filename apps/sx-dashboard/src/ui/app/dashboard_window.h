#pragma once

#include <QMainWindow>

class DashboardHomeScreen;

class DashboardWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit DashboardWindow(QWidget* parent = nullptr);

private:
    DashboardHomeScreen* m_homeScreen = nullptr;
};
