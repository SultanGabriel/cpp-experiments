#include "finance_transactions_page.h"

#include <QAbstractItemView>
#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QStringList>
#include <QTableWidget>
#include <QVector>
#include <QVBoxLayout>

namespace {

QLabel* makeLabel(const QString& text, const char* objectName, QWidget* parent)
{
    auto* label = new QLabel(text, parent);
    label->setObjectName(objectName);
    return label;
}

} // namespace

FinanceTransactionsPage::FinanceTransactionsPage(QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 10, 0, 0);
    root->setSpacing(12);

    root->addWidget(makeLabel("Transactions", "pageTitle", this));
    root->addWidget(makeLabel(
        "Operation-first financial history. Every row will later point back to a market, flight, or company operation.",
        "pageSubtitle", this));

    auto* filters = new QHBoxLayout();
    filters->setSpacing(8);
    auto* search = new QLineEdit(this);
    search->setPlaceholderText("Search operations...");
    filters->addWidget(search, 1);

    auto* category = new QComboBox(this);
    category->addItems({"All categories", "Trade", "Operations", "Aircraft", "Company"});
    filters->addWidget(category);

    auto* period = new QComboBox(this);
    period->addItems({"Current day", "Last 7 days", "All history"});
    period->setCurrentIndex(1);
    filters->addWidget(period);

    auto* exportButton = new QPushButton("Export", this);
    exportButton->setObjectName("secondaryButton");
    exportButton->setToolTip("Mock control; export will be implemented with the finance service.");
    filters->addWidget(exportButton);
    root->addLayout(filters);

    m_table = new QTableWidget(7, 6, this);
    m_table->setObjectName("gameDataTable");
    m_table->setHorizontalHeaderLabels({
        "Simulation time", "Operation", "Location", "Category", "Reference", "Amount"
    });
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->verticalHeader()->setVisible(false);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    const QVector<QStringList> rows = {
        {"Day 8 · 14:20", "Sold medicine", "EDDK", "Trade · Sale", "SALE-1843", "+€4,820.00"},
        {"Day 8 · 12:05", "Bought food", "EDKA", "Trade · Purchase", "BUY-1842", "-€1,440.00"},
        {"Day 8 · 09:30", "Flight operating cost", "EDKA → EDDK", "Operations", "FLIGHT-031", "-€420.00"},
        {"Day 7 · 18:40", "Aircraft insurance", "D-FSX1", "Aircraft", "AIR-002", "-€280.00"},
        {"Day 7 · 15:10", "Sold machine parts", "EHBK", "Trade · Sale", "SALE-1841", "+€2,190.00"},
        {"Day 6 · 10:00", "Company registration", "EDKA", "Company", "COMP-001", "-€1,200.00"},
        {"Day 1 · 08:00", "Starting capital", "EDKA", "Company · Funding", "INIT-001", "+€100,000.00"}
    };
    for (int row = 0; row < rows.size(); ++row) {
        for (int column = 0; column < rows.at(row).size(); ++column) {
            m_table->setItem(row, column, new QTableWidgetItem(rows.at(row).at(column)));
        }
    }
    root->addWidget(m_table, 1);

    auto* detailPanel = new QFrame(this);
    detailPanel->setObjectName("emptyState");
    auto* detailLayout = new QVBoxLayout(detailPanel);
    detailLayout->setContentsMargins(16, 12, 16, 12);
    detailLayout->setSpacing(4);
    detailLayout->addWidget(makeLabel("Selected transaction", "cardEyebrow", detailPanel));
    m_detail = makeLabel("Select a transaction to inspect its mocked details.",
                         "mutedText", detailPanel);
    m_detail->setWordWrap(true);
    detailLayout->addWidget(m_detail);
    root->addWidget(detailPanel);

    connect(m_table, &QTableWidget::itemSelectionChanged,
            this, &FinanceTransactionsPage::updateSelection);
    m_table->selectRow(0);
}

void FinanceTransactionsPage::updateSelection()
{
    const int row = m_table->currentRow();
    if (row < 0) {
        m_detail->setText("Select a transaction to inspect its mocked details.");
        return;
    }

    m_detail->setText(QString("%1 · %2 · %3 · %4\n"
                              "This is presentation-only mock data; the future finance service will resolve the full operation graph.")
                          .arg(m_table->item(row, 1)->text(),
                               m_table->item(row, 2)->text(),
                               m_table->item(row, 4)->text(),
                               m_table->item(row, 5)->text()));
}
