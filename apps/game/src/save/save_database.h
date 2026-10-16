#pragma once

#include <QString>

class QSqlDatabase;
class SqliteDatabase;

class SaveDatabase final {
public:
    SaveDatabase();
    ~SaveDatabase();

    SaveDatabase(const SaveDatabase&) = delete;
    SaveDatabase& operator=(const SaveDatabase&) = delete;

    // Opens a save read/write and creates the small v0 schema if necessary.
    bool open(const QString& path, QString* error = nullptr);
    void close();

    bool isOpen() const;
    QSqlDatabase database() const;
    QString path() const;

    static QString defaultSaveDirectory();

private:
    bool ensureSchema(QString* error);

    SqliteDatabase* m_database = nullptr;
    QString m_path;
};
