#include "main_menu_screen.h"

#include "ui/components/navigation_card.h"

#include <QGridLayout>
#include <QLabel>
#include <QVBoxLayout>

MainMenuScreen::MainMenuScreen(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("mainMenuScreen");

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(64, 52, 64, 52);
    root->setSpacing(12);

    auto* eyebrow = new QLabel("SX WORLD SPHERE", this);
    eyebrow->setObjectName("pageEyebrow");

    auto* title = new QLabel("Choose your workspace", this);
    title->setObjectName("pageTitle");

    auto* subtitle = new QLabel(
        "A calm starting point for the application, UI experiments, and rendering tools.",
        this);
    subtitle->setObjectName("pageSubtitle");
    subtitle->setWordWrap(true);

    auto* cards = new QGridLayout();
    cards->setContentsMargins(0, 28, 0, 0);
    cards->setHorizontalSpacing(16);
    cards->setVerticalSpacing(16);

    auto* startCard = new NavigationCard(
        "01 / application",
        "Start",
        "Open the clean application workspace. This is where the normal user experience will grow.",
        "Open Start",
        this);

    auto* templatesCard = new NavigationCard(
        "03 / reference",
        "Templates & examples",
        "Explore layouts for data, panels, workflows, dashboards, and future application screens.",
        "Browse templates",
        this);

    auto* debugCard = new NavigationCard(
        "04 / development",
        "Debug workspace",
        "Open the existing globe, renderer controls, database overlays, search, and flight-plan tools.",
        "Open debug",
        this);

    auto* worldBuilderCard = new NavigationCard(
        "02 / authoring",
        "World Builder",
        "Create and curate the canonical world database from Little Navmap data and game-owned definitions.",
        "Open world builder",
        this);

    cards->addWidget(startCard, 0, 0);
    cards->addWidget(worldBuilderCard, 0, 1);
    cards->addWidget(templatesCard, 1, 0);
    cards->addWidget(debugCard, 1, 1);

    root->addWidget(eyebrow);
    root->addWidget(title);
    root->addWidget(subtitle);
    root->addLayout(cards);
    root->addStretch();

    connect(startCard, &NavigationCard::activated,
            this, &MainMenuScreen::startRequested);
    connect(worldBuilderCard, &NavigationCard::activated,
            this, &MainMenuScreen::worldBuilderRequested);
    connect(templatesCard, &NavigationCard::activated,
            this, &MainMenuScreen::templatesRequested);
    connect(debugCard, &NavigationCard::activated,
            this, &MainMenuScreen::debugRequested);
}
