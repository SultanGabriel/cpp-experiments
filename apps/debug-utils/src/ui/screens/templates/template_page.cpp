#include "template_page.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

TemplatePage::TemplatePage(const QString& eyebrow,
                           const QString& title,
                           const QString& description,
                           QWidget* parent)
    : QWidget(parent)
{
    setObjectName("templatePage");

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(36, 28, 36, 30);
    root->setSpacing(12);

    auto* header = new QHBoxLayout();
    auto* titleBlock = new QVBoxLayout();
    titleBlock->setSpacing(4);

    auto* eyebrowLabel = new QLabel(eyebrow.toUpper(), this);
    eyebrowLabel->setObjectName("pageEyebrow");
    auto* titleLabel = new QLabel(title, this);
    titleLabel->setObjectName("pageTitle");
    auto* descriptionLabel = new QLabel(description, this);
    descriptionLabel->setObjectName("pageSubtitle");
    descriptionLabel->setWordWrap(true);

    titleBlock->addWidget(eyebrowLabel);
    titleBlock->addWidget(titleLabel);
    titleBlock->addWidget(descriptionLabel);

    auto* navigation = new QHBoxLayout();
    navigation->setSpacing(6);
    auto* backButton = new QPushButton("All templates", this);
    backButton->setObjectName("secondaryButton");
    m_previousButton = new QPushButton("Previous", this);
    m_previousButton->setObjectName("secondaryButton");
    m_nextButton = new QPushButton("Next", this);
    m_nextButton->setObjectName("primaryButton");
    m_pageIndicator = new QLabel(this);
    m_pageIndicator->setObjectName("mutedText");
    m_pageIndicator->setAlignment(Qt::AlignCenter);

    navigation->addWidget(backButton);
    navigation->addSpacing(8);
    navigation->addWidget(m_previousButton);
    navigation->addWidget(m_pageIndicator);
    navigation->addWidget(m_nextButton);

    header->addLayout(titleBlock, 1);
    header->addLayout(navigation, 0);

    auto* body = new QWidget(this);
    m_contentLayout = new QVBoxLayout(body);
    m_contentLayout->setContentsMargins(0, 14, 0, 0);
    m_contentLayout->setSpacing(12);

    root->addLayout(header);
    root->addWidget(body, 1);

    connect(backButton, &QPushButton::clicked,
            this, &TemplatePage::backRequested);
    connect(m_previousButton, &QPushButton::clicked,
            this, &TemplatePage::previousRequested);
    connect(m_nextButton, &QPushButton::clicked,
            this, &TemplatePage::nextRequested);
}

QVBoxLayout* TemplatePage::contentLayout() const
{
    return m_contentLayout;
}

void TemplatePage::setNavigationState(bool hasPrevious,
                                      bool hasNext,
                                      const QString& pageIndicator)
{
    m_previousButton->setEnabled(hasPrevious);
    m_nextButton->setEnabled(hasNext);
    m_pageIndicator->setText(pageIndicator);
}
