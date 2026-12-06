#include "save_database.h"

#include "../game_logging_categories.h"

#include "database/sqlite_database.h"
#include "logging/logging_categories.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QSet>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QStringList>
#include <QUuid>

SaveDatabase::SaveDatabase()
    : m_database(new SqliteDatabase(
          "sx_game_save_" + QUuid::createUuid().toString(QUuid::WithoutBraces)))
{
}

SaveDatabase::~SaveDatabase()
{
    close();
    delete m_database;
    m_database = nullptr;
}

bool SaveDatabase::create(const QString& path, QString* error)
{
    const QFileInfo fileInfo(path);
    if (fileInfo.exists()) {
        if (error) {
            *error = "Save already exists: " + fileInfo.absoluteFilePath();
        }
        return false;
    }

    if (open(path, error)) {
        return true;
    }

    // A failed first migration must not leave a misleading, half-created save
    // behind. Existing files are never removed by this method.
    QFile::remove(fileInfo.absoluteFilePath());
    return false;
}

bool SaveDatabase::open(const QString& path, QString* error)
{
    close();

    qCInfo(sxSaveLog) << "Opening save database" << QFileInfo(path).absoluteFilePath();

    const QFileInfo fileInfo(path);
    if (!QDir().mkpath(fileInfo.absolutePath())) {
        if (error) {
            *error = "Could not create save directory: " + fileInfo.absolutePath();
        }
        return false;
    }

    if (!m_database->open(path, SqliteDatabase::OpenMode::ReadWriteCreate, error)) {
        qCWarning(sxSaveLog) << "Could not open save database"
                             << (error ? *error : QString());
        return false;
    }

    if (!ensureSchema(error)) {
        close();
        return false;
    }

    m_path = fileInfo.absoluteFilePath();
    qCInfo(sxSaveLog) << "Save database ready" << m_path;
    return true;
}

bool SaveDatabase::openExisting(const QString& path, QString* error)
{
    const QFileInfo fileInfo(path);
    if (!fileInfo.exists() || !fileInfo.isFile()) {
        if (error) {
            *error = "Save file does not exist: " + fileInfo.absoluteFilePath();
        }
        return false;
    }
    return open(path, error);
}

void SaveDatabase::close()
{
    if (m_database) {
        m_database->close();
    }
    m_path.clear();
}

bool SaveDatabase::isOpen() const
{
    return m_database && m_database->isOpen();
}

QSqlDatabase SaveDatabase::database() const
{
    return m_database->database();
}

QString SaveDatabase::path() const
{
    return m_path;
}

int SaveDatabase::schemaVersion(QString* error) const
{
    if (!isOpen()) {
        if (error) {
            *error = "Save database is not open.";
        }
        return -1;
    }

    QSqlQuery query(database());
    if (!query.exec("PRAGMA user_version") || !query.next()) {
        if (error) {
            *error = query.lastError().text();
        }
        return -1;
    }
    return query.value(0).toInt();
}

bool SaveDatabase::validate(QString* error) const
{
    return validateSchema(error);
}

bool SaveDatabase::validateWorldBinding(const QString& worldId,
                                        const QString& worldContentVersion,
                                        QString* error) const
{
    if (!isOpen()) {
        if (error) {
            *error = "Save database is not open.";
        }
        return false;
    }

    QSqlQuery query(database());
    query.prepare(R"SQL(
        SELECT world_id, world_content_version
        FROM save_metadata
        WHERE id = 1
    )SQL");
    if (!query.exec()) {
        if (error) {
            *error = query.lastError().text();
        }
        return false;
    }
    if (!query.next()) {
        if (error) {
            *error = "Save metadata row is missing.";
        }
        return false;
    }

    const QString storedWorldId = query.value(0).toString();
    const QString storedContentVersion = query.value(1).toString();
    if (storedWorldId != worldId || storedContentVersion != worldContentVersion) {
        if (error) {
            *error = QString("Save is bound to world '%1' (%2), not '%3' (%4).")
                         .arg(storedWorldId, storedContentVersion,
                              worldId, worldContentVersion);
        }
        return false;
    }
    return true;
}

QString SaveDatabase::defaultSaveDirectory()
{
    const QString applicationData =
        QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (!applicationData.isEmpty()) {
        return applicationData + "/saves";
    }

    return QCoreApplication::applicationDirPath() + "/saves";
}

bool SaveDatabase::ensureSchema(QString* error)
{
    if (!m_database->execute("PRAGMA foreign_keys = ON", error)) {
        return false;
    }

    const int version = schemaVersion(error);
    if (version < 0) {
        return false;
    }

    if (version == 0) {
        if (!migrateFromEmpty(error)) {
            return false;
        }
    } else if (version != 1) {
        if (error) {
            *error = QString("Unsupported save schema version %1.").arg(version);
        }
        return false;
    }

    return validateSchema(error);
}

bool SaveDatabase::migrateFromEmpty(QString* error)
{
    if (!m_database->transaction(error)) {
        return false;
    }

    const QStringList statements = {
        R"SQL(
            CREATE TABLE simulation_day (
                day_number INTEGER PRIMARY KEY,
                created_at_utc INTEGER NOT NULL,
                started_at_utc INTEGER NOT NULL,
                last_simulated_at_utc INTEGER NOT NULL,
                completed_at_utc INTEGER,
                status TEXT NOT NULL CHECK (status IN ('active', 'processing', 'completed', 'failed')),
                trigger TEXT NOT NULL CHECK (trigger IN ('save_creation', 'session_start', 'manual', 'system'))
            )
        )SQL",
        R"SQL(
            CREATE TABLE save_metadata (
                id INTEGER PRIMARY KEY CHECK (id = 1),
                schema_version INTEGER NOT NULL,
                save_name TEXT NOT NULL,
                world_id TEXT NOT NULL,
                world_content_version TEXT NOT NULL,
                game_version TEXT NOT NULL,
                created_at_utc INTEGER NOT NULL,
                last_played_at_utc INTEGER NOT NULL,
                current_simulation_day INTEGER NOT NULL,
                world_seed INTEGER NOT NULL,
                FOREIGN KEY (current_simulation_day) REFERENCES simulation_day(day_number)
            )
        )SQL",
        R"SQL(
            CREATE TABLE player_profile (
                id INTEGER PRIMARY KEY,
                display_name TEXT NOT NULL CHECK (length(trim(display_name)) > 0),
                callsign TEXT NOT NULL CHECK (length(trim(callsign)) > 0),
                experience TEXT NOT NULL,
                created_at_utc INTEGER NOT NULL
            )
        )SQL",
        R"SQL(
            CREATE TABLE company (
                id INTEGER PRIMARY KEY,
                owner_player_id INTEGER NOT NULL,
                name TEXT NOT NULL CHECK (length(trim(name)) > 0),
                short_name TEXT NOT NULL CHECK (length(trim(short_name)) > 0),
                focus TEXT NOT NULL,
                headquarters_airport_id TEXT NOT NULL,
                created_on_day INTEGER NOT NULL,
                status TEXT NOT NULL CHECK (status IN ('active', 'inactive', 'archived')),
                FOREIGN KEY (owner_player_id) REFERENCES player_profile(id),
                FOREIGN KEY (created_on_day) REFERENCES simulation_day(day_number)
            )
        )SQL",
        "CREATE INDEX idx_company_owner_player ON company(owner_player_id)",
        R"SQL(
            CREATE TABLE company_account (
                company_id INTEGER PRIMARY KEY,
                currency_code TEXT NOT NULL CHECK (length(currency_code) = 3),
                balance_minor INTEGER NOT NULL CHECK (balance_minor >= 0),
                updated_on_day INTEGER NOT NULL,
                FOREIGN KEY (company_id) REFERENCES company(id),
                FOREIGN KEY (updated_on_day) REFERENCES simulation_day(day_number)
            )
        )SQL",
        "PRAGMA user_version = 1"
    };

    for (const QString& statement : statements) {
        if (!m_database->execute(statement, error)) {
            m_database->rollback();
            return false;
        }
    }

    if (!m_database->commit(error)) {
        m_database->rollback();
        return false;
    }
    return true;
}

bool SaveDatabase::validateSchema(QString* error) const
{
    if (!isOpen()) {
        if (error) {
            *error = "Save database is not open.";
        }
        return false;
    }

    const QHash<QString, QStringList> requiredColumns = {
        {"simulation_day", {"day_number", "created_at_utc", "started_at_utc",
                             "last_simulated_at_utc", "completed_at_utc",
                             "status", "trigger"}},
        {"save_metadata", {"id", "schema_version", "save_name", "world_id",
                           "world_content_version", "game_version",
                           "created_at_utc", "last_played_at_utc",
                           "current_simulation_day", "world_seed"}},
        {"player_profile", {"id", "display_name", "callsign", "experience",
                             "created_at_utc"}},
        {"company", {"id", "owner_player_id", "name", "short_name", "focus",
                      "headquarters_airport_id", "created_on_day", "status"}},
        {"company_account", {"company_id", "currency_code", "balance_minor",
                              "updated_on_day"}}
    };

    for (auto it = requiredColumns.cbegin(); it != requiredColumns.cend(); ++it) {
        QSqlQuery query(database());
        if (!query.exec(QString("PRAGMA table_info(%1)").arg(it.key()))) {
            if (error) {
                *error = query.lastError().text();
            }
            return false;
        }

        QSet<QString> actualColumns;
        while (query.next()) {
            actualColumns.insert(query.value(1).toString());
        }

        for (const QString& column : it.value()) {
            if (!actualColumns.contains(column)) {
                if (error) {
                    *error = QString("Save schema is missing %1.%2.")
                                 .arg(it.key(), column);
                }
                return false;
            }
        }
    }
    return true;
}
