#include "window_main.h"

#include "ui/app/main_menu_screen.h"
#include "ui/screens/debug/debug_screen.h"
#include "ui/screens/start/start_screen.h"
#include "ui/screens/templates/templates_screen.h"

#include <QAction>
#include <QStackedWidget>
#include <QStatusBar>
#include <QToolBar>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("SX World Sphere");
    setObjectName("mainWindow");

    setStyleSheet(R"(
        QWidget#mainWindow {
            background: #101419;
        }

        QLabel#pageEyebrow, QLabel#cardEyebrow {
            color: #70b8ff;
            font-size: 11px;
            font-weight: 700;
        }

        QLabel#pageTitle {
            color: #f2f5f8;
            font-size: 28px;
            font-weight: 700;
        }

        QLabel#pageSubtitle, QLabel#mutedText, QLabel#cardDescription {
            color: #a9b4c0;
            font-size: 13px;
        }

        QLabel#cardTitle, QLabel#sectionTitle {
            color: #f2f5f8;
            font-size: 17px;
            font-weight: 700;
        }

        QLabel#templateHeroTitle {
            color: #f2f5f8;
            font-size: 22px;
            font-weight: 700;
        }

        QLabel#templateStatValue {
            color: #8ed0ff;
            font-size: 20px;
            font-weight: 700;
        }

        QLabel#templateNumber {
            color: #70b8ff;
            background: #1d3549;
            border: 1px solid #315b78;
            border-radius: 17px;
            font-size: 12px;
            font-weight: 700;
        }

        QLabel#templateRowMeta {
            color: #70b8ff;
            font-size: 11px;
            font-weight: 700;
        }

        QFrame#templateHero {
            background: #172431;
            border: 1px solid #31536d;
            border-radius: 12px;
        }

        QFrame#templateStat {
            background: #1b2d3c;
            border: 1px solid #2b4b62;
            border-radius: 7px;
            min-width: 136px;
        }

        QFrame#templateListRow {
            background: #171d24;
            border: 1px solid #2a3541;
            border-radius: 9px;
        }

        QFrame#templateListRow:hover {
            background: #1b2530;
            border: 1px solid #4f9ddd;
        }

        QScrollArea#templateScroll {
            background: transparent;
            border: 0;
        }

        QPushButton#templateOpenAction {
            background: #1c252e;
            color: #d4dde6;
            border: 1px solid #3b4a58;
            border-radius: 5px;
            padding: 7px 16px;
        }

        QPushButton#templateOpenAction:hover {
            background: #2f83c9;
            color: #ffffff;
            border: 1px solid #4d9dde;
        }

        QFrame#wizardShell {
            background: #121922;
            border: 1px solid #2a3541;
            border-radius: 10px;
        }

        QFrame#wizardRail {
            background: #151b21;
            border-right: 1px solid #2a3541;
        }

        QPushButton#wizardStepButton {
            text-align: left;
            background: transparent;
            color: #a9b4c0;
            border: 1px solid transparent;
            border-radius: 6px;
            padding: 9px 10px;
        }

        QPushButton#wizardStepButton:hover {
            background: #1c2b38;
            color: #e7f0f7;
        }

        QPushButton#wizardStepButton:checked {
            background: #245a83;
            color: #ffffff;
            border: 1px solid #4f9ddd;
        }

        QLabel#wizardNote {
            background: #1b2530;
            color: #a9b4c0;
            border: 1px solid #2a3541;
            border-radius: 6px;
            padding: 10px;
        }

        QFrame#wizardFooter {
            border-top: 1px solid #2a3541;
        }

        QLabel#wizardPreviewText {
            color: #d4e1eb;
            font-size: 13px;
        }

        QLabel#wizardStatus {
            color: #8ed0ff;
            font-size: 13px;
            font-weight: 600;
        }

        QPlainTextEdit#worldBuilderLog {
            background: #11171d;
            border: 1px solid #2a3541;
            color: #a9c6d9;
            font-family: Consolas, monospace;
            padding: 8px;
        }

        QTabWidget#worldBuilderTabs::pane {
            border: 1px solid #2a3541;
            border-radius: 8px;
            padding: 10px;
        }

        QTabWidget#worldBuilderTabs QTabBar::tab {
            padding: 8px 13px;
        }

        QLabel#metricValue {
            color: #8ed0ff;
            font-size: 24px;
            font-weight: 700;
        }

        QFrame#navigationCard, QFrame#examplePanel, QFrame#emptyState {
            background: #171d24;
            border: 1px solid #2a3541;
            border-radius: 10px;
        }

        QFrame#navigationCard:hover {
            border: 1px solid #4f9ddd;
            background: #1b2530;
        }

        QPushButton#primaryButton, QPushButton#cardAction {
            background: #2f83c9;
            color: #ffffff;
            border: 1px solid #4d9dde;
            border-radius: 5px;
            padding: 7px 13px;
        }

        QPushButton#primaryButton:hover, QPushButton#cardAction:hover {
            background: #3e9be5;
        }

        QPushButton#secondaryButton {
            background: #1c252e;
            color: #d4dde6;
            border: 1px solid #3b4a58;
            border-radius: 5px;
            padding: 7px 13px;
        }

        QPushButton#secondaryButton:hover {
            background: #273542;
        }

        QListWidget#templateList {
            background: #151b21;
            border: 1px solid #2a3541;
            border-radius: 8px;
            padding: 6px;
        }

        QListWidget#templateList::item {
            padding: 10px 8px;
            border-radius: 5px;
        }

        QListWidget#templateList::item:selected {
            background: #245a83;
            color: #ffffff;
        }

        QTableWidget#exampleTable, QTableView#exampleTable, QTreeWidget {
            border: 1px solid #2a3541;
            gridline-color: #29343f;
        }

        QFrame#timelineRow {
            background: #171d24;
            border-bottom: 1px solid #29343f;
            padding: 3px;
        }

        QToolBar#navigationBar {
            background: #151b21;
            border: 0;
            border-bottom: 1px solid #2a3541;
            spacing: 5px;
            padding: 4px 8px;
        }

        QToolBar#navigationBar QToolButton {
            color: #c9d5df;
            padding: 6px 10px;
            border-radius: 4px;
        }

        QToolBar#navigationBar QToolButton:hover {
            background: #273542;
        }
    )");

    m_screenStack = new QStackedWidget(this);
    m_screenStack->setObjectName("screenStack");
    setCentralWidget(m_screenStack);

    m_menuScreen = new MainMenuScreen(this);
    m_startScreen = new StartScreen(this);
    m_templatesScreen = new TemplatesScreen(this);
    m_debugScreen = new DebugScreen(this, this);

    m_screenStack->addWidget(m_menuScreen);
    m_screenStack->addWidget(m_startScreen);
    m_screenStack->addWidget(m_templatesScreen);
    m_screenStack->addWidget(m_debugScreen);

    connect(m_menuScreen, &MainMenuScreen::startRequested,
            this, &MainWindow::showStartScreen);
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

MainWindow::~MainWindow() = default;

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
