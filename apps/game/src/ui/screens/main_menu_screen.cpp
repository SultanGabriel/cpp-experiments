#include "main_menu_screen.h"

#include "save/save_database.h"
#include "save/save_repository.h"
#include <sx/version.h>

#include <QButtonGroup>
#include <QDir>
#include <QFileInfoList>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QPushButton>
#include <QVBoxLayout>

MainMenuScreen::MainMenuScreen(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("gameMainMenu");

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(16, 24, 16, 24);
    root->setSpacing(10);

    // Keep the title block slightly above the visual center while allowing
    // the save picker to use the larger lower part of the window.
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

    auto* savedHeader = new QHBoxLayout();
    auto* savedLabel = new QLabel("Saved games", this);
    savedLabel->setObjectName("sectionTitle");
    savedHeader->addWidget(savedLabel, 1, Qt::AlignCenter);
    auto* refreshButton = new QPushButton("Refresh", this);
    refreshButton->setObjectName("secondaryButton");
    savedHeader->addWidget(refreshButton);
    root->addLayout(savedHeader);

    m_saveScrollArea = new QScrollArea(this);
    m_saveScrollArea->setObjectName("gameSaveScrollArea");
    m_saveScrollArea->setWidgetResizable(true);
    m_saveScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_saveScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    m_saveGridHost = new QWidget(m_saveScrollArea);
    m_saveGridHost->setObjectName("gameSaveGridHost");
    m_saveGrid = new QGridLayout(m_saveGridHost);
    m_saveGrid->setContentsMargins(12, 12, 12, 12);
    m_saveGrid->setHorizontalSpacing(12);
    m_saveGrid->setVerticalSpacing(12);
    m_saveGrid->setAlignment(Qt::AlignCenter);
    m_saveGridHost->setAttribute(Qt::WA_TranslucentBackground);
    m_saveScrollArea->setWidget(m_saveGridHost);
    root->addWidget(m_saveScrollArea, 1);

    m_saveGroup = new QButtonGroup(this);
    m_saveGroup->setExclusive(true);

    auto* saveFooter = new QHBoxLayout();
    m_saveStatus = new QLabel(this);
    m_saveStatus->setObjectName("mutedText");
    saveFooter->addWidget(m_saveStatus, 1);
    m_loadButton = new QPushButton("Load selected", this);
    m_loadButton->setObjectName("primaryButton");
    m_loadButton->setEnabled(false);
    saveFooter->addWidget(m_loadButton);
    root->addLayout(saveFooter);

    auto* footer = new QLabel(
        QString("%1 · %2")
            .arg(SX_PRODUCT_NAME)
            .arg(SX_GIT_VERSION),
        this);
    footer->setObjectName("mutedText");
    footer->setAlignment(Qt::AlignCenter);
    root->addWidget(footer);

    connect(refreshButton, &QPushButton::clicked,
            this, &MainMenuScreen::refreshSaves);
    connect(m_loadButton, &QPushButton::clicked,
            this, &MainMenuScreen::loadSelectedSave);

    refreshSaves();
}

void MainMenuScreen::clearSaveGrid()
{
    m_selectedSavePath.clear();
    m_loadButton->setEnabled(false);

    for (QAbstractButton* button : m_saveGroup->buttons()) {
        m_saveGroup->removeButton(button);
    }

    while (QLayoutItem* item = m_saveGrid->takeAt(0)) {
        if (QWidget* widget = item->widget()) {
            delete widget;
        }
        delete item;
    }
}

void MainMenuScreen::addNewGameCard()
{
    auto* card = new QPushButton(m_saveGridHost);
    card->setObjectName("gameNewSaveCard");
    card->setFixedSize(244, 190);
    card->setFlat(true);
    card->setCursor(Qt::PointingHandCursor);

    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(8);
    layout->setAlignment(Qt::AlignCenter);

    auto* glyph = new QLabel("+", card);
    glyph->setObjectName("profileGlyph");
    glyph->setAlignment(Qt::AlignCenter);
    glyph->setAttribute(Qt::WA_TransparentForMouseEvents);

    auto* title = new QLabel("New game", card);
    title->setObjectName("sectionTitle");
    title->setAlignment(Qt::AlignCenter);
    title->setAttribute(Qt::WA_TransparentForMouseEvents);

    auto* description = new QLabel(
        "Create a pilot and establish your company.", card);
    description->setObjectName("mutedText");
    description->setAlignment(Qt::AlignCenter);
    description->setWordWrap(true);
    description->setAttribute(Qt::WA_TransparentForMouseEvents);

    layout->addWidget(glyph);
    layout->addWidget(title);
    layout->addWidget(description);
    m_saveGrid->addWidget(card, 0, 0);

    connect(card, &QPushButton::clicked,
            this, &MainMenuScreen::newGameRequested);
}

void MainMenuScreen::addSaveCard(const QString& filePath,
                                 const QString& title,
                                 const QString& details,
                                 const QString& tooltip,
                                 bool available)
{
    auto* card = new QPushButton(m_saveGridHost);
    card->setObjectName("gameSaveCard");
    card->setFixedSize(244, 190);
    card->setFlat(true);
    card->setCheckable(available);
    card->setEnabled(available);
    card->setCursor(available ? Qt::PointingHandCursor : Qt::ForbiddenCursor);
    card->setToolTip(tooltip);
    card->setProperty("savePath", filePath);

    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(7);
    layout->setAlignment(Qt::AlignCenter);

    auto* typeLabel = new QLabel(available ? "SAVE GAME" : "UNAVAILABLE", card);
    typeLabel->setObjectName(available ? "saveCardEyebrow" : "saveCardUnavailable");
    typeLabel->setAlignment(Qt::AlignCenter);
    typeLabel->setAttribute(Qt::WA_TransparentForMouseEvents);

    auto* titleLabel = new QLabel(title, card);
    titleLabel->setObjectName("saveCardTitle");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setWordWrap(true);
    titleLabel->setAttribute(Qt::WA_TransparentForMouseEvents);

    auto* detailsLabel = new QLabel(details, card);
    detailsLabel->setObjectName("saveCardDetails");
    detailsLabel->setAlignment(Qt::AlignCenter);
    detailsLabel->setWordWrap(true);
    detailsLabel->setAttribute(Qt::WA_TransparentForMouseEvents);

    layout->addWidget(typeLabel);
    layout->addWidget(titleLabel);
    layout->addWidget(detailsLabel);

    const int cardIndex = m_saveGrid->count();
    const int columnCount = 3;
    m_saveGrid->addWidget(card, cardIndex / columnCount, cardIndex % columnCount);

    if (available) {
        m_saveGroup->addButton(card);
        connect(card, &QPushButton::clicked,
                this, [this, card] {
                    m_selectedSavePath = card->property("savePath").toString();
                    m_loadButton->setEnabled(!m_selectedSavePath.isEmpty());
                    m_saveStatus->setText("Selected " + card->property("savePath").toString());
                });
    }
}

void MainMenuScreen::refreshSaves()
{
    clearSaveGrid();
    addNewGameCard();

    const QDir saveDirectory(SaveDatabase::defaultSaveDirectory());
    const QFileInfoList files = saveDirectory.entryInfoList(
        {"*.db"}, QDir::Files | QDir::Readable, QDir::Time);

    if (files.isEmpty()) {
        auto* emptyLabel = new QLabel("No saved games yet.", m_saveGridHost);
        emptyLabel->setObjectName("mutedText");
        emptyLabel->setAlignment(Qt::AlignCenter);
        m_saveGrid->addWidget(emptyLabel, 1, 0, 1, 3);
        m_saveStatus->setText("Create a new game to create the first save.");
        return;
    }

    int validCount = 0;
    for (const QFileInfo& file : files) {
        SaveSummary summary;
        QString error;
        bool loaded = false;
        {
            SaveDatabase database;
            if (database.openExisting(file.absoluteFilePath(), &error)) {
                {
                    SaveRepository repository(database.database());
                    loaded = repository.loadSummary(summary, &error);
                }
                database.close();
            }
        }

        QString title;
        QString details;
        if (loaded) {
            ++validCount;
            title = summary.metadata.saveName;
            details = QString("%1\nDay %2")
                          .arg(summary.company.name,
                               QString::number(summary.metadata.currentSimulationDay));
        } else {
            title = file.completeBaseName();
            details = "This save could not be read.";
        }

        addSaveCard(file.absoluteFilePath(), title, details,
                    loaded ? file.absoluteFilePath()
                           : "This save could not be read: " + error,
                    loaded);
    }

    m_saveStatus->setText(QString("%1 save%2 found.")
                              .arg(validCount)
                              .arg(validCount == 1 ? "" : "s"));
}

void MainMenuScreen::loadSelectedSave()
{
    if (!m_selectedSavePath.isEmpty()) {
        emit loadSaveRequested(m_selectedSavePath);
    }
}
