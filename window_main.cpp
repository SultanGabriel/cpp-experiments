#include "window_main.h"


#include "render/globeview.h"
#include "render/overlay_feature_mapper.h"

#include "ui/debug_controls_dock.h"
#include "ui/feature_details_dock.h"
#include "ui/flight_plan_dock.h"
#include "ui/search_dock.h"

#include <QDebug>
#include <QVector>
#include <QDockWidget>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  setupCentralGlobe();
  setupDatabase();
  setupDocks();
  bindUiSignals();

  setWindowTitle("SX World Sphere");
}
MainWindow::~MainWindow() = default;

void MainWindow::setupCentralGlobe() {
  m_globe = new GlobeView(this);
  setCentralWidget(m_globe);

 QVector<MarkerInstance> testMarkers;

    MarkerInstance eddf;
    eddf.localPosition = OverlayFeatureMapper::geoToSphere(50.0379, 8.5622);
    eddf.size = 0.018f;
    eddf.color = QVector4D(1.0f, 0.7f, 0.1f, 1.0f);
    testMarkers.push_back(eddf);

    MarkerInstance egll;
    egll.localPosition = OverlayFeatureMapper::geoToSphere(51.4700, -0.4543);
    egll.size = 0.018f;
    egll.color = QVector4D(0.2f, 0.8f, 1.0f, 1.0f);
    testMarkers.push_back(egll);

    MarkerInstance kjfk;
    kjfk.localPosition = OverlayFeatureMapper::geoToSphere(40.6413, -73.7781);
    kjfk.size = 0.018f;
    kjfk.color = QVector4D(1.0f, 0.2f, 0.2f, 1.0f);
    testMarkers.push_back(kjfk);

    m_globe->setAirportMarkers(testMarkers);

}

void MainWindow::setupDatabase()
{
    if (!m_lnmDb.openReadOnly("little_navmap_msfs24.sqlite")) {
        qWarning() << "Could not open LNM database";
        return;
    }

    auto db = m_lnmDb.db();

    m_airportRepo = std::make_unique<AirportRepository>(db);
    m_overlayDataService =
        std::make_unique<OverlayDataService>(m_airportRepo.get());

    auto airportMarkers = m_overlayDataService->loadAirportMarkers(1000);
    m_globe->setAirportMarkers(airportMarkers);
}

void MainWindow::setupDocks() {
  // Left: Flight plan
  auto *flightPlanDockWidget = new QDockWidget(tr("Flight Plan"), this);
  m_flightPlanDock = new FlightPlanDock(flightPlanDockWidget);
  flightPlanDockWidget->setWidget(m_flightPlanDock);
  flightPlanDockWidget->setFeatures(
      QDockWidget::DockWidgetClosable |
      QDockWidget::DockWidgetMovable |
      QDockWidget::DockWidgetFloatable |
      QDockWidget::DockWidgetVerticalTitleBar);
  addDockWidget(Qt::LeftDockWidgetArea, flightPlanDockWidget);

  // Right: Debug/render controls
  auto *debugDockWidget = new QDockWidget(tr("Debug Controls"), this);
  m_debugControlsDock = new DebugControlsDock(debugDockWidget);
  debugDockWidget->setWidget(m_debugControlsDock);
  debugDockWidget->setFeatures(
      QDockWidget::DockWidgetClosable |
      QDockWidget::DockWidgetMovable |
      QDockWidget::DockWidgetFloatable |
      QDockWidget::DockWidgetVerticalTitleBar);
  addDockWidget(Qt::RightDockWidgetArea, debugDockWidget);

  // Right: Search, tabbed with Debug Controls
  auto *searchDockWidget = new QDockWidget(tr("Search"), this);
  m_searchDock = new SearchDock(searchDockWidget);
  searchDockWidget->setWidget(m_searchDock);
  searchDockWidget->setFeatures(
      QDockWidget::DockWidgetClosable |
      QDockWidget::DockWidgetMovable |
      QDockWidget::DockWidgetFloatable |
      QDockWidget::DockWidgetVerticalTitleBar);
  addDockWidget(Qt::RightDockWidgetArea, searchDockWidget);

  tabifyDockWidget(debugDockWidget, searchDockWidget);
  debugDockWidget->raise();

  // Bottom or right: Feature details
  auto *detailsDockWidget = new QDockWidget(tr("Feature Details"), this);
  m_featureDetailsDock = new FeatureDetailsDock(detailsDockWidget);
  detailsDockWidget->setWidget(m_featureDetailsDock);
  detailsDockWidget->setFeatures(
      QDockWidget::DockWidgetClosable |
      QDockWidget::DockWidgetMovable |
      QDockWidget::DockWidgetFloatable |
      QDockWidget::DockWidgetVerticalTitleBar);
  addDockWidget(Qt::BottomDockWidgetArea, detailsDockWidget);
}

void MainWindow::bindUiSignals() {
  // Render/debug controls -> GlobeView
  connect(m_debugControlsDock, &DebugControlsDock::sunAngleChanged, m_globe,
          &GlobeView::setSunAngleDegrees);

  connect(m_debugControlsDock, &DebugControlsDock::nightStrengthChanged,
          m_globe, &GlobeView::setNightStrength);

  connect(m_debugControlsDock, &DebugControlsDock::twilightSoftnessChanged,
          m_globe, &GlobeView::setTwilightSoftness);

  // Layer toggles: for now debug only.
  // Later these go into LayerManager.
  connect(m_debugControlsDock, &DebugControlsDock::airportsVisibleChanged,
      m_globe, &GlobeView::setAirportsVisible);
          //[](bool visible) { qDebug() << "Airports visible:" << visible;

  connect(m_debugControlsDock, &DebugControlsDock::waypointsVisibleChanged,
          this,
          [](bool visible) { qDebug() << "Waypoints visible:" << visible; });

  connect(m_debugControlsDock, &DebugControlsDock::vorsVisibleChanged, this,
          [](bool visible) { qDebug() << "VORs visible:" << visible; });

  connect(m_debugControlsDock, &DebugControlsDock::ndbsVisibleChanged, this,
          [](bool visible) { qDebug() << "NDBs visible:" << visible; });

  connect(m_debugControlsDock, &DebugControlsDock::runwaysVisibleChanged, this,
          [](bool visible) { qDebug() << "Runways visible:" << visible; });

  // Search: for now mock behavior.
  // Later this calls LnmQueryService.
  connect(m_searchDock, &SearchDock::searchRequested, this,
          [this](const QString &text, bool airports, bool waypoints, bool vors,
                 bool ndbs) {
            qDebug() << "Search requested:" << text << "airports=" << airports
                     << "waypoints=" << waypoints << "vors=" << vors
                     << "ndbs=" << ndbs;

            m_searchDock->clearResults();

            if (text.trimmed().isEmpty()) {
              m_searchDock->setStatusText("Enter a search query.");
              return;
            }

            // Mock results for now.
            m_searchDock->addResult("AIRPORT EDDF - Frankfurt Main",
                                    QVariant("airport:EDDF"));
            m_searchDock->addResult("VOR FFM - Frankfurt", QVariant("vor:FFM"));
            m_searchDock->addResult("WPT SOBRA", QVariant("waypoint:SOBRA"));

            m_searchDock->setStatusText(
                "Mock search results shown. DB binding comes next.");
          });

  connect(m_searchDock, &SearchDock::resultSelected, this,
          [this](const QVariant &payload) {
            const QString value = payload.toString();

            qDebug() << "Search result selected:" << value;

            m_featureDetailsDock->setTitleText("Selected Feature");
            m_featureDetailsDock->setDetailsText(
                "Payload: " + value +
                "\n\n"
                "Later this will load full airport/navaid/waypoint details.");
          });

  // Flight plan: for now mock behavior.
  // Later this goes into RouteParser / FlightPlanService.
  connect(
      m_flightPlanDock, &FlightPlanDock::routeTextSubmitted, this,
      [this](const QString &routeText) {
        qDebug() << "Route submitted:" << routeText;

        m_featureDetailsDock->setTitleText("Route Submitted");
        m_featureDetailsDock->setDetailsText(
            "Route string:\n" + routeText +
            "\n\n"
            "Later this will parse DCT, airways, fixes, SID/STAR/approach.");
      });
}
