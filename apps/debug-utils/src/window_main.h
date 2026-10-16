#pragma once

#include <QMainWindow>

class QStackedWidget;
class QToolBar;
class MainMenuScreen;
class StartScreen;
class TemplatesScreen;
class WorldBuilderPage;
class DebugScreen;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void showMenuScreen();
    void showStartScreen();
    void showWorldBuilderScreen();
    void showTemplatesScreen();
    void showDebugScreen();

private:
    void setupNavigation();
    void showScreen(QWidget* screen);

private:
    QStackedWidget* m_screenStack = nullptr;
    QToolBar* m_navigationBar = nullptr;

    MainMenuScreen* m_menuScreen = nullptr;
    StartScreen* m_startScreen = nullptr;
    WorldBuilderPage* m_worldBuilderScreen = nullptr;
    TemplatesScreen* m_templatesScreen = nullptr;
    DebugScreen* m_debugScreen = nullptr;
};
