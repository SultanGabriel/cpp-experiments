#include "sqlite_database.h"

#include <QSqlError>
#include <QSqlQuery>

#include <utility>

SqliteDatabase::SqliteDatabase(QString connectionName)
    : m_connectionName(std::move(connectionName))
{
}

SqliteDatabase::~SqliteDatabase()
{
    close();
}

bool SqliteDatabase::open(const QString& path,
                          OpenMode mode,
                          QString* error)
{
    close();

    m_database = QSqlDatabase::addDatabase("QSQLITE", m_connectionName);
    m_database.setDatabaseName(path);
    if (mode == OpenMode::ReadOnly) {
        m_database.setConnectOptions("QSQLITE_OPEN_READONLY");
    } else {
        m_database.setConnectOptions("QSQLITE_OPEN_READWRITE;QSQLITE_OPEN_CREATE");
    }

    if (m_database.open()) {
        return true;
    }

    if (error) {
        *error = m_database.lastError().text();
    }
    close();
    return false;
}

void SqliteDatabase::close()
{
    if (!m_database.isValid()) {
        return;
    }

    if (m_database.isOpen()) {
        m_database.close();
    }

    m_database = QSqlDatabase();
    QSqlDatabase::removeDatabase(m_connectionName);
}

bool SqliteDatabase::isOpen() const
{
    return m_database.isValid() && m_database.isOpen();
}

QSqlDatabase SqliteDatabase::database() const
{
    return m_database;
}

QString SqliteDatabase::lastError() const
{
    return m_database.lastError().text();
}

bool SqliteDatabase::execute(const QString& sql, QString* error) const
{
    QSqlQuery query(m_database);
    if (query.exec(sql)) {
        return true;
    }

    if (error) {
        *error = query.lastError().text();
    }
    return false;
}

bool SqliteDatabase::transaction(QString* error)
{
    if (m_database.transaction()) {
        return true;
    }

    if (error) {
        *error = m_database.lastError().text();
    }
    return false;
}

bool SqliteDatabase::commit(QString* error)
{
    if (m_database.commit()) {
        return true;
    }

    if (error) {
        *error = m_database.lastError().text();
    }
    return false;
}

bool SqliteDatabase::rollback(QString* error)
{
    if (m_database.rollback()) {
        return true;
    }

    if (error) {
        *error = m_database.lastError().text();
    }
    return false;
}
