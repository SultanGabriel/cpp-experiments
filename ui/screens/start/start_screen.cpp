#include "start_screen.h"

#include "../../components/navigation_card.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

StartScreen::StartScreen(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("startScreen");

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(52, 42, 52, 42);
    root->setSpacing(12);

    auto* header = new QHBoxLayout();
    auto* titleBlock = new QVBoxLayout();
    titleBlock->setSpacing(4);

    auto* eyebrow = new QLabel("START / APPLICATION", this);
    eyebrow->setObjectName("pageEyebrow");

    auto* title = new QLabel("Your workspace starts here", this);
    title->setObjectName("pageTitle");

    auto* subtitle = new QLabel(
        "This intentionally quiet screen is the future home for the normal SX World Sphere workflow.",
        this);
    subtitle->setObjectName("pageSubtitle");
    subtitle->setWordWrap(true);

    auto* menuButton = new QPushButton("Back to menu", this);
    menuButton->setObjectName("secondaryButton");
    menuButton->setCursor(Qt::PointingHandCursor);

    titleBlock->addWidget(eyebrow);
    titleBlock->addWidget(title);
    titleBlock->addWidget(subtitle);
    header->addLayout(titleBlock, 1);
    header->addWidget(menuButton, 0, Qt::AlignTop);

    auto* emptyState = new QFrame(this);
    emptyState->setObjectName("emptyState");
    auto* emptyLayout = new QVBoxLayout(emptyState);
    emptyLayout->setContentsMargins(34, 34, 34, 34);
    emptyLayout->setSpacing(10);

    auto* emptyTitle = new QLabel("No active workspace yet", emptyState);
    emptyTitle->setObjectName("sectionTitle");
    auto* emptyText = new QLabel(
        "The Start screen is deliberately an empty template for now. Use the examples to explore possible layouts, or open Debug to work with the current globe.",
        emptyState);
    emptyText->setObjectName("mutedText");
    emptyText->setWordWrap(true);

    auto* actions = new QHBoxLayout();
    auto* templatesButton = new QPushButton("Explore templates", emptyState);
    templatesButton->setObjectName("primaryButton");
    auto* debugButton = new QPushButton("Open debug workspace", emptyState);
    debugButton->setObjectName("secondaryButton");
    actions->addWidget(templatesButton);
    actions->addWidget(debugButton);
    actions->addStretch();

    emptyLayout->addWidget(emptyTitle);
    emptyLayout->addWidget(emptyText);
    emptyLayout->addSpacing(8);
    emptyLayout->addLayout(actions);

    root->addLayout(header);
    root->addSpacing(22);
    root->addWidget(emptyState);
    root->addStretch();

    connect(menuButton, &QPushButton::clicked,
            this, &StartScreen::menuRequested);
    connect(templatesButton, &QPushButton::clicked,
            this, &StartScreen::templatesRequested);
    connect(debugButton, &QPushButton::clicked,
            this, &StartScreen::debugRequested);
}
