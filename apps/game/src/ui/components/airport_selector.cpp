#include "airport_selector.h"

#include "world/world_repository.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

AirportSelector::AirportSelector(WorldRepository* repository,
                                 const QString& sourceError,
                                 QWidget* parent)
    : QWidget(parent),
      m_repository(repository)
{
    setObjectName("airportSelector");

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

    m_sourceStatus = new QLabel(this);
    m_sourceStatus->setObjectName("mutedText");
    m_sourceStatus->setWordWrap(true);
    root->addWidget(m_sourceStatus);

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

    if (m_repository) {
        reloadAirports();
    } else {
        m_sourceStatus->setText(sourceError.isEmpty()
                                    ? "World database is unavailable."
                                    : "World database unavailable: " + sourceError);
        m_selectionMeta->setText("No airport data could be loaded from world.db.");
    }

    connect(m_search, &QLineEdit::textChanged,
            this, &AirportSelector::reloadAirports);
    connect(m_table, &QTableWidget::cellClicked,
            this, &AirportSelector::showSelectedAirport);
}

WorldAirport AirportSelector::selectedAirport() const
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

void AirportSelector::selectFirstAirport()
{
    if (m_airports.isEmpty()) {
        return;
    }

    m_table->selectRow(0);
    updateDetails(m_airports.first());
}

void AirportSelector::reloadAirports(const QString& searchText)
{
    if (!m_repository) {
        return;
    }

    m_selectedAirport = {};
    m_selectionTitle->setText("No airport selected");
    m_selectionMeta->setText("Select an airport to inspect its game-facing facts.");
    m_selectionFacts->clear();
    m_mapPlaceholder->setText("MAP PREVIEW\nReserved for the future world map");

    AirportQuery query;
    query.searchText = searchText;
    query.limit = 100;
    query.offset = 0;

    QString error;
    const AirportPage page = m_repository->queryAirports(query, &error);
    if (!error.isEmpty()) {
        m_airports.clear();
        m_table->setRowCount(0);
        m_sourceStatus->setText("Could not query world.db: " + error);
        m_selectionMeta->setText("The airport query failed.");
        return;
    }

    populateRows(page);
    m_sourceStatus->setText(QString("Loaded %1 of %2 airports from world.db.")
                                .arg(page.airports.size())
                                .arg(page.totalCount));
}

void AirportSelector::populateRows(const AirportPage& page)
{
    m_airports = page.airports;
    m_table->setRowCount(0);
    for (int index = 0; index < m_airports.size(); ++index) {
        const WorldAirport& airport = m_airports.at(index);
        const int row = m_table->rowCount();
        m_table->insertRow(row);
        auto* identItem = new QTableWidgetItem(airport.ident);
        identItem->setData(Qt::UserRole, index);
        m_table->setItem(row, 0, identItem);
        m_table->setItem(row, 1, new QTableWidgetItem(airport.name));
        m_table->setItem(row, 2, new QTableWidgetItem(airport.city));
        m_table->setItem(row, 3, new QTableWidgetItem(airport.country));
        m_table->setItem(row, 4, new QTableWidgetItem(airport.airportRole));
    }
}

void AirportSelector::showSelectedAirport(int row, int)
{
    if (row < 0 || row >= m_table->rowCount() || m_table->isRowHidden(row)) {
        return;
    }

    const int index = m_table->item(row, 0)->data(Qt::UserRole).toInt();
    if (index >= 0 && index < m_airports.size()) {
        updateDetails(m_airports.at(index));
    }
}

void AirportSelector::updateDetails(const WorldAirport& airport)
{
    m_selectedAirport = airport;
    m_selectionTitle->setText(airport.ident + " · " + airport.name);
    m_selectionMeta->setText(airport.city + ", " + airport.country + " · " + airport.region);
    m_selectionFacts->setText(QString("Role: %1\nClass: %2\nGame fit: %3 (%4)\nElevation: %5 ft\nLongest runway: %6 ft\nSurface: %7\nRunways: %8\nFuel: %9\nCargo parking: %10")
                                  .arg(airport.airportRole)
                                  .arg(airport.airportClass)
                                  .arg(airport.gameFitScore)
                                  .arg(airport.gameFitBand)
                                  .arg(airport.altitudeFt)
                                  .arg(airport.longestRunwayLengthFt)
                                  .arg(airport.longestRunwaySurface)
                                  .arg(airport.runwayCount)
                                  .arg(airport.hasJetFuel ? "Jet fuel available" : "Limited fuel")
                                  .arg(airport.hasCargoParking ? "Available" : "Not recorded"));
    m_mapPlaceholder->setText(QString("MAP PREVIEW\n%1\n%2, %3")
                                  .arg(airport.ident, airport.city, airport.country));
    emit airportChanged(airport);
}
