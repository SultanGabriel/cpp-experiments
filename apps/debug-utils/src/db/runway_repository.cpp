#include "runway_repository.h"

#include <QSqlQuery>


QVector<Runway> RunwayRepository::forAirport(int airportId)
{
    QVector<Runway> out;

    QSqlQuery q(m_db);
    q.prepare(R"SQL(
        SELECT
            r.runway_id,
            r.airport_id,
            r.surface,
            r.length,
            r.width,
            r.primary_laty,
            r.primary_lonx,
            r.secondary_laty,
            r.secondary_lonx,
            p.name AS primary_name,
            s.name AS secondary_name
        FROM runway r
        LEFT JOIN runway_end p ON p.runway_end_id = r.primary_end_id
        LEFT JOIN runway_end s ON s.runway_end_id = r.secondary_end_id
        WHERE r.airport_id = :airportId
    )SQL");

    q.bindValue(":airportId", airportId);
    q.exec();

    while (q.next()) {
        Runway r;
        r.id = q.value("runway_id").toInt();
        r.airportId = q.value("airport_id").toInt();
        r.surface = q.value("surface").toString();
        r.lengthFt = q.value("length").toDouble();
        r.widthFt = q.value("width").toDouble();
        r.primaryLat = q.value("primary_laty").toDouble();
        r.primaryLon = q.value("primary_lonx").toDouble();
        r.secondaryLat = q.value("secondary_laty").toDouble();
        r.secondaryLon = q.value("secondary_lonx").toDouble();
        r.primaryName = q.value("primary_name").toString();
        r.secondaryName = q.value("secondary_name").toString();

        out.push_back(r);
    }

    return out;
}
