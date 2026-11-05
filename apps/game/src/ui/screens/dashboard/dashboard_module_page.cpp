#include "dashboard_module_page.h"

#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>

#include <utility>

DashboardModulePage::DashboardModulePage(QString title,
                                         QString subtitle,
                                         QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 10, 0, 0);
    root->setSpacing(10);

    auto* titleLabel = new QLabel(std::move(title), this);
    titleLabel->setObjectName("pageTitle");
    auto* subtitleLabel = new QLabel(std::move(subtitle), this);
    subtitleLabel->setObjectName("pageSubtitle");
    subtitleLabel->setWordWrap(true);

    root->addWidget(titleLabel);
    root->addWidget(subtitleLabel);

    auto* emptyState = new QFrame(this);
    emptyState->setObjectName("emptyState");
    auto* emptyLayout = new QVBoxLayout(emptyState);
    emptyLayout->setContentsMargins(16, 16, 16, 16);
    emptyLayout->setSpacing(8);

    auto* stateTitle = new QLabel("Module foundation ready", emptyState);
    stateTitle->setObjectName("cardTitle");
    auto* stateText = new QLabel(
        "This screen is intentionally empty for now. Its navigation, layout, "
        "and backend boundary are ready for the next implementation slice.",
        emptyState);
    stateText->setObjectName("mutedText");
    stateText->setWordWrap(true);

    emptyLayout->addWidget(stateTitle);
    emptyLayout->addWidget(stateText);
    emptyLayout->addStretch();
    root->addWidget(emptyState, 1);
}
