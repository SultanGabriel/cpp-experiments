#include "world_builder_service.h"

#include "airport_repository.h"
#include "sqlite_database.h"

#include <QDateTime>
#include <QFileInfo>
#include <QSet>
#include <QSqlError>
#include <QSqlQuery>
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
            market_size REAL NOT NULL,
            cargo_score REAL NOT NULL,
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
            "VALUES (1, :worldId, 2, :contentVersion, :sourceVersion, :createdAt)",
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
        const double marketSize = qBound(
            0.25,
            0.35 + (static_cast<double>(airport.longestRunwayLengthFt) / 4500.0)
                + (static_cast<double>(airport.runwayCount) * 0.035),
            1.0);
        const double cargoScore = qBound(
            0.10,
            (static_cast<double>(airport.longestRunwayLengthFt) / 3500.0) * 0.7
                + (static_cast<double>(airport.runwayCount) * 0.05),
            1.0);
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
                "has_avgas, has_jetfuel, has_atis, has_awos, has_asos, has_unicom, "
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
                ":hasAtis, :hasAwos, :hasAsos, :hasUnicom, :isMilitary, :isAddon, :is3d, :lnmRating)",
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
                "INSERT INTO airport_profile (airport_id, market_size, cargo_score, profile_seed) "
                "VALUES (:airportId, :marketSize, :cargoScore, :profileSeed)",
                [&](QSqlQuery& query) {
                    query.bindValue(":airportId", airportId);
                    query.bindValue(":marketSize", marketSize);
                    query.bindValue(":cargoScore", cargoScore);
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
            const double targetStock = commodity.targetStock * marketSize;
            const double supplyRate = targetStock / 24.0 * (0.75 + variation * 0.45);
            const double demandRate = targetStock / 24.0 * (0.70 + (1.0 - variation) * 0.50);
            const double spread = 0.035 + (1.0 - cargoScore) * 0.06;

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
