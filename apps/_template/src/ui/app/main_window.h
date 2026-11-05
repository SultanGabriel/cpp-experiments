#pragma once

#include <QMainWindow>

class AppHomeScreen;

class AppMainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit AppMainWindow(QWidget* parent = nullptr);

private:
    AppHomeScreen* m_homeScreen = nullptr;
};
