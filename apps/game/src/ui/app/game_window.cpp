#include "game_window.h"

#include "ui/screens/main_menu_screen.h"
#include "ui/screens/save_creation/save_creation_flow.h"

#include <QStackedWidget>

GameWindow::GameWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setObjectName("gameWindow");
    setWindowTitle("SX Unnamed Game Thingy");

    m_stack = new QStackedWidget(this);
    m_stack->setObjectName("gameStack");
    setCentralWidget(m_stack);

    m_mainMenu = new MainMenuScreen(this);
    m_saveCreation = new SaveCreationFlow(this);

    m_stack->addWidget(m_mainMenu);
    m_stack->addWidget(m_saveCreation);

    connect(m_mainMenu, &MainMenuScreen::newGameRequested,
            this, &GameWindow::showNewSaveFlow);
    connect(m_saveCreation, &SaveCreationFlow::cancelled,
            this, &GameWindow::showMainMenu);
    connect(m_saveCreation, &SaveCreationFlow::saveCreated,
            this, &GameWindow::showMainMenu);

    showMainMenu();
}

void GameWindow::showMainMenu()
{
    m_stack->setCurrentWidget(m_mainMenu);
}

void GameWindow::showNewSaveFlow()
{
    m_saveCreation->reset();
    m_stack->setCurrentWidget(m_saveCreation);
}
