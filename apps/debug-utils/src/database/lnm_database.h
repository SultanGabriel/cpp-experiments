#pragma once
#include <QSqlDatabase>
#include <QString>

#include "database/sqlite_database.h"

class LnmDatabase {
public:
    bool openReadOnly(const QString& path);
    QSqlDatabase db() const;

private:
    SqliteDatabase m_database{"lnm_db"};
};
