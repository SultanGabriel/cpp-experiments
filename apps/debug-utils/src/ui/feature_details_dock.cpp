#include "feature_details_dock.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QTextEdit>
#include <QCheckBox>

FeatureDetailsDock::FeatureDetailsDock(QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(8, 8, 8, 8);
    root->setSpacing(8);

    m_titleLabel = new QLabel("No feature selected");
    m_titleLabel->setStyleSheet("font-weight: 700; font-size: 14px;");
    m_titleLabel->setWordWrap(true);

    m_detailsText = new QTextEdit();
    m_detailsText->setReadOnly(true);
    m_detailsText->setPlainText("Select an airport, waypoint, VOR, NDB or another feature.");

    root->addWidget(m_titleLabel);
    m_followContext = new QCheckBox(tr("Follow aircraft airport context"), this);
    m_followContext->setChecked(true);
    connect(m_followContext, &QCheckBox::toggled, this, &FeatureDetailsDock::followAircraftContextChanged);
    root->addWidget(m_followContext);
    root->addWidget(m_detailsText, 1);
}

void FeatureDetailsDock::setTitleText(const QString& title)
{
    m_titleLabel->setText(title);
}

void FeatureDetailsDock::setDetailsText(const QString& details)
{
    m_detailsText->setPlainText(details);
}

void FeatureDetailsDock::clear()
{
    m_titleLabel->setText("No feature selected");
    m_detailsText->setPlainText("Select an airport, waypoint, VOR, NDB or another feature.");
}

void FeatureDetailsDock::setSections(const QVector<FeatureDetailSection>& sections)
{
    QString text;
    for (const auto& section : sections) {
        if (!text.isEmpty()) text += QStringLiteral("\n");
        text += section.title + QStringLiteral("\n");
        for (const auto& row : section.rows) {
            text += QStringLiteral("%1: %2").arg(row.label, row.value);
            if (!row.source.isEmpty()) text += QStringLiteral("  [%1]").arg(row.source);
            text += QLatin1Char('\n');
        }
    }
    m_detailsText->setPlainText(text.trimmed());
}
