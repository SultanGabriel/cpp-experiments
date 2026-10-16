#include "templates_screen.h"

#include "ui/components/navigation_card.h"
#include "ui/screens/templates/pages/dashboard_page.h"
#include "ui/screens/templates/pages/data_gallery_page.h"
#include "ui/screens/templates/pages/empty_workspace_page.h"
#include "ui/screens/templates/pages/flight_plan_page.h"
#include "ui/screens/templates/pages/map_workspace_page.h"
#include "ui/screens/templates/pages/panel_lab_page.h"
#include "ui/screens/templates/pages/player_company_creation_page.h"
#include "ui/screens/templates/pages/search_details_page.h"
#include "ui/screens/templates/pages/settings_page.h"
#include "ui/screens/templates/template_page.h"

#include <QGridLayout>
#include <QHBoxLayout>
#include <iterator>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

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
     "A complete mocked creation wizard with an optional company stage."}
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
        new PlayerCompanyCreationPage(m_templateStack)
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
    root->setContentsMargins(52, 42, 52, 42);
    root->setSpacing(12);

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

    auto* cards = new QGridLayout();
    cards->setContentsMargins(0, 24, 0, 0);
    cards->setHorizontalSpacing(16);
    cards->setVerticalSpacing(16);

    for (int i = 0; i < static_cast<int>(std::size(templateDescriptions)); ++i) {
        const auto& item = templateDescriptions[i];
        auto* card = new NavigationCard(
            item.eyebrow,
            item.title,
            item.description,
            "Open full page",
            page);
        cards->addWidget(card, i / 2, i % 2);
        connect(card, &NavigationCard::activated,
                this, [this, i]() {
                    openPage(i);
                });
    }

    root->addLayout(header);
    root->addLayout(cards);
    root->addStretch();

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
