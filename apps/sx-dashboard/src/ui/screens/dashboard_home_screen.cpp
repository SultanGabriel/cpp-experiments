#include "dashboard_home_screen.h"

#include <QLabel>
#include <QVBoxLayout>

DashboardHomeScreen::DashboardHomeScreen(QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("dashboardHomeScreen"));

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 32, 40, 32);
    layout->setSpacing(10);

    auto* eyebrow = new QLabel(QStringLiteral("SX WORLD SPHERE"), this);
    eyebrow->setObjectName(QStringLiteral("pageEyebrow"));

    auto* title = new QLabel(QStringLiteral("SX Dashboard"), this);
    title->setObjectName(QStringLiteral("pageTitle"));

    auto* subtitle = new QLabel(
        QStringLiteral("A clean starting point for a new SX World Sphere application."),
        this);
    subtitle->setObjectName(QStringLiteral("pageSubtitle"));
    subtitle->setWordWrap(true);

    layout->addWidget(eyebrow);
    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addStretch();
}
