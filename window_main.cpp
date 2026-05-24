#include "window_main.h"

#include "render/globeview.h"

#include "ui/debug_controls_dock.h"
#include "ui/feature_details_dock.h"
#include "ui/flight_plan_dock.h"
#include "ui/search_dock.h"

#include <QDebug>
#include <QDockWidget>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  setupCentralGlobe();
  setupDocks();
  bindUiSignals();

  setWindowTitle("SX World Sphere");
}
MainWindow::~MainWindow() = default;

void MainWindow::setupCentralGlobe() {
  m_globe = new GlobeView(this);
  setCentralWidget(m_globe);
}

void MainWindow::setupDocks() {
  // Left: Flight plan
  auto *flightPlanDockWidget = new QDockWidget(tr("Flight Plan"), this);
  m_flightPlanDock = new FlightPlanDock(flightPlanDockWidget);
  flightPlanDockWidget->setWidget(m_flightPlanDock);
  flightPlanDockWidget->setFeatures(QDockWidget::AllDockWidgetFeatures);
  addDockWidget(Qt::LeftDockWidgetArea, flightPlanDockWidget);

  // Right: Debug/render controls
  auto *debugDockWidget = new QDockWidget(tr("Debug Controls"), this);
  m_debugControlsDock = new DebugControlsDock(debugDockWidget);
  debugDockWidget->setWidget(m_debugControlsDock);
  debugDockWidget->setFeatures(QDockWidget::AllDockWidgetFeatures);
  addDockWidget(Qt::RightDockWidgetArea, debugDockWidget);

  // Right: Search, tabbed with Debug Controls
  auto *searchDockWidget = new QDockWidget(tr("Search"), this);
  m_searchDock = new SearchDock(searchDockWidget);
  searchDockWidget->setWidget(m_searchDock);
  searchDockWidget->setFeatures(QDockWidget::AllDockWidgetFeatures);
  addDockWidget(Qt::RightDockWidgetArea, searchDockWidget);

  tabifyDockWidget(debugDockWidget, searchDockWidget);
  debugDockWidget->raise();

  // Bottom or right: Feature details
  auto *detailsDockWidget = new QDockWidget(tr("Feature Details"), this);
  m_featureDetailsDock = new FeatureDetailsDock(detailsDockWidget);
  detailsDockWidget->setWidget(m_featureDetailsDock);
  detailsDockWidget->setFeatures(QDockWidget::AllDockWidgetFeatures);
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
  connect(m_debugControlsDock, &DebugControlsDock::airportsVisibleChanged, this,
          [](bool visible) { qDebug() << "Airports visible:" << visible; });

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
