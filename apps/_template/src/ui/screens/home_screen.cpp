#include "home_screen.h"

#include <QLabel>
#include <QVBoxLayout>

AppHomeScreen::AppHomeScreen(QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("homeScreen"));

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 32, 40, 32);
    layout->setSpacing(10);

    auto* eyebrow = new QLabel(QStringLiteral("APPLICATION TEMPLATE"), this);
    eyebrow->setObjectName(QStringLiteral("pageEyebrow"));

    auto* title = new QLabel(QStringLiteral("Your application starts here"), this);
    title->setObjectName(QStringLiteral("pageTitle"));

    auto* subtitle = new QLabel(
        QStringLiteral("Replace this screen with the first feature of the new app."),
        this);
    subtitle->setObjectName(QStringLiteral("pageSubtitle"));
    subtitle->setWordWrap(true);

    layout->addWidget(eyebrow);
    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addStretch();
}
