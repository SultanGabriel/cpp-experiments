#pragma once

#include <QMainWindow>

class QStackedWidget;
class MainMenuScreen;
class SaveCreationFlow;

class GameWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit GameWindow(QWidget* parent = nullptr);

private:
    void showMainMenu();
    void showNewSaveFlow();

    QStackedWidget* m_stack = nullptr;
    MainMenuScreen* m_mainMenu = nullptr;
    SaveCreationFlow* m_saveCreation = nullptr;
};
