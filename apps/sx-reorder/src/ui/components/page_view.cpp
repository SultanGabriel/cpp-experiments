#include "page_view.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

PageView::PageView(const QString& eyebrow,
                   const QString& title,
                   const QString& description,
                   QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("reorderPage"));

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(28, 24, 28, 24);
    rootLayout->setSpacing(18);

    auto* headerLayout = new QHBoxLayout();
    headerLayout->setContentsMargins(0, 0, 0, 0);
    headerLayout->setSpacing(18);

    auto* headingLayout = new QVBoxLayout();
    headingLayout->setContentsMargins(0, 0, 0, 0);
    headingLayout->setSpacing(5);

    auto* eyebrowLabel = new QLabel(eyebrow.toUpper(), this);
    eyebrowLabel->setObjectName(QStringLiteral("pageEyebrow"));
    auto* titleLabel = new QLabel(title, this);
    titleLabel->setObjectName(QStringLiteral("pageTitle"));
    auto* descriptionLabel = new QLabel(description, this);
    descriptionLabel->setObjectName(QStringLiteral("pageSubtitle"));
    descriptionLabel->setWordWrap(true);

    headingLayout->addWidget(eyebrowLabel);
    headingLayout->addWidget(titleLabel);
    headingLayout->addWidget(descriptionLabel);
    headerLayout->addLayout(headingLayout, 1);

    m_actionsLayout = new QHBoxLayout();
    m_actionsLayout->setContentsMargins(0, 0, 0, 0);
    m_actionsLayout->setSpacing(8);
    m_actionsLayout->setAlignment(Qt::AlignTop | Qt::AlignRight);
    headerLayout->addLayout(m_actionsLayout);

    m_contentLayout = new QVBoxLayout();
    m_contentLayout->setContentsMargins(0, 0, 0, 0);
    m_contentLayout->setSpacing(14);

    rootLayout->addLayout(headerLayout);
    rootLayout->addLayout(m_contentLayout, 1);
}

QVBoxLayout* PageView::contentLayout() const noexcept
{
    return m_contentLayout;
}

QHBoxLayout* PageView::actionsLayout() const noexcept
{
    return m_actionsLayout;
}
