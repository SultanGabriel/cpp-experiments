#include "save_repository.h"

#include "../game_logging_categories.h"

#include "logging/logging_categories.h"
#include "save_types.h"

#include <QDateTime>
#include <QRandomGenerator>
#include <QSqlError>
#include <QSqlQuery>

#include <utility>

SaveRepository::SaveRepository(QSqlDatabase database)
    : m_database(std::move(database))
{
}

bool SaveRepository::createFromDraft(const NewSaveDraft& draft,
                                     const WorldMetadata& world,
                                     const QString& gameVersion,
                                     QString* error)
{
    if (!m_database.isOpen()) {
        if (error) {
            *error = "Save database is not open.";
        }
        return false;
    }

    const QString playerName = draft.player.name.trimmed();
    const QString callsign = draft.player.callsign.trimmed();
    const QString companyName = draft.company.name.trimmed();
    const QString shortName = draft.company.shortName.trimmed();
    const QString airportId = draft.startingAirport.id.isEmpty()
        ? draft.startingAirport.ident
        : draft.startingAirport.id;
    if (playerName.isEmpty() || callsign.isEmpty()
        || companyName.isEmpty() || shortName.isEmpty()
        || airportId.trimmed().isEmpty() || world.worldId.trimmed().isEmpty()
        || world.contentVersion.trimmed().isEmpty()) {
        if (error) {
            *error = "The save draft is missing required player, company, airport, or world data.";
        }
        return false;
    }

    const qint64 now = QDateTime::currentSecsSinceEpoch();
    const QString saveName = draft.saveName.trimmed().isEmpty()
        ? companyName + " Save"
        : draft.saveName.trimmed();
    const QString worldId = world.worldId;
    const QString worldVersion = world.contentVersion;

    if (!m_database.transaction()) {
        if (error) {
            *error = m_database.lastError().text();
        }
        return false;
    }

    auto rollback = [this, error](const QSqlQuery& query) {
        m_database.rollback();
        if (error) {
            *error = query.lastError().text();
        }
        return false;
    };

    QSqlQuery simulationDay(m_database);
    simulationDay.prepare(R"SQL(
        INSERT INTO simulation_day (
            day_number, created_at_utc, started_at_utc, last_simulated_at_utc,
            completed_at_utc, status, trigger
        ) VALUES (1, :createdAt, :startedAt, :lastSimulatedAt,
                  NULL, 'active', 'save_creation')
    )SQL");
    simulationDay.bindValue(":createdAt", now);
    simulationDay.bindValue(":startedAt", now);
    simulationDay.bindValue(":lastSimulatedAt", now);
    if (!simulationDay.exec()) {
        return rollback(simulationDay);
    }

    QSqlQuery metadata(m_database);
    metadata.prepare(R"SQL(
        INSERT INTO save_metadata (
            id, schema_version, save_name, world_id, world_content_version,
            game_version, created_at_utc, last_played_at_utc,
            current_simulation_day, world_seed
        ) VALUES (1, 1, :saveName, :worldId, :worldVersion, :gameVersion,
                  :createdAt, :lastPlayedAt, 1, :worldSeed)
    )SQL");
    metadata.bindValue(":saveName", saveName);
    metadata.bindValue(":worldId", worldId);
    metadata.bindValue(":worldVersion", worldVersion);
    metadata.bindValue(":gameVersion", gameVersion);
    metadata.bindValue(":createdAt", now);
    metadata.bindValue(":lastPlayedAt", now);
    metadata.bindValue(":worldSeed", static_cast<qint64>(QRandomGenerator::global()->generate64()));
    if (!metadata.exec()) {
        return rollback(metadata);
    }

    QSqlQuery player(m_database);
    player.prepare(R"SQL(
        INSERT INTO player_profile (display_name, callsign, experience, created_at_utc)
        VALUES (:displayName, :callsign, :experience, :createdAt)
    )SQL");
    player.bindValue(":displayName", playerName);
    player.bindValue(":callsign", callsign);
    player.bindValue(":experience", draft.player.experience.trimmed());
    player.bindValue(":createdAt", now);
    if (!player.exec()) {
        return rollback(player);
    }

    const qint64 playerId = player.lastInsertId().toLongLong();

    QSqlQuery company(m_database);
    company.prepare(R"SQL(
        INSERT INTO company (
            owner_player_id, name, short_name, focus, headquarters_airport_id,
            created_on_day, status
        ) VALUES (:playerId, :name, :shortName, :focus, :airportId, 1, 'active')
    )SQL");
    company.bindValue(":playerId", playerId);
    company.bindValue(":name", companyName);
    company.bindValue(":shortName", shortName);
    company.bindValue(":focus", draft.company.focus.trimmed());
    company.bindValue(":airportId", airportId);
    if (!company.exec()) {
        return rollback(company);
    }

    const qint64 companyId = company.lastInsertId().toLongLong();
    QSqlQuery account(m_database);
    account.prepare(R"SQL(
        INSERT INTO company_account (
            company_id, currency_code, balance_minor, updated_on_day
        ) VALUES (:companyId, 'EUR', :balanceMinor, 1)
    )SQL");
    account.bindValue(":companyId", companyId);
    account.bindValue(":balanceMinor", kDefaultInitialCashMinor);
    if (!account.exec()) {
        return rollback(account);
    }

    if (!m_database.commit()) {
        if (error) {
            *error = m_database.lastError().text();
        }
        return false;
    }

    qCInfo(sxSaveLog) << "Created save" << saveName
                      << "for world" << worldId
                      << "company" << companyName;
    return true;
}

bool SaveRepository::validateInitialState(QString* error) const
{
    if (!m_database.isOpen()) {
        if (error) {
            *error = "Save database is not open.";
        }
        return false;
    }

    QSqlQuery query(m_database);
    if (!query.exec(R"SQL(
        SELECT m.current_simulation_day,
               p.id,
               c.id,
               a.balance_minor
        FROM save_metadata m
        JOIN simulation_day d ON d.day_number = m.current_simulation_day
        JOIN player_profile p ON p.id = (SELECT owner_player_id FROM company LIMIT 1)
        JOIN company c ON c.owner_player_id = p.id
        JOIN company_account a ON a.company_id = c.id
        WHERE m.id = 1
          AND d.day_number = 1
          AND d.status = 'active'
    )SQL")) {
        if (error) {
            *error = query.lastError().text();
        }
        return false;
    }
    if (!query.next()) {
        if (error) {
            *error = "Save initial state is missing one or more required rows.";
        }
        return false;
    }

    if (query.value(0).toInt() != 1 || query.value(1).toLongLong() <= 0
        || query.value(2).toLongLong() <= 0 || query.value(3).toLongLong() < 0) {
        if (error) {
            *error = "Save initial state is incomplete.";
        }
        return false;
    }
    return true;
}

bool SaveRepository::loadSummary(SaveSummary& summary, QString* error) const
{
    if (!m_database.isOpen()) {
        if (error) {
            *error = "Save database is not open.";
        }
        return false;
    }

    QSqlQuery query(m_database);
    if (!query.exec(R"SQL(
        SELECT
            m.schema_version, m.save_name, m.world_id,
            m.world_content_version, m.game_version,
            m.created_at_utc, m.last_played_at_utc,
            m.current_simulation_day, m.world_seed,
            p.id, p.display_name, p.callsign, p.experience,
            c.id, c.name, c.short_name, c.focus,
            c.headquarters_airport_id,
            a.currency_code, a.balance_minor
        FROM save_metadata m
        JOIN simulation_day d ON d.day_number = m.current_simulation_day
        JOIN company c ON c.id = (SELECT id FROM company ORDER BY id LIMIT 1)
        JOIN player_profile p ON p.id = c.owner_player_id
        JOIN company_account a ON a.company_id = c.id
        WHERE m.id = 1
    )SQL") || !query.next()) {
        if (error) {
            *error = query.lastError().text().isEmpty()
                ? QString("Save summary is incomplete.")
                : query.lastError().text();
        }
        return false;
    }

    summary = {};
    summary.metadata.schemaVersion = query.value(0).toInt();
    summary.metadata.saveName = query.value(1).toString();
    summary.metadata.worldId = query.value(2).toString();
    summary.metadata.worldContentVersion = query.value(3).toString();
    summary.metadata.gameVersion = query.value(4).toString();
    summary.metadata.createdAt = query.value(5).toLongLong();
    summary.metadata.lastPlayedAt = query.value(6).toLongLong();
    summary.metadata.currentSimulationDay = query.value(7).toLongLong();
    summary.metadata.worldSeed = query.value(8).toLongLong();
    summary.player.id = query.value(9).toLongLong();
    summary.player.displayName = query.value(10).toString();
    summary.player.callsign = query.value(11).toString();
    summary.player.experience = query.value(12).toString();
    summary.company.id = query.value(13).toLongLong();
    summary.company.name = query.value(14).toString();
    summary.company.shortName = query.value(15).toString();
    summary.company.focus = query.value(16).toString();
    summary.company.headquartersAirportId = query.value(17).toString();
    summary.company.currencyCode = query.value(18).toString();
    summary.company.balanceMinor = query.value(19).toLongLong();
    return true;
}

bool SaveRepository::markLastPlayed(QString* error) const
{
    if (!m_database.isOpen()) {
        if (error) {
            *error = "Save database is not open.";
        }
        return false;
    }

    QSqlQuery query(m_database);
    query.prepare(R"SQL(
        UPDATE save_metadata
        SET last_played_at_utc = :lastPlayedAt
        WHERE id = 1
    )SQL");
    query.bindValue(":lastPlayedAt", QDateTime::currentSecsSinceEpoch());
    if (!query.exec()) {
        if (error) {
            *error = query.lastError().text();
        }
        return false;
    }
    if (query.numRowsAffected() != 1) {
        if (error) {
            *error = "Save metadata row is missing.";
        }
        return false;
    }
    return true;
}
