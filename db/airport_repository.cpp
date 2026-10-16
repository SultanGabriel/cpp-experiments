#include "airport_repository.h"

#include <QSqlQuery>
#include <QVariant>
#include <QDebug>
#include <QSqlError>

AirportRepository::AirportRepository(QSqlDatabase db)
    : m_db(std::move(db))
{
}

//Airport Airport::getById(int id) {
//
//    return nullptr;
//}
//
//QVector<Airport> Airport::search(const QString& text, int limit = 50) {
//    QVector<Airport> out;
//
//
//    return out;
//}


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

    q.bindValue(":limit", QVariant(limit));
    q.exec();

	if (!q.exec()) {
		qWarning() << "Airport query failed:" << q.lastError().text();
		return out;
	}

    while (q.next()) {
        out.push_back(mapRow(q));
    }

    return out;
}
Airport AirportRepository::mapRow(const QSqlQuery& q) const
{
    Airport a;
    a.id = q.value("airport_id").toInt();
    a.ident = q.value("ident").toString();
    a.name = q.value("name").toString();
    a.city = q.value("city").toString();
    a.country = q.value("country").toString();
    a.lat = q.value("laty").toDouble();
    a.lon = q.value("lonx").toDouble();
    a.altitudeFt = q.value("altitude").toInt();
    a.runwayCount = q.value("num_runways").toInt();
    a.approachCount = q.value("num_approach").toInt();
    a.longestRunwayLengthFt = q.value("longest_runway_length").toInt();
    return a;
}
