#include "finance_loans_page.h"

#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace {

QLabel* makeLabel(const QString& text, const char* objectName, QWidget* parent)
{
    auto* label = new QLabel(text, parent);
    label->setObjectName(objectName);
    return label;
}

QFrame* makeMetric(const QString& name,
                   const QString& value,
                   const QString& detail,
                   QWidget* parent)
{
    auto* metric = new QFrame(parent);
    metric->setObjectName("templateStat");
    auto* layout = new QVBoxLayout(metric);
    layout->setContentsMargins(14, 12, 14, 12);
    layout->setSpacing(4);
    layout->addWidget(makeLabel(name, "cardEyebrow", metric));
    layout->addWidget(makeLabel(value, "templateStatValue", metric));
    layout->addWidget(makeLabel(detail, "mutedText", metric));
    return metric;
}

} // namespace

FinanceLoansPage::FinanceLoansPage(QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 10, 0, 0);
    root->setSpacing(12);

    root->addWidget(makeLabel("Loans and working capital", "pageTitle", this));
    root->addWidget(makeLabel(
        "A future finance module for controlled working capital, leasing, and repayment schedules.",
        "pageSubtitle", this));

    auto* metrics = new QGridLayout();
    metrics->setHorizontalSpacing(10);
    metrics->addWidget(makeMetric("AVAILABLE LIMIT", "€50,000.00",
                                  "Mock underwriting result", this), 0, 0);
    metrics->addWidget(makeMetric("OUTSTANDING", "€0.00",
                                  "No active facilities", this), 0, 1);
    metrics->addWidget(makeMetric("NEXT PAYMENT", "—",
                                  "Nothing scheduled", this), 0, 2);
    root->addLayout(metrics);

    auto* offer = new QFrame(this);
    offer->setObjectName("emptyState");
    auto* offerLayout = new QVBoxLayout(offer);
    offerLayout->setContentsMargins(18, 18, 18, 18);
    offerLayout->setSpacing(8);
    offerLayout->addWidget(makeLabel("Mock facility", "cardTitle", offer));
    offerLayout->addWidget(makeLabel(
        "Working capital could later bridge a purchase while keeping the operation and its finance entries linked.",
        "mutedText", offer));

    auto* actions = new QHBoxLayout();
    auto* preview = new QPushButton("Preview offer", offer);
    preview->setObjectName("secondaryButton");
    actions->addWidget(preview);
    actions->addStretch();
    m_status = makeLabel("No finance action has been executed.", "mutedText", offer);
    actions->addWidget(m_status);
    offerLayout->addLayout(actions);
    root->addWidget(offer);
    root->addStretch(1);

    connect(preview, &QPushButton::clicked, this, [this] {
        m_status->setText("Mock offer: €25,000 · 6.5% · 30 simulated days.");
    });
}
