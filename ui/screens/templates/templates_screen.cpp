#include "templates_screen.h"

#include "ui/screens/templates/pages/dashboard_page.h"
#include "ui/screens/templates/pages/data_gallery_page.h"
#include "ui/screens/templates/pages/empty_workspace_page.h"
#include "ui/screens/templates/pages/flight_plan_page.h"
#include "ui/screens/templates/pages/map_workspace_page.h"
#include "ui/screens/templates/pages/panel_lab_page.h"
#include "ui/screens/templates/pages/player_company_creation_page.h"
#include "ui/screens/templates/pages/search_details_page.h"
#include "ui/screens/templates/pages/settings_page.h"
#include "ui/screens/templates/pages/world_builder_page.h"
#include "ui/screens/templates/template_page.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

#include <iterator>

namespace {

struct TemplateDescription {
    const char* eyebrow;
    const char* title;
    const char* description;
};

constexpr TemplateDescription templateDescriptions[] = {
    {"01 / foundation", "Empty workspace",
     "A calm starting point for a new session or future workspace."},
    {"02 / master detail", "Search and details",
     "Find a record on the left and inspect it on the right."},
    {"03 / spatial workspace", "Globe / map workspace",
     "A renderer area surrounded by layers and context."},
    {"04 / workflow", "Flight-plan builder",
     "An editable route workflow with ordered legs."},
    {"05 / overview", "Dashboard",
     "Status cards, recent activity, and the next action."},
    {"06 / configuration", "Settings and preferences",
     "A structured form for application-level configuration."},
    {"07 / layout laboratory", "Windowed panel / component lab",
     "Dockable panels, tables, previews, inspectors, and consoles."},
    {"08 / presentation patterns", "Data presentation gallery",
     "The same data compared as tables, cards, trees, and more."},
    {"09 / save creation", "Pilot and company setup",
     "A complete mocked creation wizard with an optional company stage."},
    {"10 / world authoring", "World database builder",
     "Preview LNM data, edit game definitions, and generate a separate world.db."}
};

} // namespace

TemplatesScreen::TemplatesScreen(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("templatesScreen");

    m_templateStack = new QStackedWidget(this);
    m_templateStack->setObjectName("templatePages");

    m_templateStack->addWidget(makeGalleryPage());

    m_pages = {
        new EmptyWorkspacePage(m_templateStack),
        new SearchDetailsPage(m_templateStack),
        new MapWorkspacePage(m_templateStack),
        new FlightPlanPage(m_templateStack),
        new DashboardPage(m_templateStack),
        new SettingsPage(m_templateStack),
        new PanelLabPage(m_templateStack),
        new DataGalleryPage(m_templateStack),
        new PlayerCompanyCreationPage(m_templateStack),
        new WorldBuilderPage(m_templateStack)
    };

    for (int i = 0; i < m_pages.size(); ++i) {
        auto* page = m_pages.at(i);
        m_templateStack->addWidget(page);

        connect(page, &TemplatePage::backRequested,
                this, &TemplatesScreen::showGallery);
        connect(page, &TemplatePage::previousRequested,
                this, [this]() {
                    openPage(m_currentPageIndex - 1);
                });
        connect(page, &TemplatePage::nextRequested,
                this, [this]() {
                    openPage(m_currentPageIndex + 1);
                });
    }

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->addWidget(m_templateStack);

    showGallery();
}

QWidget* TemplatesScreen::makeGalleryPage()
{
    auto* page = new QWidget();
    auto* root = new QVBoxLayout(page);
    root->setContentsMargins(42, 30, 42, 30);
    root->setSpacing(18);

    auto* header = new QHBoxLayout();
    auto* titleBlock = new QVBoxLayout();
    titleBlock->setSpacing(4);

    auto* eyebrow = new QLabel("REFERENCE / TEMPLATES", page);
    eyebrow->setObjectName("pageEyebrow");
    auto* title = new QLabel("UI patterns worth reusing", page);
    title->setObjectName("pageTitle");
    auto* subtitle = new QLabel(
        "Choose a full-page example. Each page demonstrates a different way to organize the future application.",
        page);
    subtitle->setObjectName("pageSubtitle");
    subtitle->setWordWrap(true);

    titleBlock->addWidget(eyebrow);
    titleBlock->addWidget(title);
    titleBlock->addWidget(subtitle);

    auto* menuButton = new QPushButton("Back to menu", page);
    menuButton->setObjectName("secondaryButton");
    menuButton->setCursor(Qt::PointingHandCursor);
    header->addLayout(titleBlock, 1);
    header->addWidget(menuButton, 0, Qt::AlignTop);

    root->addLayout(header);

    auto* scroll = new QScrollArea(page);
    scroll->setObjectName("templateScroll");
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto* content = new QWidget(scroll);
    content->setObjectName("templateContent");
    content->setMinimumWidth(680);

    auto* contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(0, 0, 8, 12);
    contentLayout->setSpacing(24);

    auto* hero = new QFrame(content);
    hero->setObjectName("templateHero");
    auto* heroLayout = new QHBoxLayout(hero);
    heroLayout->setContentsMargins(24, 22, 24, 22);
    heroLayout->setSpacing(24);

    auto* heroCopy = new QVBoxLayout();
    heroCopy->setSpacing(6);

    auto* heroEyebrow = new QLabel("A SMALL LIBRARY OF BIG IDEAS", hero);
    heroEyebrow->setObjectName("pageEyebrow");
    auto* heroTitle = new QLabel("Start with the shape of the experience", hero);
    heroTitle->setObjectName("templateHeroTitle");
    heroTitle->setWordWrap(true);
    auto* heroDescription = new QLabel(
        "Use these pages as working references. Pick a foundation, borrow a pattern, and keep the parts that make sense for the product.",
        hero);
    heroDescription->setObjectName("pageSubtitle");
    heroDescription->setWordWrap(true);

    heroCopy->addWidget(heroEyebrow);
    heroCopy->addWidget(heroTitle);
    heroCopy->addWidget(heroDescription);

    auto* heroAction = new QPushButton("Open the blank workspace", hero);
    heroAction->setObjectName("primaryButton");
    heroAction->setCursor(Qt::PointingHandCursor);
    heroAction->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    heroCopy->addSpacing(8);
    heroCopy->addWidget(heroAction, 0, Qt::AlignLeft);

    auto* stats = new QVBoxLayout();
    stats->setSpacing(10);

    auto addStat = [hero](QVBoxLayout* layout, const QString& value, const QString& label) {
        auto* block = new QFrame(hero);
        block->setObjectName("templateStat");
        auto* blockLayout = new QVBoxLayout(block);
        blockLayout->setContentsMargins(14, 10, 14, 10);
        blockLayout->setSpacing(1);

        auto* valueLabel = new QLabel(value, block);
        valueLabel->setObjectName("templateStatValue");
        auto* labelLabel = new QLabel(label, block);
        labelLabel->setObjectName("mutedText");
        blockLayout->addWidget(valueLabel);
        blockLayout->addWidget(labelLabel);
        layout->addWidget(block);
    };

    addStat(stats, "10", "reference pages");
    addStat(stats, "03", "library sections");
    addStat(stats, "∞", "ways to combine them");

    heroLayout->addLayout(heroCopy, 1);
    heroLayout->addLayout(stats, 0);
    contentLayout->addWidget(hero);

    auto addSection = [this, content, contentLayout](const QString& title,
                                                       const QString& description,
                                                       int first,
                                                       int count) {
        auto* section = new QWidget(content);
        auto* sectionLayout = new QVBoxLayout(section);
        sectionLayout->setContentsMargins(0, 0, 0, 0);
        sectionLayout->setSpacing(8);

        auto* sectionHeader = new QHBoxLayout();
        sectionHeader->setContentsMargins(2, 0, 2, 0);
        auto* sectionTitle = new QLabel(title, section);
        sectionTitle->setObjectName("sectionTitle");
        auto* sectionDescription = new QLabel(description, section);
        sectionDescription->setObjectName("mutedText");
        sectionDescription->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        sectionDescription->setWordWrap(true);
        sectionHeader->addWidget(sectionTitle);
        sectionHeader->addWidget(sectionDescription, 1, Qt::AlignRight);
        sectionLayout->addLayout(sectionHeader);

        for (int i = first; i < first + count; ++i) {
            const auto& item = templateDescriptions[i];
            auto* row = new QFrame(section);
            row->setObjectName("templateListRow");
            row->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

            auto* rowLayout = new QHBoxLayout(row);
            rowLayout->setContentsMargins(16, 12, 16, 12);
            rowLayout->setSpacing(14);

            auto* number = new QLabel(QString("%1").arg(i + 1, 2, 10, QChar('0')), row);
            number->setObjectName("templateNumber");
            number->setAlignment(Qt::AlignCenter);
            number->setFixedWidth(34);

            auto* textLayout = new QVBoxLayout();
            textLayout->setContentsMargins(0, 0, 0, 0);
            textLayout->setSpacing(2);
            auto* meta = new QLabel(item.eyebrow, row);
            meta->setObjectName("templateRowMeta");
            auto* rowTitle = new QLabel(item.title, row);
            rowTitle->setObjectName("cardTitle");
            auto* rowDescription = new QLabel(item.description, row);
            rowDescription->setObjectName("cardDescription");
            rowDescription->setWordWrap(true);
            textLayout->addWidget(meta);
            textLayout->addWidget(rowTitle);
            textLayout->addWidget(rowDescription);

            auto* openButton = new QPushButton("Open", row);
            openButton->setObjectName("templateOpenAction");
            openButton->setCursor(Qt::PointingHandCursor);
            openButton->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);

            rowLayout->addWidget(number);
            rowLayout->addLayout(textLayout, 1);
            rowLayout->addWidget(openButton, 0, Qt::AlignVCenter);
            sectionLayout->addWidget(row);

            connect(openButton, &QPushButton::clicked,
                    this, [this, i]() {
                        openPage(i);
                    });
        }

        contentLayout->addWidget(section);
    };

    addSection("Foundations", "Start with the basic building blocks", 0, 4);
    addSection("Product surfaces", "Patterns for everyday application work", 4, 4);
    addSection("Authoring & saves", "The more complete workflows", 8, 2);

    contentLayout->addStretch();
    scroll->setWidget(content);
    root->addWidget(scroll, 1);

    connect(heroAction, &QPushButton::clicked,
            this, [this]() {
                openPage(0);
            });

    connect(menuButton, &QPushButton::clicked,
            this, &TemplatesScreen::menuRequested);
    return page;
}

void TemplatesScreen::openPage(int index)
{
    if (index < 0 || index >= m_pages.size()) {
        return;
    }

    m_currentPageIndex = index;
    m_templateStack->setCurrentWidget(m_pages.at(index));
    updatePageNavigation();
}

void TemplatesScreen::showGallery()
{
    m_currentPageIndex = -1;
    m_templateStack->setCurrentIndex(0);
}

void TemplatesScreen::updatePageNavigation()
{
    if (m_currentPageIndex < 0 || m_currentPageIndex >= m_pages.size()) {
        return;
    }

    m_pages.at(m_currentPageIndex)->setNavigationState(
        m_currentPageIndex > 0,
        m_currentPageIndex + 1 < m_pages.size(),
        QString("%1 / %2")
            .arg(m_currentPageIndex + 1, 2, 10, QChar('0'))
            .arg(m_pages.size(), 2, 10, QChar('0')));
}
