#pragma once

#include "world/world_types.h"

#include <QVector>
#include <QWidget>

class QLabel;
class QLineEdit;
class QTableWidget;
class WorldRepository;

class AirportSelector final : public QWidget {
    Q_OBJECT

public:
    explicit AirportSelector(WorldRepository* repository,
                             const QString& sourceError = {},
                             QWidget* parent = nullptr);

    WorldAirport selectedAirport() const;
    bool hasSelection() const;
    void clearSelection();
    void selectFirstAirport();

signals:
    void airportChanged(const WorldAirport& airport);

private:
    void reloadAirports(const QString& searchText = {});
    void populateRows(const AirportPage& page);
    void showSelectedAirport(int row, int column);
    void updateDetails(const WorldAirport& airport);

    WorldRepository* m_repository = nullptr;
    QVector<WorldAirport> m_airports;
    WorldAirport m_selectedAirport;
    QLineEdit* m_search = nullptr;
    QTableWidget* m_table = nullptr;
    QLabel* m_sourceStatus = nullptr;
    QLabel* m_selectionTitle = nullptr;
    QLabel* m_selectionMeta = nullptr;
    QLabel* m_selectionFacts = nullptr;
    QLabel* m_mapPlaceholder = nullptr;
};
