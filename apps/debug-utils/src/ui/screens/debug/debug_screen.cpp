#include "debug_screen.h"

#include "render/globeview.h"
#include "render/overlay_feature_mapper.h"

#include "ui/debug_controls_dock.h"
#include "ui/feature_details_dock.h"
#include "ui/flight_plan_dock.h"
#include "ui/msfs24_connection_dock.h"
#include "ui/msfs24_aircraft_state_explorer.h"
#include "ui/search_dock.h"

#include <QDebug>
#include <QDockWidget>
#include <QLabel>
#include <QList>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QVariant>
#include <QVector>
#include <QTimer>
#include <QCheckBox>
#include <QSqlQuery>
#include <QSqlError>

namespace {

QDockWidget::DockWidgetFeatures allDockWidgetFeatures()
{
    return QDockWidget::DockWidgetClosable |
           QDockWidget::DockWidgetMovable |
           QDockWidget::DockWidgetFloatable |
           QDockWidget::DockWidgetVerticalTitleBar;
}

} // namespace

DebugScreen::DebugScreen(QMainWindow* host, QWidget* parent)
    : QWidget(parent),
      m_host(host)
{
    setObjectName("debugScreen");
    setupCentralGlobe();
    setupDatabase();
    setupDocks();
    bindUiSignals();
    setDocksVisible(false);
}

void DebugScreen::setupCentralGlobe()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(new QLabel("Debug globe workspace", this));

    m_globe = new GlobeView(this);
    layout->addWidget(m_globe, 1);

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

void DebugScreen::setupDatabase()
{
    if (!m_lnmDb.openReadOnly("little_navmap_msfs24.sqlite")) {
        qWarning() << "Could not open LNM database";
        return;
    }

    auto db = m_lnmDb.db();
    QSqlQuery schema(db);
    if (!schema.exec(QStringLiteral("SELECT name FROM sqlite_master WHERE type='table' AND name IN ('airport','runway')"))) {
        qWarning() << "LNM schema validation failed:" << schema.lastError().text();
        return;
    }
    int tableCount = 0; while (schema.next()) ++tableCount;
    if (tableCount < 2) { qWarning() << "LNM database is missing airport/runway tables"; return; }
    QString validationError;
    if (AirportRepository(db).findByIdentifiers({QStringLiteral("EDDF")}, &validationError).isEmpty()) {
        qWarning() << "LNM airport validation query returned no EDDF:" << validationError;
    }
    m_airportRepo = std::make_unique<AirportRepository>(db);
    m_overlayDataService =
        std::make_unique<OverlayDataService>(m_airportRepo.get());
    m_airportContextResolver = std::make_unique<AirportContextResolver>(m_airportRepo.get());

    auto airportMarkers = m_overlayDataService->loadAirportMarkers(1000);
    m_globe->setAirportMarkers(airportMarkers);
}

void DebugScreen::setupDocks()
{
    m_flightPlanDockWidget = new QDockWidget(tr("Flight Plan"), m_host);
    m_flightPlanDock = new FlightPlanDock(m_flightPlanDockWidget);
    m_flightPlanDockWidget->setWidget(m_flightPlanDock);
    m_flightPlanDockWidget->setFeatures(allDockWidgetFeatures());
    m_host->addDockWidget(Qt::LeftDockWidgetArea, m_flightPlanDockWidget);

    m_debugDockWidget = new QDockWidget(tr("Debug Controls"), m_host);
    m_debugControlsDock = new DebugControlsDock(m_debugDockWidget);
    m_debugDockWidget->setWidget(m_debugControlsDock);
    m_debugDockWidget->setFeatures(allDockWidgetFeatures());
    m_host->addDockWidget(Qt::RightDockWidgetArea, m_debugDockWidget);

    m_searchDockWidget = new QDockWidget(tr("Search"), m_host);
    m_searchDock = new SearchDock(m_searchDockWidget);
    m_searchDockWidget->setWidget(m_searchDock);
    m_searchDockWidget->setFeatures(allDockWidgetFeatures());
    m_host->addDockWidget(Qt::RightDockWidgetArea, m_searchDockWidget);
    m_host->tabifyDockWidget(m_debugDockWidget, m_searchDockWidget);
    m_debugDockWidget->raise();

    m_featureDetailsDockWidget = new QDockWidget(tr("Feature Details"), m_host);
    m_featureDetailsDock = new FeatureDetailsDock(m_featureDetailsDockWidget);
    m_featureDetailsDockWidget->setWidget(m_featureDetailsDock);
    m_featureDetailsDockWidget->setFeatures(allDockWidgetFeatures());
    m_host->addDockWidget(Qt::BottomDockWidgetArea, m_featureDetailsDockWidget);

    m_msfs24DockWidget = new QDockWidget(tr("MSFS24 Lab"), m_host);
    m_msfs24Dock = new Msfs24ConnectionDock(m_msfs24DockWidget);
    m_msfs24DockWidget->setWidget(m_msfs24Dock);
    m_msfs24DockWidget->setFeatures(allDockWidgetFeatures());
    m_host->addDockWidget(Qt::RightDockWidgetArea, m_msfs24DockWidget);
    m_host->tabifyDockWidget(m_debugDockWidget, m_msfs24DockWidget);

    m_msfs24StateDockWidget = new QDockWidget(tr("MSFS24 Aircraft State"), m_host);
    m_msfs24StateExplorer = new Msfs24AircraftStateExplorer(
        m_msfs24Dock->connection(), m_msfs24StateDockWidget);
    m_msfs24StateDockWidget->setWidget(m_msfs24StateExplorer);
    m_msfs24StateDockWidget->setFeatures(allDockWidgetFeatures());
    m_host->addDockWidget(Qt::BottomDockWidgetArea, m_msfs24StateDockWidget);

    connect(m_msfs24Dock, &Msfs24ConnectionDock::telemetryUpdated,
            this, [this](const sx::msfs24::Msfs24TelemetrySnapshot& snapshot) {
                m_latestMsfs24Telemetry = snapshot;
                if (m_followAircraftContext && m_airportContextTimer && !m_airportContextTimer->isActive()) m_airportContextTimer->start();
                MarkerInstance aircraft;
                aircraft.localPosition = OverlayFeatureMapper::geoToSphere(
                    snapshot.latitudeDegrees, snapshot.longitudeDegrees);
                aircraft.size = 0.028f;
                aircraft.color = QVector4D(0.2f, 1.0f, 0.35f, 1.0f);
                m_globe->setAirportMarkers(QVector<MarkerInstance>{aircraft});
            });
    m_airportContextTimer = new QTimer(this);
    m_airportContextTimer->setSingleShot(true);
    m_airportContextTimer->setInterval(1000);
    connect(m_airportContextTimer, &QTimer::timeout, this, [this]() {
        if (!m_followAircraftContext || !m_airportContextResolver) return;
        QString error;
        const auto context = m_airportContextResolver->resolve(m_latestMsfs24Telemetry, {}, &error);
        if (!context.resolved) { m_featureDetailsDock->setTitleText(tr("Airport Context")); m_featureDetailsDock->setDetailsText(error.isEmpty() ? tr("No matching airport.\n\nMatch: No match\nSource: Unavailable") : tr("Airport Context unavailable: %1").arg(error)); return; }
        QVector<FeatureDetailSection> sections;
        sections.push_back({tr("Airport context"), {{tr("Airport"), context.airport.ident + " / " + context.airport.name, tr("Little Navmap database")}, {tr("Distance"), QStringLiteral("%1 nm, bearing %2°").arg(context.distanceNm,0,'f',1).arg(context.bearingDegrees,0,'f',0), tr("Derived")}}});
        sections.push_back({tr("Match"), {{tr("Method"), tr("Nearest database airport"), tr("Derived")}, {tr("Confidence"), tr("Geometry fallback"), tr("Derived")}}});
        sections.push_back({tr("Live simulator state"), {{tr("Position"), QStringLiteral("%1, %2").arg(m_latestMsfs24Telemetry.latitudeDegrees,0,'f',5).arg(m_latestMsfs24Telemetry.longitudeDegrees,0,'f',5), tr("MSFS24")}, {tr("Altitude"), QStringLiteral("%1 ft MSL").arg(m_latestMsfs24Telemetry.altitudeFeet,0,'f',0), tr("MSFS24")}, {tr("Ground speed"), QStringLiteral("%1 kt").arg(m_latestMsfs24Telemetry.groundSpeedKnots,0,'f',1), tr("MSFS24")}, {tr("On ground"), m_latestMsfs24Telemetry.onGround ? tr("yes") : tr("no"), tr("MSFS24")}}});
        sections.push_back({tr("Local database data"), {{tr("City / country"), context.airport.city + ", " + context.airport.country, tr("Little Navmap database")}, {tr("Elevation"), QStringLiteral("%1 ft").arg(context.airport.altitudeFt), tr("Little Navmap database")}, {tr("Runways"), QString::number(context.airport.runwayCount), tr("Little Navmap database")}, {tr("Longest runway"), QStringLiteral("%1 ft, %2").arg(context.airport.longestRunwayLengthFt).arg(context.airport.longestRunwaySurface), tr("Little Navmap database")}, {tr("Fuel"), QStringLiteral("%1%2").arg(context.airport.hasAvgas ? QStringLiteral("AVGAS ") : QString(), context.airport.hasJetFuel ? QStringLiteral("Jet fuel") : QStringLiteral("—")), tr("Little Navmap database")}}});
        m_featureDetailsDock->setTitleText(tr("Airport Context — %1").arg(context.airport.ident));
        m_featureDetailsDock->setSections(sections);
    });
    connect(m_featureDetailsDock, &FeatureDetailsDock::followAircraftContextChanged, this, [this](bool enabled) { m_followAircraftContext = enabled; if (enabled && m_airportContextTimer) m_airportContextTimer->start(); });
}

void DebugScreen::setDocksVisible(bool visible)
{
    const QList<QDockWidget*> docks = {
        m_flightPlanDockWidget,
        m_debugDockWidget,
        m_searchDockWidget,
        m_featureDetailsDockWidget,
        m_msfs24DockWidget,
        m_msfs24StateDockWidget
    };

    for (auto* dock : docks) {
        if (dock) {
            dock->setVisible(visible);
        }
    }

    if (visible && m_debugDockWidget) {
        m_debugDockWidget->raise();
    }
}

void DebugScreen::bindUiSignals()
{
    connect(m_debugControlsDock, &DebugControlsDock::sunAngleChanged,
            m_globe, &GlobeView::setSunAngleDegrees);

    connect(m_debugControlsDock, &DebugControlsDock::nightStrengthChanged,
            m_globe, &GlobeView::setNightStrength);

    connect(m_debugControlsDock, &DebugControlsDock::twilightSoftnessChanged,
            m_globe, &GlobeView::setTwilightSoftness);

    connect(m_debugControlsDock, &DebugControlsDock::airportsVisibleChanged,
            m_globe, &GlobeView::setAirportsVisible);

    connect(m_debugControlsDock, &DebugControlsDock::waypointsVisibleChanged,
            this, [](bool visible) {
                qDebug() << "Waypoints visible:" << visible;
            });

    connect(m_debugControlsDock, &DebugControlsDock::vorsVisibleChanged,
            this, [](bool visible) {
                qDebug() << "VORs visible:" << visible;
            });

    connect(m_debugControlsDock, &DebugControlsDock::ndbsVisibleChanged,
            this, [](bool visible) {
                qDebug() << "NDBs visible:" << visible;
            });

    connect(m_debugControlsDock, &DebugControlsDock::runwaysVisibleChanged,
            this, [](bool visible) {
                qDebug() << "Runways visible:" << visible;
            });

    connect(m_searchDock, &SearchDock::searchRequested,
            this,
            [this](const QString& text, bool airports, bool waypoints,
                   bool vors, bool ndbs) {
                qDebug() << "Search requested:" << text
                         << "airports=" << airports
                         << "waypoints=" << waypoints
                         << "vors=" << vors
                         << "ndbs=" << ndbs;

                m_searchDock->clearResults();

                if (text.trimmed().isEmpty()) {
                    m_searchDock->setStatusText("Enter a search query.");
                    return;
                }

                m_searchDock->addResult("AIRPORT EDDF - Frankfurt Main",
                                        QVariant("airport:EDDF"));
                m_searchDock->addResult("VOR FFM - Frankfurt",
                                        QVariant("vor:FFM"));
                m_searchDock->addResult("WPT SOBRA",
                                        QVariant("waypoint:SOBRA"));
                m_searchDock->setStatusText(
                    "Mock search results shown. DB binding comes next.");
            });

    connect(m_searchDock, &SearchDock::resultSelected,
            this,
            [this](const QVariant& payload) {
                const QString value = payload.toString();
                qDebug() << "Search result selected:" << value;
                m_featureDetailsDock->setTitleText("Selected Feature");
                m_featureDetailsDock->setDetailsText(
                    "Payload: " + value +
                    "\n\n"
                    "Later this will load full airport/navaid/waypoint details.");
            });

    connect(m_flightPlanDock, &FlightPlanDock::routeTextSubmitted,
            this,
            [this](const QString& routeText) {
                qDebug() << "Route submitted:" << routeText;
                m_featureDetailsDock->setTitleText("Route Submitted");
                m_featureDetailsDock->setDetailsText(
                    "Route string:\n" + routeText +
                    "\n\n"
                    "Later this will parse DCT, airways, fixes, SID/STAR/approach.");
            });
}
