#include "world_repository.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QtGlobal>

#include <utility>

WorldRepository::WorldRepository(QSqlDatabase database)
    : m_database(std::move(database))
{
}

WorldMetadata WorldRepository::metadata(QString* error) const
{
    // FIXME {SX-TASK}: Validate the schema/content version before exposing
    // this world to gameplay or save creation.
    WorldMetadata result;
    QSqlQuery sql(m_database);
    if (!sql.exec(R"SQL(
        SELECT world_id, schema_version, content_version, source_version, created_at
        FROM world_metadata
        WHERE id = 1
    )SQL") || !sql.next()) {
        if (error) {
            *error = sql.lastError().text();
        }
        return result;
    }

    result.worldId = sql.value("world_id").toString();
    result.schemaVersion = sql.value("schema_version").toInt();
    result.contentVersion = sql.value("content_version").toString();
    result.sourceVersion = sql.value("source_version").toString();
    result.createdAt = sql.value("created_at").toLongLong();
    return result;
}

bool WorldRepository::airportExists(const QString& airportId, QString* error) const
{
    QSqlQuery sql(m_database);
    sql.prepare(R"SQL(
        SELECT 1
        FROM airport
        WHERE id = :airportId
          AND is_closed = 0
        LIMIT 1
    )SQL");
    sql.bindValue(":airportId", airportId);
    if (!sql.exec()) {
        if (error) {
            *error = sql.lastError().text();
        }
        return false;
    }
    return sql.next();
}

AirportPage WorldRepository::queryAirports(const AirportQuery& query,
                                           QString* error) const
{
    AirportPage result;
    result.queryOffset = qMax(0, query.offset);

    const QString where = whereClause(query);

    // Pagination needs two queries: one for the total and one for the page.
    // The count query never loads airport rows into memory.
    QSqlQuery countSql(m_database);
    if (!countSql.prepare("SELECT COUNT(*) FROM airport a" + where)) {
        if (error) {
            *error = countSql.lastError().text();
        }
        return result;
    }
    bindAirportQuery(countSql, query);
    if (!countSql.exec() || !countSql.next()) {
        if (error) {
            *error = countSql.lastError().text();
        }
        return result;
    }
    result.totalCount = countSql.value(0).toInt();

    QSqlQuery dataSql(m_database);
    const QString dataStatement = R"SQL(
        SELECT
            a.id, a.ident, a.icao, a.iata,
            a.name, a.city, a.country, a.region,
            a.lat, a.lon, a.altitude_ft,
            a.runway_count, a.longest_runway_length_ft,
            a.longest_runway_surface,
            a.parking_gate_count, a.parking_cargo_count,
            a.communication_count,
            a.has_jetfuel, a.parking_cargo_count > 0,
            a.is_military, a.is_addon,
            COALESCE(p.airport_role, ''),
            COALESCE(p.airport_class, ''),
            COALESCE(p.game_fit_score, 0),
            COALESCE(p.game_fit_band, '')
        FROM airport a
        LEFT JOIN airport_profile p ON p.airport_id = a.id
    )SQL" + where + R"SQL(
        ORDER BY COALESCE(p.game_fit_score, 0) DESC, a.ident COLLATE NOCASE
        LIMIT :limit OFFSET :offset
    )SQL";

    if (!dataSql.prepare(dataStatement)) {
        if (error) {
            *error = dataSql.lastError().text();
        }
        return result;
    }
    bindAirportQuery(dataSql, query);
    dataSql.bindValue(":limit", qBound(1, query.limit, 500));
    dataSql.bindValue(":offset", result.queryOffset);

    if (!dataSql.exec()) {
        if (error) {
            *error = dataSql.lastError().text();
        }
        return result;
    }

    while (dataSql.next()) {
        result.airports.push_back(mapAirport(dataSql));
    }
    return result;
}

QString WorldRepository::whereClause(const AirportQuery& query) const
{
    QString where = " WHERE 1 = 1";
    if (!query.includeClosed) {
        where += " AND a.is_closed = 0";
    }
    if (!query.searchText.trimmed().isEmpty()) {
        where += " AND (a.ident LIKE :search COLLATE NOCASE"
                 " OR a.icao LIKE :search COLLATE NOCASE"
                 " OR a.name LIKE :search COLLATE NOCASE"
                 " OR a.city LIKE :search COLLATE NOCASE"
                 " OR a.country LIKE :search COLLATE NOCASE)";
    }
    return where;
}

void WorldRepository::bindAirportQuery(QSqlQuery& sql,
                                       const AirportQuery& query) const
{
    if (!query.searchText.trimmed().isEmpty()) {
        sql.bindValue(":search", "%" + query.searchText.trimmed() + "%");
    }
}

WorldAirport WorldRepository::mapAirport(QSqlQuery& sql) const
{
    WorldAirport airport;
    airport.id = sql.value(0).toString();
    airport.ident = sql.value(1).toString();
    airport.icao = sql.value(2).toString();
    airport.iata = sql.value(3).toString();
    airport.name = sql.value(4).toString();
    airport.city = sql.value(5).toString();
    airport.country = sql.value(6).toString();
    airport.region = sql.value(7).toString();
    airport.latitude = sql.value(8).toDouble();
    airport.longitude = sql.value(9).toDouble();
    airport.altitudeFt = sql.value(10).toInt();
    airport.runwayCount = sql.value(11).toInt();
    airport.longestRunwayLengthFt = sql.value(12).toInt();
    airport.longestRunwaySurface = sql.value(13).toString();
    airport.parkingGateCount = sql.value(14).toInt();
    airport.parkingCargoCount = sql.value(15).toInt();
    airport.communicationCount = sql.value(16).toInt();
    airport.hasJetFuel = sql.value(17).toInt() != 0;
    airport.hasCargoParking = sql.value(18).toInt() != 0;
    airport.isMilitary = sql.value(19).toInt() != 0;
    airport.isAddon = sql.value(20).toInt() != 0;
    airport.airportRole = sql.value(21).toString();
    airport.airportClass = sql.value(22).toString();
    airport.gameFitScore = sql.value(23).toInt();
    airport.gameFitBand = sql.value(24).toString();
    return airport;
}
