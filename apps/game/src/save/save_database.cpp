#include "save_database.h"

#include "database/sqlite_database.h"
#include "logging/logging_categories.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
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
    // v0 intentionally stores only durable identity and company state. Market
    // rows are not copied for every airport; they will be created lazily when
    // the simulation first needs them.
    const QStringList statements = {
        "PRAGMA foreign_keys = ON",
        R"SQL(
            CREATE TABLE IF NOT EXISTS save_metadata (
                id INTEGER PRIMARY KEY CHECK (id = 1),
                save_name TEXT NOT NULL,
                world_id TEXT NOT NULL,
                world_content_version TEXT NOT NULL,
                game_version TEXT NOT NULL,
                created_at INTEGER NOT NULL,
                last_played_at INTEGER NOT NULL,
                simulation_time INTEGER NOT NULL DEFAULT 0,
                world_seed INTEGER NOT NULL
            )
        )SQL",
        R"SQL(
            CREATE TABLE IF NOT EXISTS company (
                id INTEGER PRIMARY KEY,
                name TEXT NOT NULL,
                short_name TEXT NOT NULL,
                focus TEXT NOT NULL,
                headquarters_airport_id TEXT NOT NULL
            )
        )SQL",
        R"SQL(
            CREATE TABLE IF NOT EXISTS company_account (
                company_id INTEGER PRIMARY KEY,
                balance REAL NOT NULL,
                FOREIGN KEY (company_id) REFERENCES company(id)
            )
        )SQL"
    };

    for (const QString& statement : statements) {
        if (!m_database->execute(statement, error)) {
            return false;
        }
    }

    // This is the save schema version, separate from world_metadata.schema_version.
    return m_database->execute("PRAGMA user_version = 1", error);
}
