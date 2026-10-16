#include "template_helpers.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QHeaderView>
#include <QLabel>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

namespace {

void addAirportRow(QTableWidget* table,
                   int row,
                   const QString& ident,
                   const QString& name,
                   const QString& country,
                   const QString& status)
{
    table->insertRow(row);
    table->setItem(row, 0, new QTableWidgetItem(ident));
    table->setItem(row, 1, new QTableWidgetItem(name));
    table->setItem(row, 2, new QTableWidgetItem(country));
    table->setItem(row, 3, new QTableWidgetItem(status));
}

} // namespace

namespace TemplateHelpers {

QFrame* makePanel(QWidget* parent)
{
    auto* panel = new QFrame(parent);
    panel->setObjectName("examplePanel");
    panel->setFrameShape(QFrame::StyledPanel);
    return panel;
}

QFrame* makeMetricCard(const QString& value,
                       const QString& label,
                       QWidget* parent)
{
    auto* card = makePanel(parent);
    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(4);

    auto* valueLabel = new QLabel(value, card);
    valueLabel->setObjectName("metricValue");
    auto* nameLabel = new QLabel(label, card);
    nameLabel->setObjectName("mutedText");

    layout->addWidget(valueLabel);
    layout->addWidget(nameLabel);
    return card;
}

QTableWidget* makeAirportTable(QWidget* parent)
{
    auto* table = new QTableWidget(parent);
    table->setObjectName("exampleTable");
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"Ident", "Airport", "Country", "Status"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    addAirportRow(table, 0, "EDDF", "Frankfurt Main", "Germany", "Operational");
    addAirportRow(table, 1, "EGLL", "London Heathrow", "United Kingdom", "Operational");
    addAirportRow(table, 2, "KJFK", "John F. Kennedy", "United States", "Operational");
    addAirportRow(table, 3, "LOWW", "Vienna International", "Austria", "Operational");
    return table;
}

} // namespace TemplateHelpers
