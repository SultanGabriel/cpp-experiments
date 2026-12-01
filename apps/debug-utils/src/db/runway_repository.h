#pragma once
#include <QSqlDatabase>
#include <QVector>
#include "domain/runway.h"

class RunwayRepository {
public:
    explicit RunwayRepository(QSqlDatabase db);


    QVector<Runway> forAirport(int airportId);
private:
    QSqlDatabase m_db;
};
