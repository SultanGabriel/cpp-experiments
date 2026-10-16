#pragma once

#include <QSqlDatabase>
#include <QString>

class SqliteDatabase {
public:
    enum class OpenMode {
        ReadOnly,
        ReadWriteCreate
    };

    explicit SqliteDatabase(QString connectionName);
    ~SqliteDatabase();

    SqliteDatabase(const SqliteDatabase&) = delete;
    SqliteDatabase& operator=(const SqliteDatabase&) = delete;

    bool open(const QString& path,
              OpenMode mode,
              QString* error = nullptr);
    void close();

    bool isOpen() const;
    QSqlDatabase database() const;
    QString lastError() const;

    bool execute(const QString& sql, QString* error = nullptr) const;
    bool transaction(QString* error = nullptr);
    bool commit(QString* error = nullptr);
    bool rollback(QString* error = nullptr);

private:
    QString m_connectionName;
    QSqlDatabase m_database;
};
