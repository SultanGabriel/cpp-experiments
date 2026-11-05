#pragma once

#include <QString>

class QSqlDatabase;
class SqliteDatabase;

class WorldDatabase final {
public:
    WorldDatabase();
    ~WorldDatabase();

    WorldDatabase(const WorldDatabase&) = delete;
    WorldDatabase& operator=(const WorldDatabase&) = delete;

    // Opens world.db read-only. The game must never mutate world content.
    bool open(const QString& path, QString* error = nullptr);
    void close();

    bool isOpen() const;
    [[nodiscard]] QSqlDatabase database() const;
    QString path() const;

    // Resolves the installed/development copy beside the executable.
    static QString defaultPath();

private:
    SqliteDatabase* m_database = nullptr;
    QString m_path;
};
