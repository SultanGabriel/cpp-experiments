#include "world_database.h"

#include "../game_logging_categories.h"

#include "database/sqlite_database.h"
#include "logging/logging_categories.h"

#include <QCoreApplication>
#include <QFileInfo>
#include <QUuid>

WorldDatabase::WorldDatabase()
    : m_database(new SqliteDatabase(
          "sx_game_world_" + QUuid::createUuid().toString(QUuid::WithoutBraces)))
{
}

WorldDatabase::~WorldDatabase()
{
    close();
    delete m_database;
    m_database = nullptr;
}

bool WorldDatabase::open(const QString& path, QString* error)
{
    close();

    qCInfo(sxWorldLog) << "Opening world database" << QFileInfo(path).absoluteFilePath();

    if (!m_database->open(path, SqliteDatabase::OpenMode::ReadOnly, error)) {
        qCWarning(sxWorldLog) << "Could not open world database"
                              << (error ? *error : QString());
        return false;
    }

    m_path = QFileInfo(path).absoluteFilePath();
    qCInfo(sxWorldLog) << "World database opened" << m_path;
    return true;
}

void WorldDatabase::close()
{
    if (m_database) {
        m_database->close();
    }
    m_path.clear();
}

bool WorldDatabase::isOpen() const
{
    return m_database && m_database->isOpen();
}

QSqlDatabase WorldDatabase::database() const
{
    return m_database->database();
}

QString WorldDatabase::path() const
{
    return m_path;
}

QString WorldDatabase::defaultPath()
{
    // FIXME {SX-TASK}: Add a world-selection/configuration layer once the
    // game supports multiple installed world databases.
    const QString applicationDirectory = QCoreApplication::applicationDirPath();
    const QString besideExecutable = applicationDirectory + "/sx-world.db";
    if (QFileInfo::exists(besideExecutable)) {
        return besideExecutable;
    }

    const QString dataDirectory = applicationDirectory + "/data/sx-world.db";
    if (QFileInfo::exists(dataDirectory)) {
        return dataDirectory;
    }

    // Return the normal deployment path even when it does not exist yet. The
    // caller can then show a useful error containing the expected location.
    return besideExecutable;
}
