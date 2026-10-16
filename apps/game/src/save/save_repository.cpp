#include "save_repository.h"

#include "logging/logging_categories.h"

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
    const qint64 now = QDateTime::currentSecsSinceEpoch();
    const QString saveName = draft.saveName.trimmed().isEmpty()
        ? draft.company.name.trimmed() + " Save"
        : draft.saveName.trimmed();
    const QString worldId = world.worldId.isEmpty() ? draft.worldId : world.worldId;
    const QString worldVersion = world.contentVersion.isEmpty()
        ? "unknown"
        : world.contentVersion;
    const QString airportId = draft.startingAirport.id.isEmpty()
        ? draft.startingAirport.ident
        : draft.startingAirport.id;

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

    QSqlQuery metadata(m_database);
    metadata.prepare(R"SQL(
        INSERT INTO save_metadata (
            id, save_name, world_id, world_content_version, game_version,
            created_at, last_played_at, simulation_time, world_seed
        ) VALUES (1, :saveName, :worldId, :worldVersion, :gameVersion,
                  :createdAt, :lastPlayedAt, 0, :worldSeed)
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

    QSqlQuery company(m_database);
    company.prepare(R"SQL(
        INSERT INTO company (name, short_name, focus, headquarters_airport_id)
        VALUES (:name, :shortName, :focus, :airportId)
    )SQL");
    company.bindValue(":name", draft.company.name.trimmed());
    company.bindValue(":shortName", draft.company.shortName.trimmed());
    company.bindValue(":focus", draft.company.focus.trimmed());
    company.bindValue(":airportId", airportId);
    if (!company.exec()) {
        return rollback(company);
    }

    const qint64 companyId = company.lastInsertId().toLongLong();
    QSqlQuery account(m_database);
    account.prepare(R"SQL(
        INSERT INTO company_account (company_id, balance)
        VALUES (:companyId, :balance)
    )SQL");
    account.bindValue(":companyId", companyId);
    account.bindValue(":balance", 100000.0);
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
                      << "company" << draft.company.name;
    return true;
}
