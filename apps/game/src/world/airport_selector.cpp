#include "airport_selector.h"

#include "world_catalog.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QStringList>
#include <QVBoxLayout>

AirportSelector::AirportSelector(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("airportSelector");

    WorldCatalog catalog;
    m_airports = catalog.airports();

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(8);

    auto* searchRow = new QHBoxLayout();
    auto* searchLabel = new QLabel("Find a starting airport", this);
    searchLabel->setObjectName("sectionTitle");
    m_search = new QLineEdit(this);
    m_search->setPlaceholderText("Search by ident, airport, city, or country...");
    m_search->setClearButtonEnabled(true);
    searchRow->addWidget(searchLabel);
    searchRow->addStretch();
    searchRow->addWidget(m_search, 1);
    root->addLayout(searchRow);

    auto* splitterLayout = new QHBoxLayout();
    splitterLayout->setContentsMargins(0, 0, 0, 0);
    splitterLayout->setSpacing(10);

    m_table = new QTableWidget(this);
    m_table->setObjectName("gameAirportTable");
    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels({"Ident", "Airport", "City", "Country", "Role"});
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    m_table->verticalHeader()->setVisible(false);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    auto* details = new QFrame(this);
    details->setObjectName("airportDetailsPanel");
    details->setMinimumWidth(320);
    auto* detailsLayout = new QVBoxLayout(details);
    detailsLayout->setContentsMargins(14, 14, 14, 14);
    detailsLayout->setSpacing(8);

    auto* detailEyebrow = new QLabel("STARTING LOCATION", details);
    detailEyebrow->setObjectName("gameEyebrow");
    m_selectionTitle = new QLabel("No airport selected", details);
    m_selectionTitle->setObjectName("gamePanelTitle");
    m_selectionTitle->setWordWrap(true);
    m_selectionMeta = new QLabel("Select an airport to inspect its game-facing facts.", details);
    m_selectionMeta->setObjectName("mutedText");
    m_selectionMeta->setWordWrap(true);
    m_selectionFacts = new QLabel(details);
    m_selectionFacts->setObjectName("airportFacts");
    m_selectionFacts->setWordWrap(true);

    m_mapPlaceholder = new QLabel("MAP PREVIEW\nReserved for the future world map", details);
    m_mapPlaceholder->setObjectName("mapPlaceholder");
    m_mapPlaceholder->setAlignment(Qt::AlignCenter);
    m_mapPlaceholder->setMinimumHeight(120);

    detailsLayout->addWidget(detailEyebrow);
    detailsLayout->addWidget(m_selectionTitle);
    detailsLayout->addWidget(m_selectionMeta);
    detailsLayout->addSpacing(8);
    detailsLayout->addWidget(m_selectionFacts);
    detailsLayout->addStretch();
    detailsLayout->addWidget(m_mapPlaceholder);

    splitterLayout->addWidget(m_table, 3);
    splitterLayout->addWidget(details, 2);
    root->addLayout(splitterLayout, 1);

    populateRows();

    connect(m_search, &QLineEdit::textChanged,
            this, &AirportSelector::filterRows);
    connect(m_table, &QTableWidget::cellClicked,
            this, &AirportSelector::showSelectedAirport);
}

AirportOption AirportSelector::selectedAirport() const
{
    return m_selectedAirport;
}

bool AirportSelector::hasSelection() const
{
    return !m_selectedAirport.ident.isEmpty();
}

void AirportSelector::clearSelection()
{
    m_selectedAirport = {};
    m_table->clearSelection();
    m_selectionTitle->setText("No airport selected");
    m_selectionMeta->setText("Select an airport to inspect its game-facing facts.");
    m_selectionFacts->clear();
    m_mapPlaceholder->setText("MAP PREVIEW\nReserved for the future world map");
}

void AirportSelector::populateRows()
{
    m_table->setRowCount(0);
    for (const AirportOption& airport : m_airports) {
        const int row = m_table->rowCount();
        m_table->insertRow(row);
        m_table->setItem(row, 0, new QTableWidgetItem(airport.ident));
        m_table->setItem(row, 1, new QTableWidgetItem(airport.name));
        m_table->setItem(row, 2, new QTableWidgetItem(airport.city));
        m_table->setItem(row, 3, new QTableWidgetItem(airport.country));
        m_table->setItem(row, 4, new QTableWidgetItem(airport.role));
    }
}

void AirportSelector::filterRows(const QString& text)
{
    const QString needle = text.trimmed();
    for (int row = 0; row < m_table->rowCount(); ++row) {
        const QStringList values = {
            m_table->item(row, 0)->text(), m_table->item(row, 1)->text(),
            m_table->item(row, 2)->text(), m_table->item(row, 3)->text(),
            m_table->item(row, 4)->text()
        };
        bool visible = needle.isEmpty();
        for (const QString& value : values) {
            visible = visible || value.contains(needle, Qt::CaseInsensitive);
        }
        m_table->setRowHidden(row, !visible);
    }
}

void AirportSelector::showSelectedAirport(int row, int)
{
    if (row < 0 || row >= m_table->rowCount() || m_table->isRowHidden(row)) {
        return;
    }

    const QString ident = m_table->item(row, 0)->text();
    for (const AirportOption& airport : m_airports) {
        if (airport.ident == ident) {
            updateDetails(airport);
            return;
        }
    }
}

void AirportSelector::updateDetails(const AirportOption& airport)
{
    m_selectedAirport = airport;
    m_selectionTitle->setText(airport.ident + " · " + airport.name);
    m_selectionMeta->setText(airport.city + ", " + airport.country + " · " + airport.region);
    m_selectionFacts->setText(QString("Role: %1\nElevation: %2\nLongest runway: %3\nSurface: %4\nRunways: %5\nFuel: %6\nCargo parking: %7")
                                  .arg(airport.role)
                                  .arg(airport.elevation)
                                  .arg(airport.longestRunway)
                                  .arg(airport.surface)
                                  .arg(airport.runwayCount)
                                  .arg(airport.hasJetFuel ? "Jet fuel available" : "Limited fuel")
                                  .arg(airport.hasCargoParking ? "Available" : "Not recorded"));
    m_mapPlaceholder->setText(QString("MAP PREVIEW\n%1\n%2, %3")
                                  .arg(airport.ident, airport.city, airport.country));
    emit airportChanged(airport);
}
