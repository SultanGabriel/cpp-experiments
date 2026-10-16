#include "window_main.h"

#include "ui/app/main_menu_screen.h"
#include "ui/app/world_builder/world_builder_screen.h"
#include "ui/screens/debug/debug_screen.h"
#include "ui/screens/start/start_screen.h"
#include "ui/screens/templates/templates_screen.h"

#include <QAction>
#include <QFrame>
#include <QStackedWidget>
#include <QStatusBar>
#include <QSizePolicy>
#include <QToolBar>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("SX World Sphere");
    setObjectName("mainWindow");

    m_screenStack = new QStackedWidget(this);
    m_screenStack->setObjectName("screenStack");
    m_screenStack->setFrameShape(QFrame::NoFrame);
    m_screenStack->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setCentralWidget(m_screenStack);

    m_menuScreen = new MainMenuScreen(this);
    m_startScreen = new StartScreen(this);
    m_worldBuilderScreen = new WorldBuilderPage(nullptr);
    m_templatesScreen = new TemplatesScreen(this);
    m_debugScreen = new DebugScreen(this, this);

    m_screenStack->addWidget(m_menuScreen);
    m_screenStack->addWidget(m_startScreen);
    m_screenStack->addWidget(m_templatesScreen);
    m_screenStack->addWidget(m_debugScreen);

    connect(m_menuScreen, &MainMenuScreen::startRequested,
            this, &MainWindow::showStartScreen);
    connect(m_menuScreen, &MainMenuScreen::worldBuilderRequested,
            this, &MainWindow::showWorldBuilderScreen);
    connect(m_menuScreen, &MainMenuScreen::templatesRequested,
            this, &MainWindow::showTemplatesScreen);
    connect(m_menuScreen, &MainMenuScreen::debugRequested,
            this, &MainWindow::showDebugScreen);

    connect(m_startScreen, &StartScreen::menuRequested,
            this, &MainWindow::showMenuScreen);
    connect(m_startScreen, &StartScreen::templatesRequested,
            this, &MainWindow::showTemplatesScreen);
    connect(m_startScreen, &StartScreen::debugRequested,
            this, &MainWindow::showDebugScreen);

    connect(m_templatesScreen, &TemplatesScreen::menuRequested,
            this, &MainWindow::showMenuScreen);

    setupNavigation();
    showMenuScreen();
}

MainWindow::~MainWindow()
{
    if (m_worldBuilderScreen) {
        m_worldBuilderScreen->close();
        delete m_worldBuilderScreen;
        m_worldBuilderScreen = nullptr;
    }
}

void MainWindow::setupNavigation()
{
    m_navigationBar = addToolBar("Navigation");
    m_navigationBar->setObjectName("navigationBar");
    m_navigationBar->setMovable(false);
    m_navigationBar->setToolButtonStyle(Qt::ToolButtonTextOnly);

    auto* homeAction = m_navigationBar->addAction("Menu");
    auto* startAction = m_navigationBar->addAction("Start");
    auto* templatesAction = m_navigationBar->addAction("Templates");
    auto* debugAction = m_navigationBar->addAction("Debug");

    connect(homeAction, &QAction::triggered,
            this, &MainWindow::showMenuScreen);
    connect(startAction, &QAction::triggered,
            this, &MainWindow::showStartScreen);
    connect(templatesAction, &QAction::triggered,
            this, &MainWindow::showTemplatesScreen);
    connect(debugAction, &QAction::triggered,
            this, &MainWindow::showDebugScreen);
}

void MainWindow::showScreen(QWidget* screen)
{
    m_screenStack->setCurrentWidget(screen);
    m_debugScreen->setDocksVisible(screen == m_debugScreen);
}

void MainWindow::showMenuScreen()
{
    showScreen(m_menuScreen);
    statusBar()->showMessage("Choose a workspace");
}

void MainWindow::showStartScreen()
{
    showScreen(m_startScreen);
    statusBar()->showMessage("Start workspace");
}

void MainWindow::showWorldBuilderScreen()
{
    if (m_worldBuilderScreen->isMinimized()) {
        m_worldBuilderScreen->showNormal();
    } else {
        m_worldBuilderScreen->show();
    }
    m_worldBuilderScreen->raise();
    m_worldBuilderScreen->activateWindow();
    statusBar()->showMessage("World authoring workspace");
}

void MainWindow::showTemplatesScreen()
{
    showScreen(m_templatesScreen);
    statusBar()->showMessage("UI templates and examples");
}

void MainWindow::showDebugScreen()
{
    showScreen(m_debugScreen);
    statusBar()->showMessage("Debug globe workspace");
}
