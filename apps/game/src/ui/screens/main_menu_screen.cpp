#include "main_menu_screen.h"

#include <sx/version.h>

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

MainMenuScreen::MainMenuScreen(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("gameMainMenu");

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(36, 32, 36, 32);
    root->setSpacing(10);

    root->addStretch(1);

    auto* eyebrow = new QLabel("SX UNNAMED GAME THINGY", this);
    eyebrow->setObjectName("pageEyebrow");
    eyebrow->setAlignment(Qt::AlignCenter);

    auto* title = new QLabel("SX Unnamed Game Thingy", this);
    title->setObjectName("pageTitle");
    title->setAlignment(Qt::AlignCenter);

    auto* subtitle = new QLabel("We'll see how this goes", this);
    subtitle->setObjectName("pageSubtitle");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setWordWrap(true);

    root->addWidget(eyebrow);
    root->addWidget(title);
    root->addWidget(subtitle);
    root->addSpacing(22);

    auto* profilesLabel = new QLabel("Profiles", this);
    profilesLabel->setObjectName("sectionTitle");
    profilesLabel->setAlignment(Qt::AlignCenter);
    root->addWidget(profilesLabel);

    auto* profileRow = new QHBoxLayout();
    profileRow->setSpacing(12);
    profileRow->setAlignment(Qt::AlignCenter);

    auto* newProfile = new QPushButton(this);
    newProfile->setObjectName("gameProfileCard");
    newProfile->setFixedSize(224, 224);
    newProfile->setFlat(true);
    newProfile->setCursor(Qt::PointingHandCursor);

    auto* profileLayout = new QVBoxLayout(newProfile);
    profileLayout->setContentsMargins(16, 16, 16, 16);
    profileLayout->setSpacing(8);
    profileLayout->setAlignment(Qt::AlignCenter);

    auto* plus = new QLabel("+", newProfile);
    plus->setObjectName("profileGlyph");
    plus->setAlignment(Qt::AlignCenter);
    plus->setAttribute(Qt::WA_TransparentForMouseEvents);

    auto* profileTitle = new QLabel("New game", newProfile);
    profileTitle->setObjectName("sectionTitle");
    profileTitle->setAlignment(Qt::AlignCenter);
    profileTitle->setAttribute(Qt::WA_TransparentForMouseEvents);

    auto* profileDescription = new QLabel(
        "Create a pilot and establish your company.", newProfile);
    profileDescription->setObjectName("mutedText");
    profileDescription->setAlignment(Qt::AlignCenter);
    profileDescription->setWordWrap(true);
    profileDescription->setAttribute(Qt::WA_TransparentForMouseEvents);

    profileLayout->addWidget(plus);
    profileLayout->addWidget(profileTitle);
    profileLayout->addWidget(profileDescription);

    profileRow->addWidget(newProfile);
    root->addLayout(profileRow);
    root->addStretch(1);

    auto* footer = new QLabel(
        QString("%1 · %2 · no saved profiles yet")
            .arg(SX_PRODUCT_NAME)
            .arg(SX_GIT_VERSION),
        this);
    footer->setObjectName("mutedText");
    footer->setAlignment(Qt::AlignCenter);
    root->addWidget(footer);

    connect(newProfile, &QPushButton::clicked,
            this, &MainMenuScreen::newGameRequested);
}
