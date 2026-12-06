#include "save_session.h"

#include "../game_logging_categories.h"

#include "logging/logging_categories.h"
#include "save_database.h"
#include "save_repository.h"
#include "world/world_repository.h"

#include <QFileInfo>

SaveSession::SaveSession()
    : m_saveDatabase(new SaveDatabase)
{
}

SaveSession::~SaveSession()
{
    close();
    delete m_saveDatabase;
    m_saveDatabase = nullptr;
}

bool SaveSession::open(const QString& savePath,
                       const QString& worldPath,
                       QString* error)
{
    close();

    if (!m_worldDatabase.open(worldPath, error)) {
        return false;
    }

    QString worldError;
    WorldMetadata world;
    {
        WorldRepository worldRepository(m_worldDatabase.database());
        world = worldRepository.metadata(&worldError);
    }
    if (world.worldId.isEmpty() || world.contentVersion.isEmpty()) {
        if (error) {
            *error = worldError.isEmpty()
                ? QString("World database metadata is incomplete.")
                : worldError;
        }
        m_worldDatabase.close();
        return false;
    }

    if (!m_saveDatabase->openExisting(savePath, error)) {
        m_worldDatabase.close();
        return false;
    }

    if (!m_saveDatabase->validate(error)
        || !m_saveDatabase->validateWorldBinding(
               world.worldId, world.contentVersion, error)) {
        close();
        return false;
    }

    bool loaded = false;
    {
        SaveRepository repository(m_saveDatabase->database());
        loaded = repository.validateInitialState(error)
            && repository.markLastPlayed(error)
            && repository.loadSummary(m_summary, error);
    }
    if (!loaded) {
        close();
        return false;
    }

    m_savePath = QFileInfo(savePath).absoluteFilePath();
    m_summary.path = m_savePath;
    qCInfo(sxSaveLog) << "Save session loaded" << m_savePath
                      << "world" << world.worldId
                      << "day" << m_summary.metadata.currentSimulationDay;
    return true;
}

void SaveSession::close()
{
    if (m_saveDatabase) {
        m_saveDatabase->close();
    }
    m_worldDatabase.close();
    m_savePath.clear();
    m_summary = {};
}

bool SaveSession::isOpen() const
{
    return m_saveDatabase && m_saveDatabase->isOpen()
        && m_worldDatabase.isOpen();
}

QString SaveSession::savePath() const
{
    return m_savePath;
}

const SaveSummary& SaveSession::summary() const
{
    return m_summary;
}
