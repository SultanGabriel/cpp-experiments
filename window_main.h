#pragma once

#include <QMainWindow>

#include "db/lnm_database.h"
#include "db/airport_repository.h"
#include "db/overlay_data_service.h"


class GlobeView;
class FlightPlanDock;
class DebugControlsDock;
class SearchDock;
class FeatureDetailsDock;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private:
    void setupCentralGlobe();
    void setupDatabase();
    void setupDocks();
    void bindUiSignals();

private:
    GlobeView* m_globe = nullptr;

    FlightPlanDock* m_flightPlanDock = nullptr;
    DebugControlsDock* m_debugControlsDock = nullptr;
    SearchDock* m_searchDock = nullptr;
    FeatureDetailsDock* m_featureDetailsDock = nullptr;

	LnmDatabase m_lnmDb;

	std::unique_ptr<AirportRepository> m_airportRepo;
	std::unique_ptr<OverlayDataService> m_overlayDataService;
};
