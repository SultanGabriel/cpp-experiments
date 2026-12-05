#include "summary_card.h"

#include <QLabel>
#include <QVBoxLayout>

SummaryCard::SummaryCard(const QString& label,
                         const QString& value,
                         const QString& detail,
                         QWidget* parent)
    : QFrame(parent)
{
    setObjectName(QStringLiteral("reorderSummaryCard"));
    setFrameShape(QFrame::StyledPanel);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 14, 16, 14);
    layout->setSpacing(5);

    auto* labelWidget = new QLabel(label.toUpper(), this);
    labelWidget->setObjectName(QStringLiteral("cardEyebrow"));
    m_valueLabel = new QLabel(value, this);
    m_valueLabel->setObjectName(QStringLiteral("metricValue"));
    m_detailLabel = new QLabel(detail, this);
    m_detailLabel->setObjectName(QStringLiteral("mutedText"));
    m_detailLabel->setWordWrap(true);

    layout->addWidget(labelWidget);
    layout->addWidget(m_valueLabel);
    layout->addWidget(m_detailLabel);
}

void SummaryCard::setValue(const QString& value)
{
    m_valueLabel->setText(value);
}

void SummaryCard::setDetail(const QString& detail)
{
    m_detailLabel->setText(detail);
}
