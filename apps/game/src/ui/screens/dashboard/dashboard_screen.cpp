#include "dashboard_screen.h"

#include "finance/finance_loans_page.h"
#include "finance/finance_overview_page.h"
#include "finance/finance_transactions_page.h"
#include "markets/goods_market_page.h"

#include <QButtonGroup>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QStringList>
#include <QVBoxLayout>

namespace {

QLabel* makeLabel(const QString& text, const char* objectName, QWidget* parent)
{
    auto* label = new QLabel(text, parent);
    label->setObjectName(objectName);
    return label;
}

QFrame* makeMetric(const QString& label,
                   const QString& value,
                   const QString& detail,
                   QWidget* parent)
{
    auto* frame = new QFrame(parent);
    frame->setObjectName("templateStat");
    auto* layout = new QVBoxLayout(frame);
    layout->setContentsMargins(14, 12, 14, 12);
    layout->setSpacing(4);
    layout->addWidget(makeLabel(label, "cardEyebrow", frame));
    layout->addWidget(makeLabel(value, "templateStatValue", frame));
    layout->addWidget(makeLabel(detail, "mutedText", frame));
    return frame;
}

QFrame* makeActivityPanel(QWidget* parent)
{
    auto* panel = new QFrame(parent);
    panel->setObjectName("emptyState");
    auto* layout = new QVBoxLayout(panel);
    layout->setContentsMargins(18, 18, 18, 18);
    layout->setSpacing(8);
    layout->addWidget(makeLabel("Current operation", "cardTitle", panel));
    layout->addWidget(makeLabel(
        "No active flight yet. Market activity, cargo, and financial events will "
        "appear here as the simulation grows.",
        "mutedText", panel));
    layout->addStretch();
    return panel;
}

} // namespace

DashboardScreen::DashboardScreen(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("gameDashboard");

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto* applicationBar = new QFrame(this);
    applicationBar->setObjectName("dashboardTopBar");
    auto* applicationLayout = new QHBoxLayout(applicationBar);
    applicationLayout->setContentsMargins(16, 10, 16, 10);
    applicationLayout->setSpacing(12);

    auto* brand = makeLabel("SXFS", "pageTitle", applicationBar);
    applicationLayout->addWidget(brand);
    m_saveContext = makeLabel(
        "Sultan Logistics · New operation", "mutedText", applicationBar);
    applicationLayout->addWidget(m_saveContext);
    applicationLayout->addStretch();
    m_day = makeLabel("DAY 1", "dashboardStatus", applicationBar);
    applicationLayout->addWidget(m_day);
    m_cash = makeLabel("€—", "dashboardCash", applicationBar);
    applicationLayout->addWidget(m_cash);
    applicationLayout->addWidget(makeLabel("● MSFS OFFLINE", "dashboardStatus", applicationBar));
    auto* menuButton = new QPushButton("Main menu", applicationBar);
    menuButton->setObjectName("secondaryButton");
    applicationLayout->addWidget(menuButton);
    connect(menuButton, &QPushButton::clicked, this, &DashboardScreen::exitRequested);
    root->addWidget(applicationBar);

    auto* primaryNavigation = new QFrame(this);
    primaryNavigation->setObjectName("dashboardPrimaryNav");
    auto* primaryLayout = new QHBoxLayout(primaryNavigation);
    primaryLayout->setContentsMargins(16, 7, 16, 7);
    primaryLayout->setSpacing(6);
    m_navigation = new QButtonGroup(this);
    m_navigation->setExclusive(true);

    const QStringList areas = {
        "Overview", "Markets", "Operations", "Company", "Finance"
    };
    for (int index = 0; index < areas.size(); ++index) {
        auto* button = new QPushButton(areas.at(index), primaryNavigation);
        button->setObjectName("dashboardPrimaryButton");
        button->setCheckable(true);
        button->setMinimumHeight(34);
        primaryLayout->addWidget(button);
        m_navigation->addButton(button, index);
    }
    primaryLayout->addStretch();
    root->addWidget(primaryNavigation);

    auto* contextBar = new QFrame(this);
    contextBar->setObjectName("dashboardContextBar");
    auto* contextLayout = new QHBoxLayout(contextBar);
    contextLayout->setContentsMargins(16, 7, 16, 7);
    contextLayout->addWidget(makeLabel(
        "CURRENT OPERATION  ·  No active flight", "mutedText", contextBar));
    contextLayout->addStretch();
    contextLayout->addWidget(makeLabel(
        "Save foundation ready", "dashboardStatus", contextBar));
    root->addWidget(contextBar);

    m_pages = new QStackedWidget(this);
    m_pages->setObjectName("dashboardPages");
    root->addWidget(m_pages, 1);

    m_pages->addWidget(createOverviewPage());
    addPrimaryArea(
        "Markets",
        "Find goods and aircraft available to buy or sell.",
        { {"Goods", "Browse airport markets, commodity prices, volume, stock, and history.",
            [](QWidget* parent) { return new GoodsMarketPage(parent); }},
          {"Aircraft", "Browse listings, compare aircraft, and prepare future acquisitions."} });
    addPrimaryArea(
        "Operations",
        "Manage the work your company is currently doing.",
        { {"Flights", "Current flights, starting a flight, and completed flight history."},
          {"Jobs", "Available work and simple job context for future operations."},
          {"Contracts", "Longer-running commitments and contract progress."} });
    addPrimaryArea(
        "Company",
        "Manage the aircraft, goods, facilities, and network you own.",
        { {"Fleet", "Owned aircraft, locations, hours, and operational state."},
          {"Inventory", "A company-wide view of goods across aircraft and storage."},
          {"Warehouses", "Airport storage locations and their capacity."},
          {"Facilities", "Production and other company facilities."},
          {"Network", "A later visual overview of airports, routes, and facilities."} });
    addPrimaryArea(
        "Finance",
        "Understand company cash and where the money went.",
        { {"Overview", "Cash, revenue, expenses, and the current financial period.",
            [](QWidget* parent) { return new FinanceOverviewPage(parent); }},
          {"Transactions", "Searchable operation-first financial history.",
            [](QWidget* parent) { return new FinanceTransactionsPage(parent); }},
          {"Loans", "Reserved for the later banking and working-capital feature.",
            [](QWidget* parent) { return new FinanceLoansPage(parent); }} });

    connect(m_navigation, &QButtonGroup::idClicked,
            m_pages, &QStackedWidget::setCurrentIndex);
    m_navigation->button(0)->setChecked(true);
    m_pages->setCurrentIndex(0);
}

QWidget* DashboardScreen::createOverviewPage()
{
    auto* page = new QWidget(m_pages);
    auto* root = new QVBoxLayout(page);
    root->setContentsMargins(16, 16, 16, 16);
    root->setSpacing(12);

    root->addWidget(makeLabel("Overview", "pageTitle", page));
    auto* subtitle = makeLabel(
        "What is happening in your company right now. This first pass keeps the "
        "overview useful without turning it into a wall of widgets.",
        "pageSubtitle", page);
    subtitle->setWordWrap(true);
    root->addWidget(subtitle);

    auto* metrics = new QGridLayout();
    metrics->setHorizontalSpacing(10);
    metrics->setVerticalSpacing(10);
    metrics->addWidget(makeMetric("COMPANY CASH", "€—", "Operating account", page), 0, 0);
    metrics->addWidget(makeMetric("COMPANY VALUE", "€—", "Assets and cash", page), 0, 1);
    metrics->addWidget(makeMetric("CURRENT DAY", "Day 1", "Simulation state", page), 0, 2);
    root->addLayout(metrics);

    auto* lower = new QHBoxLayout();
    lower->setSpacing(10);
    lower->addWidget(makeActivityPanel(page), 2);

    auto* alerts = new QFrame(page);
    alerts->setObjectName("emptyState");
    auto* alertsLayout = new QVBoxLayout(alerts);
    alertsLayout->setContentsMargins(18, 18, 18, 18);
    alertsLayout->setSpacing(8);
    alertsLayout->addWidget(makeLabel("Alerts and attention", "cardTitle", alerts));
    alertsLayout->addWidget(makeLabel(
        "No alerts yet. Market movements, capacity warnings, and future payment "
        "reminders will appear here.",
        "mutedText", alerts));
    alertsLayout->addStretch();
    lower->addWidget(alerts, 1);
    root->addLayout(lower, 1);

    return page;
}

void DashboardScreen::addPrimaryArea(const QString& title,
                                      const QString& subtitle,
                                      const QVector<DashboardSubpage>& subpages)
{
    m_pages->addWidget(new DashboardAreaPage(title, subtitle, subpages, m_pages));
}

void DashboardScreen::setSaveSummary(const SaveSummary& summary)
{
    m_saveContext->setText(summary.company.name + " · " + summary.metadata.saveName);
    m_day->setText(QString("DAY %1").arg(summary.metadata.currentSimulationDay));

    const double balance = summary.company.balanceMinor / 100.0;
    m_cash->setText(QString("%1 %2")
                        .arg(summary.company.currencyCode,
                             QString::number(balance, 'f', 2)));
}
