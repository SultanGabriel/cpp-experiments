#pragma once

#include <QSqlDatabase>
#include <QString>

class SqliteDatabase {
public:
    enum class OpenMode {
        ReadOnly,
        ReadWriteCreate
    };

    // The connection name must be unique among live Qt SQL connections in
    // this process. The wrapper is thread-affine through Qt SQL: use it only
    // from the thread that created it.
    explicit SqliteDatabase(QString connectionName);
    ~SqliteDatabase();

    SqliteDatabase(const SqliteDatabase&) = delete;
    SqliteDatabase& operator=(const SqliteDatabase&) = delete;

    bool open(const QString& path,
              OpenMode mode,
              QString* error = nullptr);
    // Before close(), callers must destroy QSqlQuery objects and release
    // copied QSqlDatabase handles obtained from database(). close() closes
    // and removes the named Qt connection.
    void close();

    bool isOpen() const;
    // Returns a Qt handle that refers to this connection; it is not an
    // independent database lifetime.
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
