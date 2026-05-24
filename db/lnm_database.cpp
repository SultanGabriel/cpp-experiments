#include "lnm_database.h"
#include <QSqlError>
#include <QDebug>

bool LnmDatabase::openReadOnly(const QString& path)
{
    auto db = QSqlDatabase::addDatabase("QSQLITE", m_connectionName);
    db.setDatabaseName(path);
    db.setConnectOptions("QSQLITE_OPEN_READONLY");

    if (!db.open()) {
        qWarning() << db.lastError().text();
        return false;
    }

    return true;
}

QSqlDatabase LnmDatabase::db() const
{
    return QSqlDatabase::database(m_connectionName);
}