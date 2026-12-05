#include "dashboard_view.h"

#include "application/application_state.h"
#include "ui/components/mock_page_helpers.h"
#include "ui/components/summary_card.h"

#include <QHBoxLayout>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

DashboardView::DashboardView(ApplicationState* state, QWidget* parent)
    : PageView(QStringLiteral("Operations"),
               QStringLiteral("Dashboard"),
               QStringLiteral("A single view of server state, local drafts, pending changes, and recent work."),
               parent)
    , m_state(state)
{
    auto* newImport = new QPushButton(QStringLiteral("Start import"), this);
    newImport->setObjectName(QStringLiteral("primaryButton"));
    auto* reviewChanges = new QPushButton(QStringLiteral("Review changes"), this);
    reviewChanges->setObjectName(QStringLiteral("secondaryButton"));
    actionsLayout()->addWidget(reviewChanges);
    actionsLayout()->addWidget(newImport);

    auto* cards = new QHBoxLayout();
    cards->setSpacing(12);
    m_environmentCard = new SummaryCard(
        QStringLiteral("Environment"),
        QStringLiteral("Signed out"),
        QStringLiteral("Select an API environment when signing in"),
        this);
    cards->addWidget(m_environmentCard, 1);
    cards->addWidget(new SummaryCard(
        QStringLiteral("Server catalog"),
        QStringLiteral("3,227"),
        QStringLiteral("Mock active product snapshot"),
        this), 1);
    cards->addWidget(new SummaryCard(
        QStringLiteral("Draft items"),
        QStringLiteral("148"),
        QStringLiteral("12 require attention"),
        this), 1);
    cards->addWidget(new SummaryCard(
        QStringLiteral("Pending changes"),
        QStringLiteral("36"),
        QStringLiteral("28 creates · 7 updates · 1 conflict"),
        this), 1);

    auto* recent = MockPageHelpers::makeTable(
        {QStringLiteral("State"), QStringLiteral("Operation"),
         QStringLiteral("Owner"), QStringLiteral("Items"),
         QStringLiteral("Updated")},
        {{QStringLiteral("Needs review"), QStringLiteral("Greyfood December import"),
          QStringLiteral("Local user"), QStringLiteral("148"), QStringLiteral("Just now")},
         {QStringLiteral("Completed"), QStringLiteral("Product validation"),
          QStringLiteral("Local user"), QStringLiteral("3,227"), QStringLiteral("Yesterday")},
         {QStringLiteral("Draft"), QStringLiteral("Austria export preparation"),
          QStringLiteral("Local user"), QStringLiteral("82"), QStringLiteral("2 days ago")}},
        this);

    contentLayout()->addLayout(cards);
    contentLayout()->addWidget(MockPageHelpers::makeNotice(
        QStringLiteral("Mock workspace"),
        QStringLiteral("Counts and operations on this page demonstrate the intended information hierarchy; no server is connected."),
        this));
    contentLayout()->addWidget(recent, 1);

    if (m_state) {
        connect(m_state, &ApplicationState::authenticationChanged,
                this, &DashboardView::refreshSession);
        connect(newImport, &QPushButton::clicked,
                this, [this]() { m_state->setCurrentPage(PageId::Imports); });
        connect(reviewChanges, &QPushButton::clicked,
                this, [this]() { m_state->setCurrentPage(PageId::Changes); });
        refreshSession();
    }
}

void DashboardView::refreshSession()
{
    if (!m_state || !m_state->isAuthenticated()) {
        m_environmentCard->setValue(QStringLiteral("Signed out"));
        return;
    }
    m_environmentCard->setValue(m_state->session().environment);
    m_environmentCard->setDetail(m_state->session().email);
}
