#pragma once

#include "save_creation/new_save_draft.h"

#include <QVector>
#include <QWidget>

class QLabel;
class QLineEdit;
class QTableWidget;

class AirportSelector final : public QWidget {
    Q_OBJECT

public:
    explicit AirportSelector(QWidget* parent = nullptr);

    AirportOption selectedAirport() const;
    bool hasSelection() const;
    void clearSelection();

signals:
    void airportChanged(const AirportOption& airport);

private:
    void populateRows();
    void filterRows(const QString& text);
    void showSelectedAirport(int row, int column);
    void updateDetails(const AirportOption& airport);

    QVector<AirportOption> m_airports;
    AirportOption m_selectedAirport;
    QLineEdit* m_search = nullptr;
    QTableWidget* m_table = nullptr;
    QLabel* m_selectionTitle = nullptr;
    QLabel* m_selectionMeta = nullptr;
    QLabel* m_selectionFacts = nullptr;
    QLabel* m_mapPlaceholder = nullptr;
};
