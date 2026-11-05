#include "game_window.h"

#include "ui/screens/main_menu_screen.h"
#include "ui/screens/dashboard/dashboard_screen.h"
#include "ui/screens/save_creation/save_creation_flow.h"
#include "save/save_session.h"
#include "world/world_database.h"

#include <QMessageBox>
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
    m_dashboard = new DashboardScreen(this);

    m_stack->addWidget(m_mainMenu);
    m_stack->addWidget(m_saveCreation);
    m_stack->addWidget(m_dashboard);

    connect(m_mainMenu, &MainMenuScreen::newGameRequested,
            this, &GameWindow::showNewSaveFlow);
    connect(m_saveCreation, &SaveCreationFlow::cancelled,
            this, &GameWindow::showMainMenu);
    connect(m_saveCreation, &SaveCreationFlow::saveCreated,
            this, &GameWindow::showDashboard);
    connect(m_mainMenu, &MainMenuScreen::loadSaveRequested,
            this, &GameWindow::showDashboard);
    connect(m_dashboard, &DashboardScreen::exitRequested,
            this, &GameWindow::showMainMenu);

    showMainMenu();
}

GameWindow::~GameWindow() = default;

void GameWindow::showMainMenu()
{
    m_mainMenu->refreshSaves();
    m_stack->setCurrentWidget(m_mainMenu);
}

void GameWindow::showNewSaveFlow()
{
    m_saveCreation->reset();
    m_stack->setCurrentWidget(m_saveCreation);
}

void GameWindow::showDashboard(const QString& savePath)
{
    auto session = std::make_unique<SaveSession>();
    QString error;
    if (!session->open(savePath, WorldDatabase::defaultPath(), &error)) {
        QMessageBox::critical(this, "Could not load save", error);
        showMainMenu();
        return;
    }

    m_dashboard->setSaveSummary(session->summary());
    m_saveSession = std::move(session);
    m_stack->setCurrentWidget(m_dashboard);
}
