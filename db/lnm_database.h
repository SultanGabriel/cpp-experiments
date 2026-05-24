#pragma once
#include <QSqlDatabase>
#include <QString>

class LnmDatabase {
public:
    bool openReadOnly(const QString& path);
    QSqlDatabase db() const;

private:
    QString m_connectionName = "lnm_db";
};