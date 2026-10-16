#include "player_company_creation_page.h"

#include "ui/components/widget_helpers.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QFormLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QStringList>
#include <QStackedWidget>
#include <QVBoxLayout>

namespace {

QLabel* makeFieldHint(const QString& text, QWidget* parent)
{
    auto* hint = new QLabel(text, parent);
    hint->setObjectName("mutedText");
    hint->setWordWrap(true);
    return hint;
}

QWidget* makeStepHeading(const QString& title,
                         const QString& description,
                         QWidget* parent)
{
    auto* block = new QWidget(parent);
    auto* layout = new QVBoxLayout(block);
    layout->setContentsMargins(0, 0, 0, 8);
    layout->setSpacing(4);

    auto* heading = new QLabel(title, block);
    heading->setObjectName("sectionTitle");
    auto* detail = new QLabel(description, block);
    detail->setObjectName("mutedText");
    detail->setWordWrap(true);

    layout->addWidget(heading);
    layout->addWidget(detail);
    return block;
}

} // namespace

PlayerCompanyCreationPage::PlayerCompanyCreationPage(QWidget* parent)
    : TemplatePage(
          "09 / save creation",
          "Pilot and company setup",
          "A complete mocked onboarding flow with a player profile first and an optional company identity that can be completed later.",
          parent)
{
    auto* shell = new QFrame(this);
    shell->setObjectName("wizardShell");

    auto* shellLayout = new QHBoxLayout(shell);
    shellLayout->setContentsMargins(0, 0, 0, 0);
    shellLayout->setSpacing(0);

    shellLayout->addWidget(makeWizardRail());

    auto* workspace = new QWidget(shell);
    auto* workspaceLayout = new QVBoxLayout(workspace);
    workspaceLayout->setContentsMargins(26, 24, 26, 18);
    workspaceLayout->setSpacing(16);

    m_stepStack = new QStackedWidget(workspace);
    m_stepStack->setObjectName("wizardPages");
    m_stepStack->addWidget(makePilotStep());
    m_stepStack->addWidget(makeCompanyStep());
    m_stepStack->addWidget(makeReviewStep());

    auto* footer = new QFrame(workspace);
    footer->setObjectName("wizardFooter");
    auto* footerLayout = new QHBoxLayout(footer);
    footerLayout->setContentsMargins(0, 12, 0, 0);
    footerLayout->setSpacing(8);

    m_previousButton = new QPushButton("Back", footer);
    m_previousButton->setObjectName("secondaryButton");
    m_nextButton = new QPushButton("Continue to company", footer);
    m_nextButton->setObjectName("primaryButton");
    m_stepHint = new QLabel(footer);
    m_stepHint->setObjectName("mutedText");
    m_stepHint->setWordWrap(true);

    footerLayout->addWidget(m_stepHint, 1);
    footerLayout->addWidget(m_previousButton);
    footerLayout->addWidget(m_nextButton);

    workspaceLayout->addWidget(m_stepStack, 1);
    workspaceLayout->addWidget(footer);
    shellLayout->addWidget(workspace, 1);

    contentLayout()->addWidget(shell, 1);

    connect(m_previousButton, &QPushButton::clicked,
            this, [this]() { showStep(m_currentStep - 1); });
    connect(m_nextButton, &QPushButton::clicked,
            this, [this]() { showStep(m_currentStep + 1); });

    const auto fieldsChanged = [this]() {
        updatePreview();
        updateWizardState();
    };
    connect(m_firstName, &QLineEdit::textChanged, this, fieldsChanged);
    connect(m_lastName, &QLineEdit::textChanged, this, fieldsChanged);
    connect(m_callsign, &QLineEdit::textChanged, this, fieldsChanged);
    connect(m_homeAirport, &QComboBox::currentTextChanged, this, fieldsChanged);
    connect(m_experience, &QComboBox::currentTextChanged, this, fieldsChanged);
    connect(m_companyName, &QLineEdit::textChanged, this, fieldsChanged);
    connect(m_companyType, &QComboBox::currentTextChanged, this, fieldsChanged);
    connect(m_companyAirport, &QComboBox::currentTextChanged, this, fieldsChanged);
    connect(m_companySlogan, &QLineEdit::textChanged, this, fieldsChanged);

    showStep(0);
    updatePreview();
}

QWidget* PlayerCompanyCreationPage::makeWizardRail()
{
    auto* rail = new QFrame(this);
    rail->setObjectName("wizardRail");
    rail->setMinimumWidth(238);
    rail->setMaximumWidth(270);

    auto* layout = new QVBoxLayout(rail);
    layout->setContentsMargins(20, 24, 18, 20);
    layout->setSpacing(8);

    auto* eyebrow = new QLabel("NEW SAVE", rail);
    eyebrow->setObjectName("pageEyebrow");
    auto* title = new QLabel("Build your story", rail);
    title->setObjectName("cardTitle");
    title->setWordWrap(true);
    auto* description = new QLabel(
        "Start with the pilot who will fly the routes. The company is a separate identity and can be attached now or later.",
        rail);
    description->setObjectName("mutedText");
    description->setWordWrap(true);

    layout->addWidget(eyebrow);
    layout->addWidget(title);
    layout->addWidget(description);
    layout->addSpacing(18);

    const QStringList steps = {
        "Pilot profile\nYour identity in the world",
        "Company identity\nOptional for now",
        "Review and handoff\nMock save preview"
    };

    auto* stepGroup = new QButtonGroup(rail);
    stepGroup->setExclusive(true);
    for (int i = 0; i < steps.size(); ++i) {
        auto* step = new QPushButton(QString("%1   %2").arg(i + 1).arg(steps.at(i)), rail);
        step->setObjectName("wizardStepButton");
        step->setCheckable(true);
        step->setCursor(Qt::PointingHandCursor);
        step->setMinimumHeight(54);
        step->setText(QString("%1     %2").arg(i + 1, 2, 10, QChar('0')).arg(steps.at(i)));
        stepGroup->addButton(step, i);
        layout->addWidget(step);
    }

    connect(stepGroup, &QButtonGroup::idClicked,
            this, [this](int index) { showStep(index); });

    auto* note = new QLabel(
        "DESIGN NOTE\n\nPlayer and company data are intentionally separate here. A future save flow can create the pilot first and offer company setup as a later action.",
        rail);
    note->setObjectName("wizardNote");
    note->setWordWrap(true);
    layout->addSpacing(14);
    layout->addWidget(note);
    layout->addStretch();

    return rail;
}

QWidget* PlayerCompanyCreationPage::makePilotStep()
{
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(14);

    layout->addWidget(makeStepHeading(
        "Create your pilot profile",
        "This is the persistent player identity. It can exist independently from any company you later operate.",
        page));

    auto* formPanel = TemplateHelpers::makePanel(page);
    auto* form = new QFormLayout(formPanel);
    form->setContentsMargins(22, 20, 22, 20);
    form->setHorizontalSpacing(22);
    form->setVerticalSpacing(12);

    m_firstName = new QLineEdit("Sultan", formPanel);
    m_lastName = new QLineEdit("Khan", formPanel);
    m_callsign = new QLineEdit("SKYWARD", formPanel);
    m_homeAirport = new QComboBox(formPanel);
    m_homeAirport->addItems({
        "EDKA · Aachen / Merzbrück",
        "EDDF · Frankfurt Main",
        "LOWW · Vienna International",
        "EGLL · London Heathrow"
    });
    m_experience = new QComboBox(formPanel);
    m_experience->addItems({"New operator", "Experienced pilot", "Industry veteran"});
    m_experience->setCurrentIndex(1);

    form->addRow("First name", m_firstName);
    form->addRow("Last name", m_lastName);
    form->addRow("Callsign", m_callsign);
    form->addRow("Home airport", m_homeAirport);
    form->addRow("Background", m_experience);
    layout->addWidget(formPanel);

    auto* previewPanel = TemplateHelpers::makePanel(page);
    auto* previewLayout = new QVBoxLayout(previewPanel);
    previewLayout->setContentsMargins(22, 18, 22, 18);
    previewLayout->setSpacing(5);
    auto* previewTitle = new QLabel("Pilot card", previewPanel);
    previewTitle->setObjectName("sectionTitle");
    m_pilotPreview = new QLabel(previewPanel);
    m_pilotPreview->setObjectName("wizardPreviewText");
    m_pilotPreview->setWordWrap(true);
    previewLayout->addWidget(previewTitle);
    previewLayout->addWidget(m_pilotPreview);
    layout->addWidget(previewPanel);
    layout->addStretch();

    return page;
}

QWidget* PlayerCompanyCreationPage::makeCompanyStep()
{
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(14);

    layout->addWidget(makeStepHeading(
        "Set up a company identity",
        "Companies own money, assets, and contracts. This stage is optional so a pilot can exist before a business is formed.",
        page));

    auto* formPanel = TemplateHelpers::makePanel(page);
    auto* form = new QFormLayout(formPanel);
    form->setContentsMargins(22, 20, 22, 20);
    form->setHorizontalSpacing(22);
    form->setVerticalSpacing(12);

    m_companyName = new QLineEdit("Northstar Logistics", formPanel);
    m_companyName->setPlaceholderText("Give the company a name");
    m_companyType = new QComboBox(formPanel);
    m_companyType->addItems({"Independent cargo operator", "Charter and contracts", "Regional logistics network"});
    m_companyAirport = new QComboBox(formPanel);
    m_companyAirport->addItems({
        "EDKA · Aachen / Merzbrück",
        "EDDF · Frankfurt Main",
        "LOWW · Vienna International",
        "EGLL · London Heathrow"
    });
    m_companySlogan = new QLineEdit("Move what matters.", formPanel);
    m_companySlogan->setPlaceholderText("Optional company motto");

    form->addRow("Company name", m_companyName);
    form->addRow("Operating model", m_companyType);
    form->addRow("Headquarters", m_companyAirport);
    form->addRow("Slogan", m_companySlogan);
    layout->addWidget(formPanel);

    auto* companyActions = new QHBoxLayout();
    m_companyLaterButton = new QPushButton("Create company later", page);
    m_companyLaterButton->setObjectName("secondaryButton");
    m_companyState = new QLabel(page);
    m_companyState->setObjectName("wizardStatus");
    m_companyState->setWordWrap(true);
    companyActions->addWidget(m_companyLaterButton);
    companyActions->addWidget(m_companyState, 1);
    layout->addLayout(companyActions);

    auto* hint = makeFieldHint(
        "The later path is not a dead end: it represents a valid save containing a pilot profile without an active company. A company can be created from the future world menu.",
        page);
    layout->addWidget(hint);
    layout->addStretch();

    connect(m_companyLaterButton, &QPushButton::clicked,
            this, [this]() {
                m_companyDeferred = !m_companyDeferred;
                updatePreview();
                updateWizardState();
            });

    return page;
}

QWidget* PlayerCompanyCreationPage::makeReviewStep()
{
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(14);

    layout->addWidget(makeStepHeading(
        "Review the new save",
        "This preview shows the shape of the future save-creation handoff. It is intentionally mocked and does not open or write a database.",
        page));

    auto* summaryRow = new QHBoxLayout();
    summaryRow->setSpacing(12);

    auto* pilotPanel = TemplateHelpers::makePanel(page);
    auto* pilotLayout = new QVBoxLayout(pilotPanel);
    pilotLayout->setContentsMargins(18, 18, 18, 18);
    auto* pilotTitle = new QLabel("Pilot profile", pilotPanel);
    pilotTitle->setObjectName("sectionTitle");
    auto* reviewPilot = new QLabel(pilotPanel);
    reviewPilot->setObjectName("wizardPreviewText");
    reviewPilot->setWordWrap(true);
    m_reviewPilotPreview = reviewPilot;
    pilotLayout->addWidget(pilotTitle);
    pilotLayout->addWidget(reviewPilot);

    auto* companyPanel = TemplateHelpers::makePanel(page);
    auto* companyLayout = new QVBoxLayout(companyPanel);
    companyLayout->setContentsMargins(18, 18, 18, 18);
    auto* companyTitle = new QLabel("Company identity", companyPanel);
    companyTitle->setObjectName("sectionTitle");
    m_companyPreview = new QLabel(companyPanel);
    m_companyPreview->setObjectName("wizardPreviewText");
    m_companyPreview->setWordWrap(true);
    companyLayout->addWidget(companyTitle);
    companyLayout->addWidget(m_companyPreview);

    summaryRow->addWidget(pilotPanel, 1);
    summaryRow->addWidget(companyPanel, 1);
    layout->addLayout(summaryRow);

    auto* handoffPanel = TemplateHelpers::makePanel(page);
    auto* handoffLayout = new QVBoxLayout(handoffPanel);
    handoffLayout->setContentsMargins(18, 18, 18, 18);
    handoffLayout->setSpacing(8);
    auto* handoffTitle = new QLabel("Mock save payload", handoffPanel);
    handoffTitle->setObjectName("sectionTitle");
    m_mockSaveState = new QLabel(handoffPanel);
    m_mockSaveState->setObjectName("wizardStatus");
    m_mockSaveState->setWordWrap(true);
    handoffLayout->addWidget(handoffTitle);
    handoffLayout->addWidget(m_mockSaveState);
    layout->addWidget(handoffPanel);

    m_createMockSaveButton = new QPushButton("Create mock save", page);
    m_createMockSaveButton->setObjectName("primaryButton");
    m_createMockSaveButton->setCursor(Qt::PointingHandCursor);
    m_createMockSaveButton->setMinimumHeight(38);
    layout->addWidget(m_createMockSaveButton, 0, Qt::AlignRight);
    layout->addStretch();

    connect(m_createMockSaveButton, &QPushButton::clicked,
            this, [this]() {
                m_mockSaveState->setText(QString(
                    "MOCK SAVE READY\nThe player profile is staged and the company is %1\n\n"
                    "No database was opened or changed.")
                    .arg(m_companyDeferred
                             ? "deferred for later creation."
                             : "ready to attach."));
                m_createMockSaveButton->setText("Mock save staged");
                m_createMockSaveButton->setEnabled(false);
            });

    return page;
}

void PlayerCompanyCreationPage::showStep(int index)
{
    if (!m_stepStack || index < 0 || index >= m_stepStack->count()) {
        return;
    }

    m_currentStep = index;
    m_stepStack->setCurrentIndex(index);
    if (auto* stepGroup = findChild<QButtonGroup*>()) {
        if (auto* stepButton = stepGroup->button(index)) {
            stepButton->setChecked(true);
        }
    }
    updateWizardState();
    updatePreview();
}

void PlayerCompanyCreationPage::updateWizardState()
{
    if (!m_previousButton || !m_nextButton || !m_stepHint) {
        return;
    }

    m_previousButton->setEnabled(m_currentStep > 0);
    m_nextButton->setVisible(m_currentStep < 2);

    if (m_currentStep == 0) {
        m_nextButton->setText("Continue to company");
        m_stepHint->setText("Pilot profile first · company setup can remain optional");
    } else if (m_currentStep == 1) {
        m_nextButton->setText("Review setup");
        m_stepHint->setText(m_companyDeferred
                                ? "Company will be created later"
                                : "Company identity is ready to review");
    } else {
        m_stepHint->setText("Everything here is mocked until the save service is connected");
    }

    if (m_companyState) {
        m_companyLaterButton->setText(m_companyDeferred
                                          ? "Create company now"
                                          : "Create company later");
        m_companyName->setEnabled(!m_companyDeferred);
        m_companyType->setEnabled(!m_companyDeferred);
        m_companyAirport->setEnabled(!m_companyDeferred);
        m_companySlogan->setEnabled(!m_companyDeferred);
        m_companyState->setText(m_companyDeferred
                                    ? "COMPANY DEFERRED\nThe pilot can enter the world without a company."
                                    : "COMPANY READY\nThis company can be attached to the new save.");
    }
}

void PlayerCompanyCreationPage::updatePreview()
{
    if (!m_pilotPreview || !m_companyPreview) {
        return;
    }

    const QString first = m_firstName ? m_firstName->text().trimmed() : QString();
    const QString last = m_lastName ? m_lastName->text().trimmed() : QString();
    const QString callsign = m_callsign ? m_callsign->text().trimmed() : QString();
    const QString airport = m_homeAirport ? m_homeAirport->currentText() : QString();
    const QString experience = m_experience ? m_experience->currentText() : QString();

    m_pilotPreview->setText(QString("%1 %2  ·  %3\nHome base: %4\nBackground: %5")
                                .arg(first, last, callsign, airport, experience));
    if (m_reviewPilotPreview) {
        m_reviewPilotPreview->setText(m_pilotPreview->text());
    }

    if (m_companyDeferred) {
        m_companyPreview->setText(
            "No company attached yet.\n\nThis is a valid intermediate save state; the company wizard can be opened later.");
    } else {
        const QString company = m_companyName ? m_companyName->text().trimmed() : QString();
        const QString type = m_companyType ? m_companyType->currentText() : QString();
        const QString headquarters = m_companyAirport ? m_companyAirport->currentText() : QString();
        const QString slogan = m_companySlogan ? m_companySlogan->text().trimmed() : QString();

        m_companyPreview->setText(QString("%1\n%2\nHQ: %3\n\"%4\"")
                                      .arg(company, type, headquarters, slogan));
    }

    if (m_mockSaveState && m_createMockSaveButton) {
        m_mockSaveState->setText(QString(
            "READY TO STAGE\nPilot profile ready. Company profile %1.\n\n"
            "This is a UI-only preview; no database is connected.")
            .arg(m_companyDeferred ? "will be deferred" : "is ready"));
        m_createMockSaveButton->setText("Create mock save");
        m_createMockSaveButton->setEnabled(true);
    }
}
