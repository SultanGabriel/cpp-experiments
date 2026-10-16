#include "save_creation_flow.h"

#include "ui/components/company_profile_editor.h"
#include "ui/components/player_profile_editor.h"
#include "ui/components/airport_selector.h"
#include "logging/logging_categories.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

namespace {

QWidget* makePageHeader(const QString& title, const QString& subtitle, QWidget* parent)
{
    auto* wrapper = new QWidget(parent);
    auto* layout = new QVBoxLayout(wrapper);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);

    auto* titleLabel = new QLabel(title, wrapper);
    titleLabel->setObjectName("gamePageTitle");
    auto* subtitleLabel = new QLabel(subtitle, wrapper);
    subtitleLabel->setObjectName("gamePageSubtitle");
    subtitleLabel->setWordWrap(true);
    layout->addWidget(titleLabel);
    layout->addWidget(subtitleLabel);
    return wrapper;
}

} // namespace

SaveCreationFlow::SaveCreationFlow(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("saveCreationFlow");

    QString worldError;
    if (m_worldDatabase.open(WorldDatabase::defaultPath(), &worldError)) {
        m_worldRepository = std::make_unique<WorldRepository>(m_worldDatabase.database());
        m_worldMetadata = m_worldRepository->metadata(&worldError);
        if (m_worldMetadata.worldId.isEmpty() && !worldError.isEmpty()) {
            m_worldError = worldError;
        }
    } else {
        m_worldError = worldError;
        qCWarning(sxWorldLog) << "Save creation flow has no world repository"
                              << m_worldError;
    }

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(24, 20, 24, 20);
    root->setSpacing(12);

    auto* header = new QHBoxLayout();
    auto* heading = new QLabel("Create a new operation", this);
    heading->setObjectName("gamePageTitle");
    m_stepLabel = new QLabel(this);
    m_stepLabel->setObjectName("gameStepLabel");
    header->addWidget(heading);
    header->addStretch();
    header->addWidget(m_stepLabel);
    root->addLayout(header);

    auto* content = new QFrame(this);
    content->setObjectName("gameWizardPanel");
    auto* contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(18, 18, 18, 14);
    contentLayout->setSpacing(12);

    m_pages = new QStackedWidget(content);
    m_pages->setObjectName("gameWizardPages");

    auto* worldPage = new QWidget(m_pages);
    auto* worldLayout = new QVBoxLayout(worldPage);
    worldLayout->setContentsMargins(0, 0, 0, 0);
    worldLayout->addWidget(makePageHeader(
        "Choose your starting location",
        "The airport becomes your first headquarters and the anchor point for this save.",
        worldPage));
    QString worldLabel = m_worldMetadata.worldId;
    if (!m_worldMetadata.contentVersion.isEmpty()) {
        worldLabel += " · " + m_worldMetadata.contentVersion;
    }
    if (worldLabel.isEmpty()) {
        worldLabel = "world.db unavailable";
    }
    auto* worldContext = new QLabel("WORLD  ·  " + worldLabel, worldPage);
    worldContext->setObjectName("gameWorldContext");
    worldContext->setWordWrap(true);
    worldLayout->addWidget(worldContext);
    m_airportSelector = new AirportSelector(m_worldRepository.get(), m_worldError, worldPage);
    worldLayout->addWidget(m_airportSelector, 1);
    m_pages->addWidget(worldPage);

    auto* playerPage = new QWidget(m_pages);
    auto* playerLayout = new QVBoxLayout(playerPage);
    playerLayout->setContentsMargins(0, 0, 0, 0);
    playerLayout->addWidget(makePageHeader(
        "Create your pilot",
        "This profile belongs to you and can later be expanded with progression and licensing.",
        playerPage));
    auto* playerCard = new QFrame(playerPage);
    playerCard->setObjectName("gameFormPanel");
    auto* playerCardLayout = new QVBoxLayout(playerCard);
    playerCardLayout->setContentsMargins(16, 16, 16, 16);
    m_playerEditor = new PlayerProfileEditor(playerCard);
    playerCardLayout->addWidget(m_playerEditor);
    playerLayout->addWidget(playerCard, 0, Qt::AlignTop);
    playerLayout->addStretch();
    m_pages->addWidget(playerPage);

    auto* companyPage = new QWidget(m_pages);
    auto* companyLayout = new QVBoxLayout(companyPage);
    companyLayout->setContentsMargins(0, 0, 0, 0);
    companyLayout->addWidget(makePageHeader(
        "Establish your company",
        "Every new save starts with a company. This editor will also be reused in-game later.",
        companyPage));
    auto* companyCard = new QFrame(companyPage);
    companyCard->setObjectName("gameFormPanel");
    auto* companyCardLayout = new QVBoxLayout(companyCard);
    companyCardLayout->setContentsMargins(16, 16, 16, 16);
    m_companyEditor = new CompanyProfileEditor(companyCard);
    companyCardLayout->addWidget(m_companyEditor);
    companyLayout->addWidget(companyCard, 0, Qt::AlignTop);
    companyLayout->addStretch();
    m_pages->addWidget(companyPage);

    auto* reviewPage = new QWidget(m_pages);
    auto* reviewLayout = new QVBoxLayout(reviewPage);
    reviewLayout->setContentsMargins(0, 0, 0, 0);
    reviewLayout->addWidget(makePageHeader(
        "Review your save",
        "Everything below is currently a draft in memory. The save database will be connected next.",
        reviewPage));
    m_review = new QLabel(reviewPage);
    m_review->setObjectName("gameReviewCard");
    m_review->setWordWrap(true);
    m_review->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    reviewLayout->addWidget(m_review);
    reviewLayout->addStretch();
    m_pages->addWidget(reviewPage);

    contentLayout->addWidget(m_pages, 1);
    root->addWidget(content, 1);

    auto* footer = new QHBoxLayout();
    auto* cancel = new QPushButton("Cancel", this);
    auto* back = new QPushButton("Back", this);
    auto* next = new QPushButton("Continue", this);
    next->setObjectName("primaryButton");
    m_status = new QLabel(this);
    m_status->setObjectName("gameStatus");
    m_status->setWordWrap(true);
    footer->addWidget(cancel);
    footer->addWidget(m_status, 1);
    footer->addWidget(back);
    footer->addWidget(next);
    root->addLayout(footer);

    connect(cancel, &QPushButton::clicked, this, &SaveCreationFlow::cancelled);
    connect(back, &QPushButton::clicked, this, &SaveCreationFlow::goBack);
    connect(next, &QPushButton::clicked, this, &SaveCreationFlow::goNext);
    connect(m_airportSelector, &AirportSelector::airportChanged,
            m_companyEditor, &CompanyProfileEditor::setHeadquartersAirport);

    reset();
}

SaveCreationFlow::~SaveCreationFlow() = default;

void SaveCreationFlow::reset()
{
    m_draft = {};
    if (!m_worldMetadata.worldId.isEmpty()) {
        m_draft.worldId = m_worldMetadata.worldId;
    }
    m_step = 0;
    m_airportSelector->clearSelection();
    m_playerEditor->setProfile({});
    m_companyEditor->setProfile({});

#ifdef SX_DEBUG_BUILD
    // Keep the development wizard quick to exercise without affecting release
    // builds or the reusable profile editors.
    m_draft.saveName = "Debug Save";
    m_playerEditor->setProfile({"Sultan Debug Pilot", "DEBUG", "Experienced pilot"});
    m_companyEditor->setProfile({"Sultan Logistics", "SLG", "Regional freight", {}});
    m_airportSelector->selectFirstAirport();
#endif

    // FIXME {SX-TASK}: Replace this temporary debug preset with configurable
    // development scenarios once save creation has a proper test harness.
    m_status->clear();
    showStep(0);
}

void SaveCreationFlow::goBack()
{
    if (m_step == 0) {
        emit cancelled();
        return;
    }
    commitCurrentStep();
    showStep(m_step - 1);
}

void SaveCreationFlow::goNext()
{
    if (!commitCurrentStep()) {
        return;
    }

    if (m_step == 3) {
        // FIXME {SX-TASK}: Replace this prototype confirmation with
        // SaveDatabase + SaveRepository::createFromDraft.
        QMessageBox::information(this, "Prototype save ready",
                                 "The save draft is complete in memory.\n\n"
                                 "The next step is connecting this result to save.db.");
        emit saveCreated();
        return;
    }

    showStep(m_step + 1);
}

void SaveCreationFlow::showStep(int index)
{
    m_step = index;
    m_pages->setCurrentIndex(index);
    m_stepLabel->setText(QString("STEP %1 OF 4").arg(index + 1));
    m_status->clear();
    if (index == 3) {
        updateReview();
    }
}

bool SaveCreationFlow::commitCurrentStep()
{
    switch (m_step) {
    case 0:
        if (!m_airportSelector->hasSelection()) {
            m_status->setText("Choose a starting airport to continue.");
            return false;
        }
        m_draft.startingAirport = m_airportSelector->selectedAirport();
        return true;
    case 1:
        if (!m_playerEditor->isValid()) {
            m_status->setText("Enter a pilot name and callsign to continue.");
            return false;
        }
        m_draft.player = m_playerEditor->profile();
        return true;
    case 2:
        if (!m_companyEditor->isValid()) {
            m_status->setText("Complete the company name, short name, and headquarters.");
            return false;
        }
        m_draft.company = m_companyEditor->profile();
        return true;
    case 3:
        return true;
    }
    return false;
}

void SaveCreationFlow::updateReview()
{
    const WorldAirport& airport = m_draft.startingAirport;
    const PlayerProfile& player = m_draft.player;
    const CompanyProfile& company = m_draft.company;
    m_review->setText(QString("SAVE DRAFT\n\n"
                              "World\n%1\n\n"
                              "Starting airport\n%2 · %3\n%4, %5\n\n"
                              "Pilot\n%6\nCallsign: %7\nExperience: %8\n\n"
                              "Company\n%9 (%10)\nFocus: %11\nHeadquarters: %12")
                          .arg(m_worldMetadata.worldId.isEmpty()
                                   ? m_draft.worldId
                                   : m_worldMetadata.worldId)
                          .arg(airport.ident, airport.name)
                          .arg(airport.city, airport.country)
                          .arg(player.name, player.callsign, player.experience)
                          .arg(company.name, company.shortName, company.focus, company.headquartersAirport));
}
