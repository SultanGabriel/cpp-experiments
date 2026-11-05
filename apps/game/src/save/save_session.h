#pragma once

#include "save_types.h"
#include "world/world_database.h"

#include <QString>

class SaveDatabase;

class SaveSession final {
public:
    SaveSession();
    ~SaveSession();

    SaveSession(const SaveSession&) = delete;
    SaveSession& operator=(const SaveSession&) = delete;

    // Opens, migrates, validates, and loads one complete save against the
    // selected immutable world database.
    bool open(const QString& savePath,
              const QString& worldPath,
              QString* error = nullptr);
    void close();

    bool isOpen() const;
    QString savePath() const;
    const SaveSummary& summary() const;

private:
    SaveDatabase* m_saveDatabase = nullptr;
    WorldDatabase m_worldDatabase;
    SaveSummary m_summary;
    QString m_savePath;
};
