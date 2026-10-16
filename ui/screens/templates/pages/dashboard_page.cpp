#include "dashboard_page.h"

#include "ui/components/widget_helpers.h"

#include <QGridLayout>
#include <QLabel>
#include <QListWidget>
#include <QVBoxLayout>

DashboardPage::DashboardPage(QWidget* parent)
    : TemplatePage(
          "05 / overview",
          "Dashboard",
          "A landing screen for useful status, summaries, recent activity, and the next action.",
          parent)
{
    auto* metrics = new QGridLayout();
    metrics->setHorizontalSpacing(12);
    metrics->addWidget(TemplateHelpers::makeMetricCard("3,000", "Airports loaded", this), 0, 0);
    metrics->addWidget(TemplateHelpers::makeMetricCard("12", "Recent routes", this), 0, 1);
    metrics->addWidget(TemplateHelpers::makeMetricCard("4", "Active layers", this), 0, 2);
    metrics->addWidget(TemplateHelpers::makeMetricCard("Ready", "Renderer status", this), 0, 3);

    auto* activity = TemplateHelpers::makePanel(this);
    auto* activityLayout = new QVBoxLayout(activity);
    activityLayout->addWidget(new QLabel("Recent activity", activity));
    auto* activityList = new QListWidget(activity);
    activityList->addItems({
        "Database loaded: little_navmap_msfs24.sqlite",
        "Airport overlay refreshed",
        "Flight plan template opened",
        "Debug render controls changed"
    });
    activityLayout->addWidget(activityList);

    contentLayout()->addLayout(metrics);
    contentLayout()->addWidget(activity, 1);
}
