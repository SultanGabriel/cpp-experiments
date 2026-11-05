#pragma once

#include <memory>
#include <QMainWindow>

class QStackedWidget;
class DashboardScreen;
class MainMenuScreen;
class SaveCreationFlow;
class SaveSession;

class GameWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit GameWindow(QWidget* parent = nullptr);
    ~GameWindow() override;

private:
    void showMainMenu();
    void showNewSaveFlow();
    void showDashboard(const QString& savePath);

    QStackedWidget* m_stack = nullptr;
    MainMenuScreen* m_mainMenu = nullptr;
    SaveCreationFlow* m_saveCreation = nullptr;
    DashboardScreen* m_dashboard = nullptr;
    std::unique_ptr<SaveSession> m_saveSession;
};
