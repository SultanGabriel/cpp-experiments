#pragma once

#include "world_types.h"

#include <QSqlDatabase>

class WorldRepository final {
public:
    // The repository borrows this connection; WorldDatabase must outlive it.
    explicit WorldRepository(QSqlDatabase database);

    WorldMetadata metadata(QString* error = nullptr) const;
    bool airportExists(const QString& airportId,
                       QString* error = nullptr) const;
    AirportPage queryAirports(const AirportQuery& query,
                              QString* error = nullptr) const;

private:
    QString whereClause(const AirportQuery& query) const;
    void bindAirportQuery(class QSqlQuery& sql, const AirportQuery& query) const;
    WorldAirport mapAirport(class QSqlQuery& sql) const;

    QSqlDatabase m_database;
};
