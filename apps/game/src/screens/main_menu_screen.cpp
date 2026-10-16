#include "main_menu_screen.h"

#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

MainMenuScreen::MainMenuScreen(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("gameMainMenu");

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(36, 32, 36, 32);
    root->setSpacing(12);

    auto* eyebrow = new QLabel("SX WORLD SPHERE", this);
    eyebrow->setObjectName("gameEyebrow");

    auto* title = new QLabel("Build your operation.", this);
    title->setObjectName("gameHeroTitle");

    auto* subtitle = new QLabel(
        "Create a pilot, establish a company, and choose where your story begins.", this);
    subtitle->setObjectName("gameHeroSubtitle");
    subtitle->setWordWrap(true);

    root->addWidget(eyebrow);
    root->addWidget(title);
    root->addWidget(subtitle);
    root->addSpacing(24);

    auto* menuPanel = new QFrame(this);
    menuPanel->setObjectName("gameMenuPanel");
    menuPanel->setMaximumWidth(460);
    auto* menuLayout = new QVBoxLayout(menuPanel);
    menuLayout->setContentsMargins(18, 18, 18, 18);
    menuLayout->setSpacing(8);

    auto* sectionTitle = new QLabel("Campaign", menuPanel);
    sectionTitle->setObjectName("sectionTitle");
    menuLayout->addWidget(sectionTitle);

    auto* newGame = new QPushButton("New game", menuPanel);
    newGame->setObjectName("primaryButton");
    newGame->setMinimumHeight(42);
    newGame->setCursor(Qt::PointingHandCursor);

    auto* continueGame = new QPushButton("Continue", menuPanel);
    continueGame->setEnabled(false);
    continueGame->setMinimumHeight(36);
    continueGame->setToolTip("Save loading will be connected after the save database layer is added.");

    auto* loadGame = new QPushButton("Load save", menuPanel);
    loadGame->setEnabled(false);
    loadGame->setMinimumHeight(36);
    loadGame->setToolTip("Save loading will be connected after the save database layer is added.");

    menuLayout->addWidget(newGame);
    menuLayout->addWidget(continueGame);
    menuLayout->addWidget(loadGame);
    menuLayout->addStretch();

    root->addWidget(menuPanel, 0, Qt::AlignLeft);
    root->addStretch();

    auto* footer = new QLabel("Prototype shell · save creation is currently in-memory", this);
    footer->setObjectName("mutedText");
    root->addWidget(footer);

    connect(newGame, &QPushButton::clicked,
            this, &MainMenuScreen::newGameRequested);
}
