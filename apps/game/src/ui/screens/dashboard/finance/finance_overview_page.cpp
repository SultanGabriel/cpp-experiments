#include "finance_overview_page.h"

#include <QFrame>
#include <QGridLayout>
#include <QAbstractItemView>
#include <QHeaderView>
#include <QLabel>
#include <QTableWidget>
#include <QVector>
#include <QStringList>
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

FinanceOverviewPage::FinanceOverviewPage(QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 10, 0, 0);
    root->setSpacing(12);

    root->addWidget(makeLabel("Finance overview", "pageTitle", this));
    root->addWidget(makeLabel(
        "A compact view of cash, income, costs, and the company’s current financial period.",
        "pageSubtitle", this));

    auto* metrics = new QGridLayout();
    metrics->setHorizontalSpacing(10);
    metrics->setVerticalSpacing(10);
    metrics->addWidget(makeMetric("AVAILABLE CASH", "€84,320.00",
                                  "Operating account", this), 0, 0);
    metrics->addWidget(makeMetric("PERIOD REVENUE", "€12,420.00",
                                  "Day 8 so far", this), 0, 1);
    metrics->addWidget(makeMetric("PERIOD EXPENSES", "€7,310.00",
                                  "Recorded operations", this), 0, 2);
    metrics->addWidget(makeMetric("NET MOVEMENT", "+€5,110.00",
                                  "Before tax and financing", this), 0, 3);
    root->addLayout(metrics);

    auto* period = new QFrame(this);
    period->setObjectName("templateHero");
    auto* periodLayout = new QHBoxLayout(period);
    periodLayout->setContentsMargins(18, 16, 18, 16);
    periodLayout->setSpacing(18);

    auto* periodText = new QVBoxLayout();
    periodText->setSpacing(4);
    periodText->addWidget(makeLabel("Day 8 · Current financial period",
                                    "cardTitle", period));
    periodText->addWidget(makeLabel(
        "The engine will later calculate these values from categorized financial operations.",
        "mutedText", period));
    periodLayout->addLayout(periodText, 1);

    auto* net = makeLabel("+ 41.8%", "positiveValue", period);
    net->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    periodLayout->addWidget(net);
    root->addWidget(period);

    root->addWidget(makeLabel("Recent activity", "sectionTitle", this));
    auto* table = new QTableWidget(5, 4, this);
    table->setObjectName("gameDataTable");
    table->setHorizontalHeaderLabels({"Day", "Operation", "Category", "Amount"});
    table->setSelectionMode(QAbstractItemView::NoSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setStretchLastSection(true);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    const QVector<QStringList> rows = {
        {"8 · 14:20", "Sold medicine at EDDK", "Trade · Sale", "+€4,820.00"},
        {"8 · 12:05", "Bought food at EDKA", "Trade · Purchase", "-€1,440.00"},
        {"8 · 09:30", "Flight operating cost", "Operations", "-€420.00"},
        {"7 · 18:40", "Aircraft insurance", "Aircraft", "-€280.00"},
        {"7 · 15:10", "Sold machine parts at EHBK", "Trade · Sale", "+€2,190.00"}
    };
    for (int row = 0; row < rows.size(); ++row) {
        for (int column = 0; column < rows.at(row).size(); ++column) {
            table->setItem(row, column, new QTableWidgetItem(rows.at(row).at(column)));
        }
    }
    root->addWidget(table, 1);
}
