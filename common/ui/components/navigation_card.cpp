#include "navigation_card.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

NavigationCard::NavigationCard(const QString& eyebrow,
                               const QString& title,
                               const QString& description,
                               const QString& actionText,
                               QWidget* parent)
    : QFrame(parent)
{
    setObjectName("navigationCard");
    setFrameShape(QFrame::StyledPanel);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(22, 20, 22, 20);
    layout->setSpacing(10);

    auto* eyebrowLabel = new QLabel(eyebrow.toUpper(), this);
    eyebrowLabel->setObjectName("cardEyebrow");

    auto* titleLabel = new QLabel(title, this);
    titleLabel->setObjectName("cardTitle");
    titleLabel->setWordWrap(true);

    auto* descriptionLabel = new QLabel(description, this);
    descriptionLabel->setObjectName("cardDescription");
    descriptionLabel->setWordWrap(true);
    descriptionLabel->setMinimumHeight(42);

    auto* action = new QPushButton(actionText, this);
    action->setObjectName("cardAction");
    action->setCursor(Qt::PointingHandCursor);
    action->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);

    layout->addWidget(eyebrowLabel);
    layout->addWidget(titleLabel);
    layout->addWidget(descriptionLabel);
    layout->addStretch();
    layout->addWidget(action, 0, Qt::AlignLeft);

    connect(action, &QPushButton::clicked, this, &NavigationCard::activated);
}
