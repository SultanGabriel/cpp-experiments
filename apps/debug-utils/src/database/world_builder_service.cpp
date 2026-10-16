#include "world_builder_service.h"

#include "airport_repository.h"
#include "database/sqlite_database.h"

#include <QHash>
#include <QDateTime>
#include <QFileInfo>
#include <QSet>
#include <QSqlError>
#include <QSqlQuery>
#include <QtMath>
#include <QUuid>

#include <functional>
#include <iterator>

namespace {

QString connectionName(const QString& prefix)
{
    return prefix + "_" + QUuid::createUuid().toString(QUuid::WithoutBraces);
}

quint64 stableHash(const QString& value)
{
    quint64 hash = 1469598103934665603ULL;
    const QByteArray bytes = value.toUtf8();
    for (const unsigned char byte : bytes) {
        hash ^= byte;
        hash *= 1099511628211ULL;
    }
    return hash;
}

QString worldAirportId(const Airport& airport)
{
    const QString ident = airport.ident.trimmed().toUpper();
    return ident.isEmpty() ? QString("lnm_%1").arg(airport.id) : ident;
}

struct AirportProfileData {
    QString role;
    QString airportClass;
    QString gameFitBand;
    double marketSize = 0.0;
    double cargoScore = 0.0;
    double infrastructureScore = 0.0;
    double instrumentScore = 0.0;
    double accessScore = 0.0;
    double remoteScore = 0.0;
    double logisticsScore = 0.0;
    double flightCapabilityScore = 0.0;
    double distinctivenessScore = 0.0;
    double dataCompletenessScore = 0.0;
    int gameFitScore = 0;
    bool hasHardRunway = false;
    bool hasInstrumentApproach = false;
    bool hasPrecisionApproach = false;
    bool hasVerticalGuidance = false;
};

double normalized(double value, double maximum)
{
    return qBound(0.0, maximum <= 0.0 ? 0.0 : (value / maximum) * 100.0, 100.0);
}

AirportProfileData makeAirportProfile(const Airport& airport)
{
    AirportProfileData profile;
    profile.hasHardRunway = airport.hardRunwayCount > 0;
    profile.hasInstrumentApproach = airport.approachCount > 0;
    profile.hasPrecisionApproach = airport.ilsCount > 0 || airport.runwayEndIlsCount > 0;
    profile.hasVerticalGuidance = airport.runwayEndVasiCount > 0;

    const double runwayScore = qMax(
        normalized(airport.longestRunwayLengthFt, 8000.0),
        normalized(airport.longestRunwayWidthFt, 200.0));
    const double hardSurfaceScore = profile.hasHardRunway ? 100.0 : 0.0;
    const double fuelScore = (airport.hasAvgas ? 50.0 : 0.0)
        + (airport.hasJetFuel ? 50.0 : 0.0);
    const double serviceScore = qBound(
        0.0,
        (airport.hasTowerObject ? 35.0 : 0.0)
            + normalized(airport.communicationCount, 8.0) * 0.35
            + (airport.hasUnicom ? 15.0 : 0.0)
            + (airport.hasAtis || airport.hasAwos || airport.hasAsos ? 15.0 : 0.0),
        100.0);
    profile.accessScore = qBound(
        0.0,
        runwayScore * 0.45 + hardSurfaceScore * 0.20
            + fuelScore * 0.20 + serviceScore * 0.15,
        100.0);

    const double cargoCapacity = normalized(airport.parkingCargoCount, 10.0);
    const double gateCapacity = normalized(airport.parkingGateCount, 50.0);
    const double rampCapacity = normalized(airport.parkingRampCount, 40.0);
    const double movementInfrastructure = qBound(
        0.0,
        normalized(airport.taxiPathCount, 100.0) * 0.55
            + normalized(airport.apronCount, 8.0) * 0.45,
        100.0);
    profile.logisticsScore = qBound(
        0.0,
        cargoCapacity * 0.40 + gateCapacity * 0.20 + rampCapacity * 0.15
            + normalized(airport.jetwayCount, 20.0) * 0.10
            + movementInfrastructure * 0.10
            + normalized(airport.startCount, 30.0) * 0.05,
        100.0);

    profile.instrumentScore = qBound(
        0.0,
        normalized(airport.approachCount, 20.0) * 0.35
            + normalized(airport.ilsCount, 6.0) * 0.30
            + normalized(airport.runwayEndIlsCount, 6.0) * 0.15
            + normalized(airport.runwayEndVasiCount, 12.0) * 0.10
            + normalized(airport.runwayLightCount, 8.0) * 0.10,
        100.0);
    profile.flightCapabilityScore = qBound(
        0.0,
        profile.accessScore * 0.55 + profile.instrumentScore * 0.45,
        100.0);

    profile.infrastructureScore = qBound(
        0.0,
        normalized(airport.runwayCount, 4.0) * 0.20
            + normalized(airport.taxiPathCount, 100.0) * 0.20
            + normalized(airport.apronCount, 8.0) * 0.15
            + normalized(airport.parkingGateCount + airport.parkingRampCount, 60.0) * 0.20
            + normalized(airport.communicationCount, 8.0) * 0.10
            + (airport.runwayLightCount > 0 ? 7.5 : 0.0)
            + (airport.hasTowerObject ? 7.5 : 0.0),
        100.0);
    profile.remoteScore = qBound(
        0.0,
        100.0 - profile.infrastructureScore * 0.65 - profile.accessScore * 0.35,
        100.0);
    profile.distinctivenessScore = qBound(
        0.0,
        20.0
            + (airport.waterRunwayCount > 0 ? 25.0 : 0.0)
            + (airport.softRunwayCount > 0 ? 15.0 : 0.0)
            + (airport.helipadCount > 0 ? 15.0 : 0.0)
            + (airport.isMilitary ? 15.0 : 0.0)
            + (airport.isAddon ? 10.0 : 0.0),
        100.0);

    profile.dataCompletenessScore = qBound(
        0.0,
        (airport.ident.trimmed().isEmpty() ? 0.0 : 20.0)
            + (airport.name.trimmed().isEmpty() ? 0.0 : 15.0)
            + (airport.region.trimmed().isEmpty() ? 0.0 : 10.0)
            + (airport.city.trimmed().isEmpty() ? 0.0 : 5.0)
            + (airport.country.trimmed().isEmpty() ? 0.0 : 5.0)
            + (airport.lat == 0.0 && airport.lon == 0.0 ? 0.0 : 20.0)
            + (airport.longestRunwayLengthFt > 0 ? 15.0 : 0.0)
            + (airport.runwayCount > 0 ? 10.0 : 0.0),
        100.0);

    profile.cargoScore = qBound(
        0.10,
        (cargoCapacity / 100.0) * 0.55
            + (runwayScore / 100.0) * 0.30
            + (airport.hasJetFuel ? 0.10 : 0.0)
            + (airport.hasTowerObject ? 0.05 : 0.0),
        1.0);
    profile.marketSize = qBound(
        0.25,
        0.35 + (static_cast<double>(airport.longestRunwayLengthFt) / 4500.0)
            + (static_cast<double>(airport.runwayCount) * 0.035),
        1.0);

    profile.gameFitScore = qBound(
        0,
        qRound(profile.accessScore * 0.20
               + profile.logisticsScore * 0.30
               + profile.infrastructureScore * 0.20
               + profile.flightCapabilityScore * 0.15
               + profile.distinctivenessScore * 0.10
               + profile.dataCompletenessScore * 0.05),
        100);
    if (profile.gameFitScore >= 90) {
        profile.gameFitBand = "major_logistics_hub";
    } else if (profile.gameFitScore >= 75) {
        profile.gameFitBand = "strong_game_location";
    } else if (profile.gameFitScore >= 55) {
        profile.gameFitBand = "viable_regional_location";
    } else if (profile.gameFitScore >= 30) {
        profile.gameFitBand = "specialist_or_remote_location";
    } else {
        profile.gameFitBand = "low_priority_flavour_location";
    }

    if (airport.isMilitary) {
        profile.role = "military";
    } else if (airport.helipadCount > 0 && airport.runwayCount == 0) {
        profile.role = "helicopter";
    } else if (airport.parkingCargoCount > 0 && airport.longestRunwayLengthFt >= 5000) {
        profile.role = "cargo";
    } else if (airport.parkingGateCount >= 20 || airport.jetwayCount >= 5
               || (profile.hasPrecisionApproach && airport.longestRunwayLengthFt >= 7000)) {
        profile.role = "hub";
    } else if (airport.runwayCount <= 1 && airport.longestRunwayLengthFt < 3500
               && airport.parkingGateCount == 0 && airport.parkingCargoCount == 0) {
        profile.role = "remote";
    } else if (airport.parkingGateCount > 0 || airport.parkingRampCount > 5) {
        profile.role = "regional";
    } else {
        profile.role = "general_aviation";
    }

    if (airport.longestRunwayLengthFt >= 8000 || airport.parkingGateCount >= 50
        || airport.runwayCount >= 3) {
        profile.airportClass = "major";
    } else if (airport.longestRunwayLengthFt >= 5000 || airport.parkingGateCount >= 15
               || airport.runwayCount >= 2) {
        profile.airportClass = "large";
    } else if (airport.longestRunwayLengthFt >= 3000
               || airport.parkingGateCount + airport.parkingRampCount >= 5) {
        profile.airportClass = "medium";
    } else {
        profile.airportClass = "small";
    }

    return profile;
}

QString worldProfileSelectColumns(bool hasTowerObject)
{
    return QStringLiteral(
               "a.id AS airport_id, a.source_airport_id, a.ident, a.icao, a.iata, a.name, a.city, a.state, "
               "a.country, a.region, a.lat, a.lon, a.altitude_ft, a.is_closed, a.runway_count, "
               "a.hard_runway_count, a.soft_runway_count, a.water_runway_count, a.runway_light_count, "
               "a.runway_end_closed_count, a.runway_end_vasi_count, a.runway_end_als_count, "
               "a.longest_runway_length_ft, a.longest_runway_width_ft, a.longest_runway_surface, "
               "a.approach_count, a.ils_count, a.parking_cargo_count, a.parking_gate_count, "
               "a.jetway_count, a.helipad_count, a.apron_count, a.taxi_path_count, a.start_count, "
               "a.communication_count, a.lnm_rating, a.has_avgas, a.has_jetfuel, %1, "
               "a.has_atis, a.has_awos, a.has_asos, a.has_unicom, a.is_military, a.is_addon, a.is_3d, "
               "p.airport_role, p.airport_class, p.has_hard_runway, p.has_instrument_approach, "
               "p.has_precision_approach, p.has_vertical_guidance, p.market_size, p.cargo_score, "
               "p.infrastructure_score, p.instrument_score, p.access_score, p.remote_score, "
               "p.logistics_score, p.flight_capability_score, p.distinctiveness_score, "
               "p.data_completeness_score, p.game_fit_score, p.game_fit_band, "
               "p.game_fit_version, p.profile_seed")
        .arg(hasTowerObject ? QStringLiteral("a.has_tower_object")
                            : QStringLiteral("0 AS has_tower_object"));
}

QString worldProfileWhereClause(const WorldProfileQuery& query)
{
    QString clause = " FROM airport a INNER JOIN airport_profile p ON p.airport_id = a.id WHERE 1 = 1";
    if (!query.text.trimmed().isEmpty()) {
        clause += " AND (a.ident LIKE :search COLLATE NOCASE"
                  " OR a.name LIKE :search COLLATE NOCASE"
                  " OR a.city LIKE :search COLLATE NOCASE"
                  " OR a.country LIKE :search COLLATE NOCASE"
                  " OR a.region LIKE :search COLLATE NOCASE"
                  " OR p.airport_role LIKE :search COLLATE NOCASE"
                  " OR p.airport_class LIKE :search COLLATE NOCASE)";
    }
    if (!query.role.trimmed().isEmpty()) {
        clause += " AND p.airport_role = :role COLLATE NOCASE";
    }
    if (!query.airportClass.trimmed().isEmpty()) {
        clause += " AND p.airport_class = :airportClass COLLATE NOCASE";
    }
    clause += " AND p.game_fit_score >= :minGameFitScore";
    return clause;
}

void bindWorldProfileQuery(QSqlQuery& sql, const WorldProfileQuery& query)
{
    if (!query.text.trimmed().isEmpty()) {
        sql.bindValue(":search", "%" + query.text.trimmed() + "%");
    }
    if (!query.role.trimmed().isEmpty()) {
        sql.bindValue(":role", query.role.trimmed());
    }
    if (!query.airportClass.trimmed().isEmpty()) {
        sql.bindValue(":airportClass", query.airportClass.trimmed());
    }
    sql.bindValue(":minGameFitScore", query.minGameFitScore);
}

QString worldProfileSortColumn(const QString& key)
{
    static const QHash<QString, QString> columns = {
        {"ident", "a.ident"},
        {"role", "p.airport_role"},
        {"class", "p.airport_class"},
        {"fit", "p.game_fit_score"},
        {"cargo", "p.cargo_score"},
        {"market", "p.market_size"},
        {"runways", "a.runway_count"},
        {"approaches", "a.approach_count"}
    };
    return columns.value(key, QStringLiteral("a.ident"));
}

WorldAirportProfile mapWorldProfile(const QSqlQuery& query)
{
    WorldAirportProfile profile;
    profile.airportId = query.value("airport_id").toString();
    profile.sourceAirportId = query.value("source_airport_id").toInt();
    profile.ident = query.value("ident").toString();
    profile.icao = query.value("icao").toString();
    profile.iata = query.value("iata").toString();
    profile.name = query.value("name").toString();
    profile.city = query.value("city").toString();
    profile.state = query.value("state").toString();
    profile.country = query.value("country").toString();
    profile.region = query.value("region").toString();
    profile.lat = query.value("lat").toDouble();
    profile.lon = query.value("lon").toDouble();
    profile.altitudeFt = query.value("altitude_ft").toInt();
    profile.isClosed = query.value("is_closed").toInt() != 0;
    profile.runwayCount = query.value("runway_count").toInt();
    profile.hardRunwayCount = query.value("hard_runway_count").toInt();
    profile.softRunwayCount = query.value("soft_runway_count").toInt();
    profile.waterRunwayCount = query.value("water_runway_count").toInt();
    profile.runwayLightCount = query.value("runway_light_count").toInt();
    profile.runwayEndClosedCount = query.value("runway_end_closed_count").toInt();
    profile.runwayEndVasiCount = query.value("runway_end_vasi_count").toInt();
    profile.runwayEndAlsCount = query.value("runway_end_als_count").toInt();
    profile.longestRunwayLengthFt = query.value("longest_runway_length_ft").toInt();
    profile.longestRunwayWidthFt = query.value("longest_runway_width_ft").toInt();
    profile.longestRunwaySurface = query.value("longest_runway_surface").toString();
    profile.approachCount = query.value("approach_count").toInt();
    profile.ilsCount = query.value("ils_count").toInt();
    profile.parkingCargoCount = query.value("parking_cargo_count").toInt();
    profile.parkingGateCount = query.value("parking_gate_count").toInt();
    profile.jetwayCount = query.value("jetway_count").toInt();
    profile.helipadCount = query.value("helipad_count").toInt();
    profile.apronCount = query.value("apron_count").toInt();
    profile.taxiPathCount = query.value("taxi_path_count").toInt();
    profile.startCount = query.value("start_count").toInt();
    profile.communicationCount = query.value("communication_count").toInt();
    profile.lnmRating = query.value("lnm_rating").toInt();
    profile.hasAvgas = query.value("has_avgas").toInt() != 0;
    profile.hasJetFuel = query.value("has_jetfuel").toInt() != 0;
    profile.hasTowerObject = query.value("has_tower_object").toInt() != 0;
    profile.hasAtis = query.value("has_atis").toInt() != 0;
    profile.hasAwos = query.value("has_awos").toInt() != 0;
    profile.hasAsos = query.value("has_asos").toInt() != 0;
    profile.hasUnicom = query.value("has_unicom").toInt() != 0;
    profile.isMilitary = query.value("is_military").toInt() != 0;
    profile.isAddon = query.value("is_addon").toInt() != 0;
    profile.is3d = query.value("is_3d").toInt() != 0;
    profile.role = query.value("airport_role").toString();
    profile.airportClass = query.value("airport_class").toString();
    profile.hasHardRunway = query.value("has_hard_runway").toInt() != 0;
    profile.hasInstrumentApproach = query.value("has_instrument_approach").toInt() != 0;
    profile.hasPrecisionApproach = query.value("has_precision_approach").toInt() != 0;
    profile.hasVerticalGuidance = query.value("has_vertical_guidance").toInt() != 0;
    profile.marketSize = query.value("market_size").toDouble();
    profile.cargoScore = query.value("cargo_score").toDouble();
    profile.infrastructureScore = query.value("infrastructure_score").toDouble();
    profile.instrumentScore = query.value("instrument_score").toDouble();
    profile.accessScore = query.value("access_score").toDouble();
    profile.remoteScore = query.value("remote_score").toDouble();
    profile.logisticsScore = query.value("logistics_score").toDouble();
    profile.flightCapabilityScore = query.value("flight_capability_score").toDouble();
    profile.distinctivenessScore = query.value("distinctiveness_score").toDouble();
    profile.dataCompletenessScore = query.value("data_completeness_score").toDouble();
    profile.gameFitScore = query.value("game_fit_score").toInt();
    profile.gameFitBand = query.value("game_fit_band").toString();
    profile.gameFitVersion = query.value("game_fit_version").toInt();
    profile.profileSeed = query.value("profile_seed").toLongLong();
    return profile;
}

bool prepareAndBind(QSqlQuery& query,
                    const QString& sql,
                    const std::function<void(QSqlQuery&)>& bind,
                    QString* error)
{
    if (!query.prepare(sql)) {
        if (error) {
            *error = query.lastError().text();
        }
        return false;
    }

    bind(query);
    if (query.exec()) {
        return true;
    }

    if (error) {
        *error = query.lastError().text();
    }
    return false;
}

} // namespace

QVector<WorldCommodityDefinition> defaultWorldCommodities()
{
    return {
        {"food", "Food", 12.0, 0.16, 5000.0},
        {"machine_parts", "Machine Parts", 84.0, 0.28, 1800.0},
        {"medicine", "Medicine", 32.0, 0.35, 900.0}
    };
}

AirportPage WorldBuilderService::queryAirports(const QString& sourcePath,
                                               const AirportQuery& query,
                                               QString* error) const
{
    AirportPage page;
    SqliteDatabase source(connectionName("world_query"));
    if (!source.open(sourcePath, SqliteDatabase::OpenMode::ReadOnly, error)) {
        return page;
    }

    AirportRepository repository(source.database());
    return repository.queryPage(query, error);
}

QVector<Airport> WorldBuilderService::queryAirportsByIdentifiers(
    const QString& sourcePath,
    const QStringList& identifiers,
    QString* error) const
{
    SqliteDatabase source(connectionName("world_identifier_query"));
    if (!source.open(sourcePath, SqliteDatabase::OpenMode::ReadOnly, error)) {
        return {};
    }

    AirportRepository repository(source.database());
    return repository.findByIdentifiers(identifiers, error);
}

QStringList WorldBuilderService::queryAirportLocations(const QString& sourcePath,
                                                        QString* error) const
{
    SqliteDatabase source(connectionName("world_location_query"));
    if (!source.open(sourcePath, SqliteDatabase::OpenMode::ReadOnly, error)) {
        return {};
    }

    AirportRepository repository(source.database());
    return repository.distinctAirportLocations(error);
}

WorldProfilePage WorldBuilderService::queryWorldProfiles(
    const QString& worldPath,
    const WorldProfileQuery& options,
    QString* error) const
{
    WorldProfilePage page;
    SqliteDatabase world(connectionName("world_profile_query"));
    if (!world.open(worldPath, SqliteDatabase::OpenMode::ReadOnly, error)) {
        return page;
    }

    const int pageSize = qBound(1, options.pageSize, 500);
    const int pageIndex = qMax(0, options.page);
    const int offset = pageIndex * pageSize;
    const QString where = worldProfileWhereClause(options);

    QSqlQuery countQuery(world.database());
    if (!countQuery.prepare("SELECT COUNT(*)" + where)) {
        if (error) {
            *error = countQuery.lastError().text();
        }
        return page;
    }
    bindWorldProfileQuery(countQuery, options);
    if (!countQuery.exec() || !countQuery.next()) {
        if (error) {
            *error = countQuery.lastError().text();
        }
        return page;
    }
    page.totalCount = countQuery.value(0).toInt();

    bool hasTowerObjectColumn = false;
    QSqlQuery columnQuery(world.database());
    if (!columnQuery.exec("PRAGMA table_info(airport)")) {
        if (error) {
            *error = columnQuery.lastError().text();
        }
        return page;
    }
    while (columnQuery.next()) {
        if (columnQuery.value(1).toString().compare(
                QStringLiteral("has_tower_object"), Qt::CaseInsensitive) == 0) {
            hasTowerObjectColumn = true;
            break;
        }
    }

    QSqlQuery dataQuery(world.database());
    const QString dataSql = QString("SELECT %1")
        .arg(worldProfileSelectColumns(hasTowerObjectColumn))
        + where
        + QString(" ORDER BY %1 %2, a.id ASC LIMIT :pageLimit OFFSET :pageOffset")
              .arg(worldProfileSortColumn(options.sortKey),
                   options.sortDescending ? QStringLiteral("DESC") : QStringLiteral("ASC"));
    if (!dataQuery.prepare(dataSql)) {
        if (error) {
            *error = dataQuery.lastError().text();
        }
        return {};
    }
    bindWorldProfileQuery(dataQuery, options);
    dataQuery.bindValue(":pageLimit", pageSize);
    dataQuery.bindValue(":pageOffset", offset);
    if (!dataQuery.exec()) {
        if (error) {
            *error = dataQuery.lastError().text();
        }
        return {};
    }

    page.profiles.reserve(pageSize);
    while (dataQuery.next()) {
        page.profiles.push_back(mapWorldProfile(dataQuery));
    }
    return page;
}

bool WorldBuilderService::updateWorldProfile(const QString& worldPath,
                                             const WorldAirportProfile& profile,
                                             QString* error) const
{
    const QFileInfo worldInfo(worldPath);
    if (!worldInfo.exists() || !worldInfo.isFile()) {
        if (error) {
            *error = QStringLiteral("The selected world database does not exist.");
        }
        return false;
    }

    SqliteDatabase world(connectionName("world_profile_update"));
    if (!world.open(worldPath, SqliteDatabase::OpenMode::ReadWriteCreate, error)) {
        return false;
    }
    if (!world.transaction(error)) {
        return false;
    }

    QSqlQuery query(world.database());
    if (!query.prepare(
            "UPDATE airport_profile SET "
            "airport_role = :airportRole, airport_class = :airportClass, "
            "has_hard_runway = :hasHardRunway, has_instrument_approach = :hasInstrumentApproach, "
            "has_precision_approach = :hasPrecisionApproach, has_vertical_guidance = :hasVerticalGuidance, "
            "market_size = :marketSize, cargo_score = :cargoScore, "
            "infrastructure_score = :infrastructureScore, instrument_score = :instrumentScore, "
            "access_score = :accessScore, remote_score = :remoteScore, logistics_score = :logisticsScore, "
            "flight_capability_score = :flightCapabilityScore, distinctiveness_score = :distinctivenessScore, "
            "data_completeness_score = :dataCompletenessScore, game_fit_score = :gameFitScore, "
            "game_fit_band = :gameFitBand "
            "WHERE airport_id = :airportId")) {
        if (error) {
            *error = query.lastError().text();
        }
        world.rollback();
        return false;
    }
    query.bindValue(":airportRole", profile.role);
    query.bindValue(":airportClass", profile.airportClass);
    query.bindValue(":hasHardRunway", profile.hasHardRunway ? 1 : 0);
    query.bindValue(":hasInstrumentApproach", profile.hasInstrumentApproach ? 1 : 0);
    query.bindValue(":hasPrecisionApproach", profile.hasPrecisionApproach ? 1 : 0);
    query.bindValue(":hasVerticalGuidance", profile.hasVerticalGuidance ? 1 : 0);
    query.bindValue(":marketSize", profile.marketSize);
    query.bindValue(":cargoScore", profile.cargoScore);
    query.bindValue(":infrastructureScore", profile.infrastructureScore);
    query.bindValue(":instrumentScore", profile.instrumentScore);
    query.bindValue(":accessScore", profile.accessScore);
    query.bindValue(":remoteScore", profile.remoteScore);
    query.bindValue(":logisticsScore", profile.logisticsScore);
    query.bindValue(":flightCapabilityScore", profile.flightCapabilityScore);
    query.bindValue(":distinctivenessScore", profile.distinctivenessScore);
    query.bindValue(":dataCompletenessScore", profile.dataCompletenessScore);
    query.bindValue(":gameFitScore", qBound(0, profile.gameFitScore, 100));
    query.bindValue(":gameFitBand", profile.gameFitBand);
    query.bindValue(":airportId", profile.airportId);
    if (!query.exec()) {
        if (error) {
            *error = query.lastError().text();
        }
        world.rollback();
        return false;
    }

    if (query.numRowsAffected() == 0) {
        QSqlQuery existence(world.database());
        existence.prepare("SELECT 1 FROM airport_profile WHERE airport_id = :airportId");
        existence.bindValue(":airportId", profile.airportId);
        if (!existence.exec() || !existence.next()) {
            if (error) {
                *error = QStringLiteral("The airport profile was not found.");
            }
            world.rollback();
            return false;
        }
    }
    if (!world.commit(error)) {
        world.rollback();
        return false;
    }
    return true;
}

WorldBuildResult WorldBuilderService::build(const WorldBuildOptions& options) const
{
    WorldBuildResult result;
    result.outputPath = options.outputPath;

    if (options.sourcePath.trimmed().isEmpty() || options.outputPath.trimmed().isEmpty()) {
        result.error = "Both a Little Navmap source and an output world path are required.";
        return result;
    }

    const QFileInfo sourceInfo(options.sourcePath);
    const QFileInfo outputInfo(options.outputPath);
    if (!sourceInfo.exists() || !sourceInfo.isFile()) {
        result.error = "The selected Little Navmap database does not exist.";
        return result;
    }

    if (sourceInfo.absoluteFilePath() == outputInfo.absoluteFilePath()) {
        result.error = "The output world database must be different from the source database.";
        return result;
    }

    if (outputInfo.exists()) {
        result.error = "The output file already exists. Choose a new path; this builder never overwrites worlds.";
        return result;
    }

    const QFileInfo outputDirectory(outputInfo.absolutePath());
    if (!outputDirectory.exists() || !outputDirectory.isDir()) {
        result.error = "The output directory does not exist.";
        return result;
    }

    SqliteDatabase source(connectionName("world_source"));
    QString error;
    if (!source.open(options.sourcePath, SqliteDatabase::OpenMode::ReadOnly, &error)) {
        result.error = "Could not open the source database: " + error;
        return result;
    }

    AirportRepository airportRepository(source.database());
    AirportQuery sourceQuery = options.airportQuery;
    if (sourceQuery.maxResults == 500000 && options.airportLimit != 500000) {
        sourceQuery.maxResults = options.airportLimit;
    }
    sourceQuery.pageSize = 1000;
    sourceQuery.page = 0;
    sourceQuery.includeTotal = false;

    QString airportQueryError;
    const AirportPage firstAirportPage = airportRepository.queryPage(
        sourceQuery, &airportQueryError);
    if (firstAirportPage.airports.isEmpty()) {
        result.error = airportQueryError.isEmpty()
            ? QStringLiteral("The source database returned no open airports.")
            : airportQueryError;
        return result;
    }

    QSet<int> selectedIds;
    if (options.useSelectedAirports) {
        for (const int airportId : options.selectedAirportIds) {
            selectedIds.insert(airportId);
        }
        if (selectedIds.isEmpty()) {
            result.error = "No airports are selected for import.";
            return result;
        }
    }

    SqliteDatabase world(connectionName("world_output"));
    if (!world.open(options.outputPath, SqliteDatabase::OpenMode::ReadWriteCreate, &error)) {
        result.error = "Could not create the world database: " + error;
        return result;
    }

    const QVector<WorldCommodityDefinition> commodityDefinitions =
        options.commodities.isEmpty() ? defaultWorldCommodities() : options.commodities;

    const QStringList schema = {
        R"SQL(CREATE TABLE world_metadata (
            id INTEGER PRIMARY KEY CHECK (id = 1),
            world_id TEXT NOT NULL,
            schema_version INTEGER NOT NULL,
            content_version TEXT NOT NULL,
            source_version TEXT,
            created_at INTEGER NOT NULL
        ))SQL",
        R"SQL(CREATE TABLE airport (
            id TEXT PRIMARY KEY,
            source_airport_id INTEGER NOT NULL,
            ident TEXT NOT NULL,
            is_closed INTEGER NOT NULL,
            icao TEXT,
            iata TEXT,
            faa TEXT,
            local_code TEXT,
            name TEXT,
            city TEXT,
            state TEXT,
            country TEXT,
            region TEXT,
            lat REAL NOT NULL,
            lon REAL NOT NULL,
            altitude_ft INTEGER NOT NULL,
            runway_count INTEGER NOT NULL,
            hard_runway_count INTEGER NOT NULL,
            soft_runway_count INTEGER NOT NULL,
            water_runway_count INTEGER NOT NULL,
            runway_light_count INTEGER NOT NULL,
            runway_end_closed_count INTEGER NOT NULL,
            runway_end_vasi_count INTEGER NOT NULL,
            runway_end_als_count INTEGER NOT NULL,
            runway_end_ils_count INTEGER NOT NULL,
            longest_runway_length_ft INTEGER NOT NULL,
            longest_runway_width_ft INTEGER NOT NULL,
            longest_runway_heading_deg REAL NOT NULL,
            longest_runway_surface TEXT,
            approach_count INTEGER NOT NULL,
            ils_count INTEGER NOT NULL,
            parking_gate_count INTEGER NOT NULL,
            parking_ramp_count INTEGER NOT NULL,
            parking_cargo_count INTEGER NOT NULL,
            military_cargo_parking_count INTEGER NOT NULL,
            military_combat_parking_count INTEGER NOT NULL,
            apron_count INTEGER NOT NULL,
            taxi_path_count INTEGER NOT NULL,
            helipad_count INTEGER NOT NULL,
            jetway_count INTEGER NOT NULL,
            start_count INTEGER NOT NULL,
            communication_count INTEGER NOT NULL,
            has_avgas INTEGER NOT NULL,
            has_jetfuel INTEGER NOT NULL,
            has_tower_object INTEGER NOT NULL,
            has_atis INTEGER NOT NULL,
            has_awos INTEGER NOT NULL,
            has_asos INTEGER NOT NULL,
            has_unicom INTEGER NOT NULL,
            is_military INTEGER NOT NULL,
            is_addon INTEGER NOT NULL,
            is_3d INTEGER NOT NULL,
            lnm_rating INTEGER NOT NULL
        ))SQL",
        R"SQL(CREATE TABLE airport_profile (
            airport_id TEXT PRIMARY KEY,
            airport_role TEXT NOT NULL,
            airport_class TEXT NOT NULL,
            has_hard_runway INTEGER NOT NULL,
            has_instrument_approach INTEGER NOT NULL,
            has_precision_approach INTEGER NOT NULL,
            has_vertical_guidance INTEGER NOT NULL,
            market_size REAL NOT NULL,
            cargo_score REAL NOT NULL,
            infrastructure_score REAL NOT NULL,
            instrument_score REAL NOT NULL,
            access_score REAL NOT NULL,
            remote_score REAL NOT NULL,
            logistics_score REAL NOT NULL,
            flight_capability_score REAL NOT NULL,
            distinctiveness_score REAL NOT NULL,
            data_completeness_score REAL NOT NULL,
            game_fit_score INTEGER NOT NULL,
            game_fit_band TEXT NOT NULL,
            game_fit_version INTEGER NOT NULL,
            profile_seed INTEGER NOT NULL
        ))SQL",
        R"SQL(CREATE TABLE commodity (
            id TEXT PRIMARY KEY,
            name TEXT NOT NULL,
            base_price REAL NOT NULL,
            volatility REAL NOT NULL
        ))SQL",
        R"SQL(CREATE TABLE market_profile (
            airport_id TEXT NOT NULL,
            commodity_id TEXT NOT NULL,
            target_stock REAL NOT NULL,
            supply_rate REAL NOT NULL,
            demand_rate REAL NOT NULL,
            spread REAL NOT NULL,
            PRIMARY KEY (airport_id, commodity_id)
        ))SQL"
    };

    if (!world.transaction(&error)) {
        result.error = "Could not begin the world transaction: " + error;
        return result;
    }

    auto failTransaction = [&](const QString& message) {
        world.rollback();
        result.error = message;
        return result;
    };

    for (const QString& statement : schema) {
        if (!world.execute(statement, &error)) {
            return failTransaction("Could not create world schema: " + error);
        }
    }

    QSqlQuery metadata(world.database());
    if (!prepareAndBind(
            metadata,
            "INSERT INTO world_metadata "
            "(id, world_id, schema_version, content_version, source_version, created_at) "
            "VALUES (1, :worldId, 4, :contentVersion, :sourceVersion, :createdAt)",
            [&](QSqlQuery& query) {
                query.bindValue(":worldId", options.worldId);
                query.bindValue(":contentVersion", options.contentVersion);
                query.bindValue(":sourceVersion", "little-navmap");
                query.bindValue(":createdAt", QDateTime::currentSecsSinceEpoch());
            },
            &error)) {
        return failTransaction("Could not write world metadata: " + error);
    }

    QSqlQuery commodityQuery(world.database());
    for (const auto& commodity : commodityDefinitions) {
        if (!prepareAndBind(
                commodityQuery,
                "INSERT INTO commodity (id, name, base_price, volatility) "
                "VALUES (:id, :name, :basePrice, :volatility)",
                [&](QSqlQuery& query) {
                    query.bindValue(":id", commodity.id);
                    query.bindValue(":name", commodity.name);
                    query.bindValue(":basePrice", commodity.basePrice);
                    query.bindValue(":volatility", commodity.volatility);
                },
                &error)) {
            return failTransaction("Could not write commodity definitions: " + error);
        }
    }

    QSqlQuery airportQuery(world.database());
    QSqlQuery profileQuery(world.database());
    QSqlQuery marketProfileQuery(world.database());
    QSet<QString> usedAirportIds;

    for (int pageIndex = 0;; ++pageIndex) {
        AirportPage airportPage;
        if (pageIndex == 0) {
            airportPage = firstAirportPage;
        } else {
            AirportQuery nextQuery = sourceQuery;
            nextQuery.page = pageIndex;
            airportPage = airportRepository.queryPage(nextQuery, &airportQueryError);
        }
        if (airportPage.airports.isEmpty()) {
            if (!airportQueryError.isEmpty()) {
                return failTransaction("Could not read airport page: " + airportQueryError);
            }
            break;
        }

        for (const Airport& airport : airportPage.airports) {
            if (options.useSelectedAirports && !selectedIds.contains(airport.id)) {
                continue;
            }
        QString airportId = worldAirportId(airport);
        if (usedAirportIds.contains(airportId)) {
            airportId = QString("%1_%2").arg(airportId).arg(airport.id);
        }
        usedAirportIds.insert(airportId);

        const quint64 seed = stableHash(airportId);
        const AirportProfileData profile = makeAirportProfile(airport);
        const qint64 profileSeed = static_cast<qint64>(seed & 0x7fffffffffffffffULL);

        if (!prepareAndBind(
                airportQuery,
                "INSERT INTO airport ("
                "id, source_airport_id, ident, is_closed, icao, iata, faa, local_code, name, city, state, country, region, "
                "lat, lon, altitude_ft, runway_count, hard_runway_count, soft_runway_count, "
                "water_runway_count, runway_light_count, runway_end_closed_count, "
                "runway_end_vasi_count, runway_end_als_count, runway_end_ils_count, "
                "longest_runway_length_ft, longest_runway_width_ft, longest_runway_heading_deg, "
                "longest_runway_surface, approach_count, ils_count, "
                "parking_gate_count, parking_ramp_count, parking_cargo_count, "
                "military_cargo_parking_count, military_combat_parking_count, apron_count, "
                "taxi_path_count, helipad_count, jetway_count, start_count, communication_count, "
                "has_avgas, has_jetfuel, has_tower_object, has_atis, has_awos, has_asos, has_unicom, "
                "is_military, is_addon, is_3d, lnm_rating) "
                "VALUES ("
                ":id, :sourceAirportId, :ident, :isClosed, :icao, :iata, :faa, :localCode, :name, :city, :state, :country, :region, "
                ":lat, :lon, :altitudeFt, :runwayCount, :hardRunwayCount, :softRunwayCount, "
                ":waterRunwayCount, :runwayLightCount, :runwayEndClosedCount, :runwayEndVasiCount, "
                ":runwayEndAlsCount, :runwayEndIlsCount, :longestRunwayLengthFt, :longestRunwayWidthFt, "
                ":longestRunwayHeading, :longestRunwaySurface, "
                ":approachCount, :ilsCount, :parkingGateCount, :parkingRampCount, :parkingCargoCount, "
                ":militaryCargoParkingCount, :militaryCombatParkingCount, :apronCount, :taxiPathCount, "
                ":helipadCount, :jetwayCount, :startCount, :communicationCount, :hasAvgas, :hasJetFuel, "
                ":hasTowerObject, :hasAtis, :hasAwos, :hasAsos, :hasUnicom, :isMilitary, :isAddon, :is3d, :lnmRating)",
                [&](QSqlQuery& query) {
                    query.bindValue(":id", airportId);
                    query.bindValue(":sourceAirportId", airport.id);
                    query.bindValue(":ident", airport.ident);
                    query.bindValue(":isClosed", airport.isClosed ? 1 : 0);
                    query.bindValue(":icao", airport.icao);
                    query.bindValue(":iata", airport.iata);
                    query.bindValue(":faa", airport.faa);
                    query.bindValue(":localCode", airport.localCode);
                    query.bindValue(":name", airport.name);
                    query.bindValue(":city", airport.city);
                    query.bindValue(":state", airport.state);
                    query.bindValue(":country", airport.country);
                    query.bindValue(":region", airport.region);
                    query.bindValue(":lat", airport.lat);
                    query.bindValue(":lon", airport.lon);
                    query.bindValue(":altitudeFt", airport.altitudeFt);
                    query.bindValue(":runwayCount", airport.runwayCount);
                    query.bindValue(":hardRunwayCount", airport.hardRunwayCount);
                    query.bindValue(":softRunwayCount", airport.softRunwayCount);
                    query.bindValue(":waterRunwayCount", airport.waterRunwayCount);
                    query.bindValue(":runwayLightCount", airport.runwayLightCount);
                    query.bindValue(":runwayEndClosedCount", airport.runwayEndClosedCount);
                    query.bindValue(":runwayEndVasiCount", airport.runwayEndVasiCount);
                    query.bindValue(":runwayEndAlsCount", airport.runwayEndAlsCount);
                    query.bindValue(":runwayEndIlsCount", airport.runwayEndIlsCount);
                    query.bindValue(":longestRunwayLengthFt", airport.longestRunwayLengthFt);
                    query.bindValue(":longestRunwayWidthFt", airport.longestRunwayWidthFt);
                    query.bindValue(":longestRunwayHeading", airport.longestRunwayHeading);
                    query.bindValue(":longestRunwaySurface", airport.longestRunwaySurface);
                    query.bindValue(":approachCount", airport.approachCount);
                    query.bindValue(":ilsCount", airport.ilsCount);
                    query.bindValue(":parkingGateCount", airport.parkingGateCount);
                    query.bindValue(":parkingRampCount", airport.parkingRampCount);
                    query.bindValue(":parkingCargoCount", airport.parkingCargoCount);
                    query.bindValue(":militaryCargoParkingCount", airport.militaryCargoParkingCount);
                    query.bindValue(":militaryCombatParkingCount", airport.militaryCombatParkingCount);
                    query.bindValue(":apronCount", airport.apronCount);
                    query.bindValue(":taxiPathCount", airport.taxiPathCount);
                    query.bindValue(":helipadCount", airport.helipadCount);
                    query.bindValue(":jetwayCount", airport.jetwayCount);
                    query.bindValue(":startCount", airport.startCount);
                    query.bindValue(":communicationCount", airport.communicationCount);
                    query.bindValue(":hasAvgas", airport.hasAvgas ? 1 : 0);
                    query.bindValue(":hasJetFuel", airport.hasJetFuel ? 1 : 0);
                    query.bindValue(":hasTowerObject", airport.hasTowerObject ? 1 : 0);
                    query.bindValue(":hasAtis", airport.hasAtis ? 1 : 0);
                    query.bindValue(":hasAwos", airport.hasAwos ? 1 : 0);
                    query.bindValue(":hasAsos", airport.hasAsos ? 1 : 0);
                    query.bindValue(":hasUnicom", airport.hasUnicom ? 1 : 0);
                    query.bindValue(":isMilitary", airport.isMilitary ? 1 : 0);
                    query.bindValue(":isAddon", airport.isAddon ? 1 : 0);
                    query.bindValue(":is3d", airport.is3d ? 1 : 0);
                    query.bindValue(":lnmRating", airport.lnmRating);
                },
                &error)) {
            return failTransaction("Could not write airport data: " + error);
        }

        if (!prepareAndBind(
                profileQuery,
                "INSERT INTO airport_profile ("
                "airport_id, airport_role, airport_class, has_hard_runway, "
                "has_instrument_approach, has_precision_approach, has_vertical_guidance, "
                "market_size, cargo_score, infrastructure_score, instrument_score, "
                "access_score, remote_score, logistics_score, flight_capability_score, "
                "distinctiveness_score, data_completeness_score, game_fit_score, "
                "game_fit_band, game_fit_version, profile_seed) "
                "VALUES ("
                ":airportId, :airportRole, :airportClass, :hasHardRunway, "
                ":hasInstrumentApproach, :hasPrecisionApproach, :hasVerticalGuidance, "
                ":marketSize, :cargoScore, :infrastructureScore, :instrumentScore, "
                ":accessScore, :remoteScore, :logisticsScore, :flightCapabilityScore, "
                ":distinctivenessScore, :dataCompletenessScore, :gameFitScore, "
                ":gameFitBand, :gameFitVersion, :profileSeed)",
                [&](QSqlQuery& query) {
                    query.bindValue(":airportId", airportId);
                    query.bindValue(":airportRole", profile.role);
                    query.bindValue(":airportClass", profile.airportClass);
                    query.bindValue(":hasHardRunway", profile.hasHardRunway ? 1 : 0);
                    query.bindValue(":hasInstrumentApproach", profile.hasInstrumentApproach ? 1 : 0);
                    query.bindValue(":hasPrecisionApproach", profile.hasPrecisionApproach ? 1 : 0);
                    query.bindValue(":hasVerticalGuidance", profile.hasVerticalGuidance ? 1 : 0);
                    query.bindValue(":marketSize", profile.marketSize);
                    query.bindValue(":cargoScore", profile.cargoScore);
                    query.bindValue(":infrastructureScore", profile.infrastructureScore);
                    query.bindValue(":instrumentScore", profile.instrumentScore);
                    query.bindValue(":accessScore", profile.accessScore);
                    query.bindValue(":remoteScore", profile.remoteScore);
                    query.bindValue(":logisticsScore", profile.logisticsScore);
                    query.bindValue(":flightCapabilityScore", profile.flightCapabilityScore);
                    query.bindValue(":distinctivenessScore", profile.distinctivenessScore);
                    query.bindValue(":dataCompletenessScore", profile.dataCompletenessScore);
                    query.bindValue(":gameFitScore", profile.gameFitScore);
                    query.bindValue(":gameFitBand", profile.gameFitBand);
                    query.bindValue(":gameFitVersion", 1);
                    query.bindValue(":profileSeed", profileSeed);
                },
                &error)) {
            return failTransaction("Could not write airport profiles: " + error);
        }

        for (int commodityIndex = 0;
             commodityIndex < commodityDefinitions.size();
             ++commodityIndex) {
            const auto& commodity = commodityDefinitions.at(commodityIndex);
            const double variation = static_cast<double>((seed >> (commodityIndex * 8)) & 0xff) / 255.0;
            const double targetStock = commodity.targetStock * profile.marketSize;
            const double supplyRate = targetStock / 24.0 * (0.75 + variation * 0.45);
            const double demandRate = targetStock / 24.0 * (0.70 + (1.0 - variation) * 0.50);
            const double spread = 0.035 + (1.0 - profile.cargoScore) * 0.06;

            if (!prepareAndBind(
                    marketProfileQuery,
                    "INSERT INTO market_profile "
                    "(airport_id, commodity_id, target_stock, supply_rate, demand_rate, spread) "
                    "VALUES (:airportId, :commodityId, :targetStock, :supplyRate, :demandRate, :spread)",
                    [&](QSqlQuery& query) {
                        query.bindValue(":airportId", airportId);
                        query.bindValue(":commodityId", commodity.id);
                        query.bindValue(":targetStock", targetStock);
                        query.bindValue(":supplyRate", supplyRate);
                        query.bindValue(":demandRate", demandRate);
                        query.bindValue(":spread", spread);
                    },
                    &error)) {
                return failTransaction("Could not write market profiles: " + error);
            }
            ++result.marketProfileCount;
        }
        ++result.airportCount;
        }

        if (airportPage.airports.size() < sourceQuery.pageSize) {
            break;
        }
    }

    if (result.airportCount == 0) {
        return failTransaction("No airports matched the generation selection.");
    }

    if (!world.commit(&error)) {
        result.error = "Could not commit the world database: " + error;
        return result;
    }

    result.success = true;
    result.messages = {
        QString("Imported %1 airports from Little Navmap.").arg(result.airportCount),
        QString("Generated %1 airport/commodity market profiles.").arg(result.marketProfileCount),
        QString("Created canonical world database: %1").arg(options.outputPath)
    };
    return result;
}
