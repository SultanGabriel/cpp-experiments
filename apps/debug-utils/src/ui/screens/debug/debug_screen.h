#pragma once

#include <QWidget>

#include <memory>

#include "../../../database/airport_repository.h"
#include "../../../database/lnm_database.h"
#include "../../../database/overlay_data_service.h"
#include "../../../database/airport_context_resolver.h"

class QDockWidget;
class QMainWindow;
class GlobeView;
class FlightPlanDock;
class DebugControlsDock;
class SearchDock;
class FeatureDetailsDock;
class Msfs24ConnectionDock;
class Msfs24AircraftStateExplorer;
class QTimer;

class DebugScreen : public QWidget {
    Q_OBJECT

public:
    explicit DebugScreen(QMainWindow* host, QWidget* parent = nullptr);

    void setDocksVisible(bool visible);

private:
    void setupCentralGlobe();
    void setupDatabase();
    void setupDocks();
    void bindUiSignals();

private:
    QMainWindow* m_host = nullptr;
    GlobeView* m_globe = nullptr;

    QDockWidget* m_flightPlanDockWidget = nullptr;
    QDockWidget* m_debugDockWidget = nullptr;
    QDockWidget* m_searchDockWidget = nullptr;
    QDockWidget* m_featureDetailsDockWidget = nullptr;
    QDockWidget* m_msfs24DockWidget = nullptr;
    QDockWidget* m_msfs24StateDockWidget = nullptr;

    FlightPlanDock* m_flightPlanDock = nullptr;
    DebugControlsDock* m_debugControlsDock = nullptr;
    SearchDock* m_searchDock = nullptr;
    FeatureDetailsDock* m_featureDetailsDock = nullptr;
    Msfs24ConnectionDock* m_msfs24Dock = nullptr;
    Msfs24AircraftStateExplorer* m_msfs24StateExplorer = nullptr;

    LnmDatabase m_lnmDb;
    std::unique_ptr<AirportRepository> m_airportRepo;
    std::unique_ptr<OverlayDataService> m_overlayDataService;
    std::unique_ptr<AirportContextResolver> m_airportContextResolver;
    QTimer* m_airportContextTimer = nullptr;
    sx::msfs24::Msfs24TelemetrySnapshot m_latestMsfs24Telemetry;
    bool m_followAircraftContext = true;
};
