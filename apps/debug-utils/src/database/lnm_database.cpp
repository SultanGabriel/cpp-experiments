#include "lnm_database.h"

#include <QDebug>

bool LnmDatabase::openReadOnly(const QString& path)
{
    QString error;
    if (!m_database.open(path, SqliteDatabase::OpenMode::ReadOnly, &error)) {
        qWarning() << error;
        return false;
    }

    return true;
}

QSqlDatabase LnmDatabase::db() const
{
    return m_database.database();
}
