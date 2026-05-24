#pragma once
#include <QSqlDatabase>
#include <QVector>
#include "../domain/airport.h"

class AirportRepository {
public:
    explicit AirportRepository(QSqlDatabase db);

    QVector<Airport> search(const QString& text, int limit = 50);
    QVector<Airport> majorAirports(int limit = 3000);
    Airport getById(int id);

private:
    Airport mapRow(const QSqlQuery& q) const;
    QSqlDatabase m_db;
};