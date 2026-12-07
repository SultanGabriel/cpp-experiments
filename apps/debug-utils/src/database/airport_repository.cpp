#include "airport_repository.h"

#include <QHash>
#include <QSqlQuery>
#include <QVariant>
#include <QDebug>
#include <QSqlError>
#include <QSet>
#include <QtMath>
#include <cmath>

namespace {

QString airportWhereClause(const AirportQuery& query)
{
    QString clause = " WHERE is_closed = 0";
    if (!query.text.trimmed().isEmpty()) {
        clause += " AND (ident LIKE :search COLLATE NOCASE"
                  " OR icao LIKE :search COLLATE NOCASE"
                  " OR iata LIKE :search COLLATE NOCASE"
                  " OR name LIKE :search COLLATE NOCASE"
                  " OR city LIKE :search COLLATE NOCASE"
                  " OR country LIKE :search COLLATE NOCASE"
                  " OR region LIKE :search COLLATE NOCASE)";
    }
    if (!query.ident.trimmed().isEmpty()) {
        clause += " AND ident LIKE :ident COLLATE NOCASE";
    }
    if (!query.icao.trimmed().isEmpty()) {
        clause += " AND COALESCE(NULLIF(icao, ''), ident) LIKE :icao COLLATE NOCASE";
    }
    if (!query.city.trimmed().isEmpty()) {
        clause += " AND city LIKE :city COLLATE NOCASE";
    }
    if (!query.country.trimmed().isEmpty()) {
        clause += " AND (country = :country COLLATE NOCASE"
                  " OR region = :country COLLATE NOCASE)";
    }
    if (query.selectedOnly) {
        if (query.selectedAirportIds.isEmpty()) {
            clause += " AND 0";
        } else {
            QStringList selectedIds;
            selectedIds.reserve(query.selectedAirportIds.size());
            for (const int airportId : query.selectedAirportIds) {
                selectedIds.push_back(QString::number(airportId));
            }
            clause += " AND airport_id IN (" + selectedIds.join(", ") + ")";
        }
    }
    clause += " AND num_runways >= :minRunways"
              " AND longest_runway_length >= :minLongestRunway"
              " AND num_approach >= :minApproaches";
    return clause;
}

void bindAirportQuery(QSqlQuery& query, const AirportQuery& options)
{
    if (!options.text.trimmed().isEmpty()) {
        query.bindValue(":search", "%" + options.text.trimmed() + "%");
    }
    if (!options.ident.trimmed().isEmpty()) {
        query.bindValue(":ident", "%" + options.ident.trimmed() + "%");
    }
    if (!options.icao.trimmed().isEmpty()) {
        query.bindValue(":icao", "%" + options.icao.trimmed() + "%");
    }
    if (!options.city.trimmed().isEmpty()) {
        query.bindValue(":city", "%" + options.city.trimmed() + "%");
    }
    if (!options.country.trimmed().isEmpty()) {
        query.bindValue(":country", options.country.trimmed());
    }
    query.bindValue(":minRunways", options.minRunways);
    query.bindValue(":minLongestRunway", options.minLongestRunway);
    query.bindValue(":minApproaches", options.minApproaches);
}

QString airportSortColumn(const QString& sortKey)
{
    static const QHash<QString, QString> columns = {
        {"id", "airport_id"},
        {"ident", "ident"},
        {"icao", "COALESCE(NULLIF(icao, ''), ident)"},
        {"iata", "iata"},
        {"name", "name"},
        {"city", "city"},
        {"country", "country"},
        {"region", "region"},
        {"altitude", "altitude"},
        {"runways", "num_runways"},
        {"hard_runways", "num_runway_hard"},
        {"soft_runways", "num_runway_soft"},
        {"water_runways", "num_runway_water"},
        {"longest_runway", "longest_runway_length"},
        {"surface", "longest_runway_surface"},
        {"approaches", "num_approach"},
        {"gates", "num_parking_gate"},
        {"ramps", "num_parking_ga_ramp"},
        {"cargo", "num_parking_cargo"},
        {"helipads", "num_helipad"},
        {"jetways", "num_jetway"},
        {"rating", "rating"},
        {"fuel", "(has_avgas + has_jetfuel)"},
        {"latitude", "laty"},
        {"longitude", "lonx"},
        {"military", "is_military"},
        {"addon", "is_addon"},
        {"tower", "has_tower_object"}
    };
    return columns.value(sortKey, QStringLiteral("ident"));
}

const char* airportSelectColumns()
{
    return "airport_id, ident, icao, iata, faa, local, name, city, state, "
           "country, region, laty, lonx, altitude, "
           "num_runways, num_runway_hard, num_runway_soft, num_runway_water, "
           "num_runway_light, num_runway_end_closed, num_runway_end_vasi, "
           "num_runway_end_als, num_runway_end_ils, "
           "num_approach, longest_runway_length, longest_runway_width, "
           "longest_runway_heading, longest_runway_surface, "
           "num_parking_gate, num_parking_ga_ramp, num_parking_cargo, "
           "num_parking_mil_cargo, num_parking_mil_combat, "
           "num_apron, num_taxi_path, num_helipad, num_jetway, num_starts, num_com, "
           "tower_frequency, atis_frequency, awos_frequency, asos_frequency, unicom_frequency, "
           "has_avgas, has_jetfuel, has_tower_object, is_closed, is_3d, "
           "is_military, is_addon, rating, "
           "(SELECT COUNT(*) FROM ils WHERE ils.loc_airport_ident = airport.ident) AS ils_count";
}

} // namespace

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
    q.prepare(QString("SELECT %1 FROM airport")
        .arg(QString::fromLatin1(airportSelectColumns()))
        + R"SQL(
        WHERE is_closed = 0
        ORDER BY longest_runway_length DESC
        LIMIT :limit
    )SQL");

    q.bindValue(":limit", QVariant(limit));
	if (!q.exec()) {
		qWarning() << "Airport query failed:" << q.lastError().text();
		return out;
	}

    while (q.next()) {
        out.push_back(mapRow(q));
    }

    return out;
}

QVector<Airport> AirportRepository::findByIdentifiers(const QStringList& identifiers,
                                                        QString* error)
{
    QVector<Airport> airports;
    QStringList normalized;
    QSet<QString> seen;
    for (const QString& value : identifiers) {
        const QString ident = value.trimmed().toUpper();
        if (!ident.isEmpty() && !seen.contains(ident)) {
            seen.insert(ident);
            normalized.push_back(ident);
        }
    }

    constexpr int chunkSize = 500;
    for (int offset = 0; offset < normalized.size(); offset += chunkSize) {
        const int count = qMin(chunkSize, normalized.size() - offset);
        QStringList placeholders;
        placeholders.reserve(count);
        for (int index = 0; index < count; ++index) {
            placeholders.push_back(QString(":ident%1").arg(index));
        }

        QSqlQuery query(m_db);
        const QString sql = QString("SELECT %1 FROM airport "
                                    "WHERE is_closed = 0 AND "
                                    "((ident COLLATE NOCASE) IN (%2) OR "
                                    "(COALESCE(NULLIF(icao, ''), ident) COLLATE NOCASE) IN (%2)) "
                                    "ORDER BY ident COLLATE NOCASE, airport_id ASC")
                                .arg(QString::fromLatin1(airportSelectColumns()),
                                     placeholders.join(", "));
        if (!query.prepare(sql)) {
            if (error) {
                *error = query.lastError().text();
            }
            return {};
        }
        for (int index = 0; index < count; ++index) {
            query.bindValue(placeholders.at(index), normalized.at(offset + index));
        }

        if (!query.exec()) {
            if (error) {
                *error = query.lastError().text();
            }
            return {};
        }

        while (query.next()) {
            airports.push_back(mapRow(query));
        }
    }

    return airports;
}

AirportNearestResult AirportRepository::findNearest(double latitudeDegrees, double longitudeDegrees,
                                                    double maxDistanceNm, QString* error)
{
    AirportNearestResult result;
    if (!std::isfinite(latitudeDegrees) || !std::isfinite(longitudeDegrees) || maxDistanceNm <= 0.0) return result;
    constexpr double earthNm = 3440.065;
    const double latRadius = maxDistanceNm / 60.0;
    const double minLat = qMax(-90.0, latitudeDegrees - latRadius);
    const double maxLat = qMin(90.0, latitudeDegrees + latRadius);
    const double lonRadius = qMin(180.0, maxDistanceNm / (60.0 * qMax(0.1, std::cos(qDegreesToRadians(latitudeDegrees)))));
    const double minLon = longitudeDegrees - lonRadius;
    const double maxLon = longitudeDegrees + lonRadius;
    QSqlQuery query(m_db);
    QString lonClause = (minLon < -180.0 || maxLon > 180.0)
        ? QStringLiteral("(lonx >= :minLon OR lonx <= :maxLon)")
        : QStringLiteral("lonx BETWEEN :minLon AND :maxLon");
    query.prepare(QStringLiteral("SELECT %1 FROM airport WHERE is_closed = 0 AND laty BETWEEN :minLat AND :maxLat AND %2")
                  .arg(QString::fromLatin1(airportSelectColumns()), lonClause));
    query.bindValue(QStringLiteral(":minLat"), minLat); query.bindValue(QStringLiteral(":maxLat"), maxLat);
    query.bindValue(QStringLiteral(":minLon"), std::fmod(minLon + 540.0, 360.0) - 180.0);
    query.bindValue(QStringLiteral(":maxLon"), std::fmod(maxLon + 540.0, 360.0) - 180.0);
    if (!query.exec()) { if (error) *error = query.lastError().text(); return result; }
    const double lat1 = qDegreesToRadians(latitudeDegrees), lon1 = qDegreesToRadians(longitudeDegrees);
    while (query.next()) {
        const Airport airport = mapRow(query);
        const double lat2 = qDegreesToRadians(airport.lat), lon2 = qDegreesToRadians(airport.lon);
        const double dlat = lat2 - lat1, dlon = lon2 - lon1;
        const double a = std::sin(dlat / 2) * std::sin(dlat / 2) + std::cos(lat1) * std::cos(lat2) * std::sin(dlon / 2) * std::sin(dlon / 2);
        const double distance = earthNm * 2.0 * std::atan2(std::sqrt(a), std::sqrt(1.0 - a));
        if (!result.found || distance < result.distanceNm) {
            result.found = true; result.airport = airport; result.distanceNm = distance;
            result.bearingDegrees = std::fmod(qRadiansToDegrees(std::atan2(std::sin(dlon) * std::cos(lat2), std::cos(lat1) * std::sin(lat2) - std::sin(lat1) * std::cos(lat2) * std::cos(dlon))) + 360.0, 360.0);
        }
    }
    if (result.found && result.distanceNm > maxDistanceNm) result = {};
    return result;
}

QStringList AirportRepository::distinctAirportLocations(QString* error) const
{
    QStringList locations;
    QSqlQuery query(m_db);
    query.prepare(R"SQL(
        SELECT value
        FROM (
            SELECT trim(country) AS value
            FROM airport
            WHERE is_closed = 0 AND country IS NOT NULL AND trim(country) <> ''
            UNION
            SELECT trim(region) AS value
            FROM airport
            WHERE is_closed = 0 AND region IS NOT NULL AND trim(region) <> ''
        )
        ORDER BY value COLLATE NOCASE ASC
    )SQL");

    if (!query.exec()) {
        if (error) {
            *error = query.lastError().text();
        }
        return locations;
    }

    while (query.next()) {
        locations.push_back(query.value(0).toString());
    }
    return locations;
}

Airport AirportRepository::mapRow(const QSqlQuery& q) const
{
    Airport a;
    a.id = q.value("airport_id").toInt();
    a.ident = q.value("ident").toString();
    a.icao = q.value("icao").toString();
    a.iata = q.value("iata").toString();
    a.faa = q.value("faa").toString();
    a.localCode = q.value("local").toString();
    a.name = q.value("name").toString();
    a.city = q.value("city").toString();
    a.state = q.value("state").toString();
    a.country = q.value("country").toString();
    a.region = q.value("region").toString();
    a.lat = q.value("laty").toDouble();
    a.lon = q.value("lonx").toDouble();
    a.altitudeFt = q.value("altitude").toInt();
    a.runwayCount = q.value("num_runways").toInt();
    a.hardRunwayCount = q.value("num_runway_hard").toInt();
    a.softRunwayCount = q.value("num_runway_soft").toInt();
    a.waterRunwayCount = q.value("num_runway_water").toInt();
    a.runwayLightCount = q.value("num_runway_light").toInt();
    a.runwayEndClosedCount = q.value("num_runway_end_closed").toInt();
    a.runwayEndVasiCount = q.value("num_runway_end_vasi").toInt();
    a.runwayEndAlsCount = q.value("num_runway_end_als").toInt();
    a.runwayEndIlsCount = q.value("num_runway_end_ils").toInt();
    a.approachCount = q.value("num_approach").toInt();
    a.longestRunwayLengthFt = q.value("longest_runway_length").toInt();
    a.longestRunwayWidthFt = q.value("longest_runway_width").toInt();
    a.longestRunwayHeading = q.value("longest_runway_heading").toDouble();
    a.longestRunwaySurface = q.value("longest_runway_surface").toString();
    a.parkingGateCount = q.value("num_parking_gate").toInt();
    a.parkingRampCount = q.value("num_parking_ga_ramp").toInt();
    a.parkingCargoCount = q.value("num_parking_cargo").toInt();
    a.militaryCargoParkingCount = q.value("num_parking_mil_cargo").toInt();
    a.militaryCombatParkingCount = q.value("num_parking_mil_combat").toInt();
    a.apronCount = q.value("num_apron").toInt();
    a.taxiPathCount = q.value("num_taxi_path").toInt();
    a.helipadCount = q.value("num_helipad").toInt();
    a.jetwayCount = q.value("num_jetway").toInt();
    a.startCount = q.value("num_starts").toInt();
    a.communicationCount = q.value("num_com").toInt();
    a.lnmRating = q.value("rating").toInt();
    a.hasAvgas = q.value("has_avgas").toInt() != 0;
    a.hasJetFuel = q.value("has_jetfuel").toInt() != 0;
    a.hasTowerObject = q.value("has_tower_object").toInt() != 0;
    a.hasAtis = q.value("atis_frequency").toInt() != 0;
    a.hasAwos = q.value("awos_frequency").toInt() != 0;
    a.hasAsos = q.value("asos_frequency").toInt() != 0;
    a.hasUnicom = q.value("unicom_frequency").toInt() != 0;
    a.isClosed = q.value("is_closed").toInt() != 0;
    a.is3d = q.value("is_3d").toInt() != 0;
    a.isMilitary = q.value("is_military").toInt() != 0;
    a.isAddon = q.value("is_addon").toInt() != 0;
    if (a.icao.trimmed().isEmpty() && a.ident.trimmed().size() == 4) {
        a.icao = a.ident.trimmed().toUpper();
    }
    a.ilsCount = q.value("ils_count").toInt();
    return a;
}

AirportPage AirportRepository::queryPage(const AirportQuery& options, QString* error)
{
    AirportPage page;
    const int pageSize = qBound(1, options.pageSize, 2000);
    const int maxResults = qMax(1, options.maxResults);
    const int pageIndex = qMax(0, options.page);
    const int offset = pageIndex * pageSize;

    if (options.includeTotal) {
        QSqlQuery countQuery(m_db);
        const QString countSql = QString("SELECT COUNT(*) FROM airport")
            + airportWhereClause(options);
        if (!countQuery.prepare(countSql)) {
            if (error) {
                *error = countQuery.lastError().text();
            }
            return page;
        }
        bindAirportQuery(countQuery, options);
        if (!countQuery.exec() || !countQuery.next()) {
            if (error) {
                *error = countQuery.lastError().text();
            }
            return page;
        }
        page.totalCount = qMin(countQuery.value(0).toInt(), maxResults);
    }

    if (offset >= maxResults) {
        return page;
    }

    QSqlQuery dataQuery(m_db);
    const QString dataSql = QString("SELECT %1 FROM airport")
        .arg(airportSelectColumns())
        + airportWhereClause(options)
        + QString(" ORDER BY (%1) COLLATE NOCASE %2, airport_id ASC LIMIT :pageLimit OFFSET :pageOffset")
              .arg(airportSortColumn(options.sortKey),
                   options.sortDescending ? QStringLiteral("DESC") : QStringLiteral("ASC"));
    if (!dataQuery.prepare(dataSql)) {
        if (error) {
            *error = dataQuery.lastError().text();
        }
        return page;
    }

    bindAirportQuery(dataQuery, options);
    dataQuery.bindValue(":pageLimit", qMin(pageSize, maxResults - offset));
    dataQuery.bindValue(":pageOffset", offset);
    if (!dataQuery.exec()) {
        if (error) {
            *error = dataQuery.lastError().text();
        }
        return page;
    }

    page.airports.reserve(pageSize);
    while (dataQuery.next()) {
        page.airports.push_back(mapRow(dataQuery));
    }
    return page;
}
