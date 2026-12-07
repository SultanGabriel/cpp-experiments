#pragma once
#include <QSqlDatabase>
#include <QString>
#include <QStringList>
#include <QVector>

#include "domain/airport.h"

class QSqlQuery;

struct AirportQuery {
    QString text;
    QString ident;
    QString icao;
    QString city;
    QString country;
    int minRunways = 0;
    int minLongestRunway = 0;
    int minApproaches = 0;
    int maxResults = 500000;
    int pageSize = 250;
    int page = 0;
    QString sortKey = "ident";
    bool sortDescending = false;
    bool includeTotal = true;
    bool selectedOnly = false;
    QVector<int> selectedAirportIds;
};

struct AirportPage {
    QVector<Airport> airports;
    int totalCount = 0;
};
struct AirportNearestResult {
    Airport airport;
    double distanceNm = 0.0;
    double bearingDegrees = 0.0;
    bool found = false;
};

class AirportRepository {
public:
    explicit AirportRepository(QSqlDatabase db);

    QVector<Airport> majorAirports(int limit = 3000);
    QVector<Airport> findByIdentifiers(const QStringList& identifiers,
                                       QString* error = nullptr);
    AirportNearestResult findNearest(double latitudeDegrees, double longitudeDegrees,
                                     double maxDistanceNm, QString* error = nullptr);
    QStringList distinctAirportLocations(QString* error = nullptr) const;
    AirportPage queryPage(const AirportQuery& query, QString* error = nullptr);
    // FIXME QVector<Airport> search(const QString& text, int limit = 50);
    // FIXME Airport getById(int id);

private:
    Airport mapRow(const QSqlQuery& q) const;
    QSqlDatabase m_db;
};
