#include "airport_repository.h"


Airport Aiport::getById(int id) {

    return nullptr;
}

QVector<Airport> Aiport::search(const QString& text, int limit = 50) {
    QVector<Airport> out;


    return out;
}


QVector<Airport> AirportRepository::majorAirports(int limit)
{
    QVector<Airport> out;

    QSqlQuery q(m_db);
    q.prepare(R"SQL(
        SELECT airport_id, ident, name, city, country,
               laty, lonx, altitude,
               num_runways, num_approach, longest_runway_length
        FROM airport
        WHERE is_closed = 0
        ORDER BY longest_runway_length DESC
        LIMIT :limit
    )SQL");

    q.bindValue(":limit", limit);
    q.exec();

    while (q.next()) {
        out.push_back(mapRow(q));
    }

    return out;
}
