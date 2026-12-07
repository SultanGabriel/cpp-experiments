#include "msfs24_connection.h"
#include "msfs24_logging_categories.h"

#include "msfs24_telemetry.h"
#include "msfs24_simvar_catalog.h"

#include <QDateTime>
#include <QHash>
#include <QLoggingCategory>
#include <QThread>
#include <QMutexLocker>
#include <QElapsedTimer>

#include <cmath>
#include <cstring>
#include <cstddef>

#ifdef SX_ENABLE_MSFS24_SIMCONNECT
#include <Windows.h>
#include <SimConnect.h>
#endif

namespace sx::msfs24 {

struct Msfs24Connection::Impl {
#ifdef SX_ENABLE_MSFS24_SIMCONNECT
    HANDLE handle = nullptr;
    QHash<DWORD, int> catalogRequestIndexes;
    QHash<DWORD, int> catalogDatumIndexes;
    QElapsedTimer timingWindow;
    qint64 dispatchUs = 0;
    qint64 decodeUs = 0;
    int dispatchCount = 0;
    int decodeCount = 0;
    int catalogRefreshPending = 0;
    bool catalogRefreshActive = false;
#endif
};

namespace {

#ifdef SX_ENABLE_MSFS24_SIMCONNECT
enum DefinitionId : DWORD { TelemetryDefinition = 1, TitleDefinition = 2 };
enum RequestId : DWORD { TelemetryRequest = 1, TitleRequest = 2 };
constexpr DWORD CatalogDefinitionBase = 100;
constexpr DWORD CatalogRequestBase = 100;
enum EventId : DWORD {
    AircraftLoadedEvent = 1,
    CrashedEvent,
    CrashResetEvent,
    FlightLoadedEvent,
    PositionChangedEvent,
    PauseEx1Event,
    SimStartEvent,
    SimStopEvent,
    FlightPlanActivatedEvent,
    FlightPlanDeactivatedEvent,
};

struct TelemetryData {
    double latitude;
    double longitude;
    double altitude;
    double trueHeading;
    double groundSpeed;
    double trueAirspeed;
    DWORD onGround;
    DWORD parkingBrake;
    DWORD engineCombustion;
    DWORD paused;
};

struct TitleData {
    char title[128];
};

void CALLBACK dispatchCallback(SIMCONNECT_RECV* receive, DWORD, void* context)
{
    if (!receive || !context) {
        return;
    }
    auto* connection = static_cast<Msfs24Connection*>(context);
    connection->handleReceive(receive->dwID, receive);
}

#endif

} // namespace

Msfs24Connection::Msfs24Connection(QObject* parent)
    : QObject(parent), m_impl(std::make_unique<Impl>())
{
    m_pumpTimer.setParent(this);
    m_connectionTimeout.setParent(this);
    qRegisterMetaType<Msfs24ConnectionState>();
    qRegisterMetaType<Msfs24TelemetrySnapshot>();
    qRegisterMetaType<Msfs24AircraftIdentity>();
    qRegisterMetaType<Msfs24SimVarValue>();
    qRegisterMetaType<QVector<Msfs24SimVarValue>>();
    const auto catalog = msfs24PistonEngineHealthCatalog();
    m_simVarValues.reserve(catalog.size());
    for (const auto& descriptor : catalog) {
        m_simVarValues.push_back({descriptor, {}, 0.0, Msfs24VariableStatus::Untested, 0});
    }
    m_pumpTimer.setInterval(10);
    connect(&m_pumpTimer, &QTimer::timeout, this, &Msfs24Connection::pump);
    m_connectionTimeout.setSingleShot(true);
    m_connectionTimeout.setInterval(10000);
    connect(&m_connectionTimeout, &QTimer::timeout, this, [this]() {
        if (m_state == Msfs24ConnectionState::Connecting) {
            log(QStringLiteral("Timed out waiting for the simulator open response."));
            disconnectFromSimulator();
            setState(Msfs24ConnectionState::Failed);
        }
    });
}

QVector<Msfs24SimVarValue> Msfs24Connection::simVarValues() const
{
    const QMutexLocker locker(&m_snapshotMutex);
    return m_simVarValues;
}

void Msfs24Connection::requestAircraftIdentity()
{
#ifdef SX_ENABLE_MSFS24_SIMCONNECT
    if (!m_impl->handle) {
        return;
    }
    const HRESULT result = SimConnect_RequestDataOnSimObject(
        m_impl->handle, TitleRequest, TitleDefinition, SIMCONNECT_OBJECT_ID_USER,
        SIMCONNECT_PERIOD_ONCE);
    if (FAILED(result)) {
        log(QStringLiteral("Aircraft identity request failed (HRESULT 0x%1).")
                .arg(static_cast<quint32>(result), 8, 16, QLatin1Char('0')));
    } else {
        log(QStringLiteral("Requested active aircraft identity."));
    }
#endif
}

void Msfs24Connection::requestCatalogRefresh()
{
#ifdef SX_ENABLE_MSFS24_SIMCONNECT
    if (!m_impl->handle || m_impl->catalogRequestIndexes.isEmpty()) { emit catalogRefreshCompleted(false); return; }
    m_impl->catalogRefreshActive = true;
    m_impl->catalogRefreshPending = m_impl->catalogRequestIndexes.size();
    for (auto it = m_impl->catalogRequestIndexes.cbegin(); it != m_impl->catalogRequestIndexes.cend(); ++it) {
        const HRESULT result = SimConnect_RequestDataOnSimObject(m_impl->handle, it.key(),
            CatalogDefinitionBase + static_cast<DWORD>(it.value()), SIMCONNECT_OBJECT_ID_USER,
            SIMCONNECT_PERIOD_ONCE, SIMCONNECT_DATA_REQUEST_FLAG_TAGGED);
        if (FAILED(result) && --m_impl->catalogRefreshPending <= 0) {
            m_impl->catalogRefreshActive = false; emit catalogRefreshCompleted(false); return;
        }
    }
#else
    emit catalogRefreshCompleted(false);
#endif
}

bool Msfs24Connection::registerSimVarCatalog()
{
#ifdef SX_ENABLE_MSFS24_SIMCONNECT
    if (!m_impl->handle) {
        return false;
    }
    const auto catalog = msfs24PistonEngineHealthCatalog();
    const QMutexLocker snapshotLocker(&m_snapshotMutex);
    m_impl->catalogRequestIndexes.clear();
    m_impl->catalogDatumIndexes.clear();
    for (int index = 0; index < catalog.size(); ++index) {
        const auto& descriptor = catalog.at(index);
        const auto definition = CatalogDefinitionBase + static_cast<DWORD>(index);
        const auto request = CatalogRequestBase + static_cast<DWORD>(index);
        const DWORD datumId = 1000 + static_cast<DWORD>(index);
        const HRESULT definitionResult = SimConnect_AddToDataDefinition(
            m_impl->handle, definition, descriptor.simVarName.toUtf8().constData(),
            descriptor.unitName.toUtf8().constData(), SIMCONNECT_DATATYPE_FLOAT64,
            0.0f, datumId);
        if (FAILED(definitionResult)) {
            log(QStringLiteral("Catalog registration failed: %1.").arg(descriptor.simVarName));
            m_simVarValues[index].status = Msfs24VariableStatus::RequestFailed;
            continue;
        }
        const HRESULT requestResult = SimConnect_RequestDataOnSimObject(
            m_impl->handle, request, definition, SIMCONNECT_OBJECT_ID_USER,
            SIMCONNECT_PERIOD_SECOND, SIMCONNECT_DATA_REQUEST_FLAG_TAGGED);
        if (FAILED(requestResult)) {
            log(QStringLiteral("Catalog request failed: %1.").arg(descriptor.simVarName));
            m_simVarValues[index].status = Msfs24VariableStatus::RequestFailed;
            continue;
        }
        m_impl->catalogRequestIndexes.insert(request, index);
        m_impl->catalogDatumIndexes.insert(datumId, index);
        log(QStringLiteral("Registered catalog group %1 (%2).")
                .arg(descriptor.groupPath, descriptor.simVarName));
        log(QStringLiteral("Registered SimVar %1 unit=%2 DatumID=%3 request-group=%4.")
                .arg(descriptor.simVarName, descriptor.unitName)
                .arg(datumId).arg(descriptor.groupPath));
    }
    emit simVarValuesUpdated();
    return true;
#else
    return false;
#endif
}

void Msfs24Connection::markSimVarsStale()
{
    const QMutexLocker locker(&m_snapshotMutex);
    bool changed = false;
    for (auto& value : m_simVarValues) {
        if (value.status == Msfs24VariableStatus::Available) {
            value.status = Msfs24VariableStatus::Stale;
            changed = true;
        }
    }
    if (changed) {
        emit simVarValuesUpdated();
    }
}

Msfs24Connection::~Msfs24Connection()
{
    if (QThread::currentThread() == thread()) {
        disconnectFromSimulator();
    }
}

qint64 Msfs24Connection::lastPacketAgeMs() const
{
    return m_lastPacketAtMs < 0 ? -1 : QDateTime::currentMSecsSinceEpoch() - m_lastPacketAtMs;
}

void Msfs24Connection::connectToSimulator()
{
    Q_ASSERT(QThread::currentThread() == thread());
    if (m_state == Msfs24ConnectionState::Connecting ||
        m_state == Msfs24ConnectionState::Connected) {
        return;
    }

    m_hasSnapshot = false;
    m_snapshot = {};
    m_aircraftIdentity = {};
    emit aircraftIdentityChanged(m_aircraftIdentity);
    m_lastPacketAtMs = -1;
    {
    const QMutexLocker locker(&m_snapshotMutex);
    for (auto& value : m_simVarValues) {
        value.value = {};
        value.rawValue = 0.0;
        value.status = Msfs24VariableStatus::Untested;
        value.updatedAtMs = 0;
    }
    }
    emit simVarValuesUpdated();
    setState(Msfs24ConnectionState::Connecting);
#ifdef SX_ENABLE_MSFS24_SIMCONNECT
    const HRESULT result = SimConnect_Open(&m_impl->handle, "SX World Sphere MSFS24", nullptr,
                                           0, 0, SIMCONNECT_OPEN_CONFIGINDEX_LOCAL);
    if (FAILED(result)) {
        m_impl->handle = nullptr;
        log(QStringLiteral("SimConnect_Open failed (HRESULT 0x%1).")
                .arg(static_cast<quint32>(result), 8, 16, QLatin1Char('0')));
        setState(Msfs24ConnectionState::Failed);
        return;
    }
    log(QStringLiteral("SimConnect_Open succeeded; waiting for simulator handshake."));
    m_pumpTimer.start();
    m_connectionTimeout.start();
#else
    log(QStringLiteral("MSFS24 SimConnect support is disabled. Configure with "
                       "-DSX_ENABLE_MSFS24_SIMCONNECT=ON and MSFS24_SDK_ROOT."));
    setState(Msfs24ConnectionState::Failed);
#endif
}

void Msfs24Connection::disconnectFromSimulator()
{
    Q_ASSERT(QThread::currentThread() == thread());
    m_pumpTimer.stop();
    m_connectionTimeout.stop();
#ifdef SX_ENABLE_MSFS24_SIMCONNECT
    if (m_impl && m_impl->handle) {
        SimConnect_Close(m_impl->handle);
        m_impl->handle = nullptr;
    }
    if (m_state != Msfs24ConnectionState::Disconnected) {
        log(QStringLiteral("Disconnected from the simulator."));
    }
#endif
    markSimVarsStale();
    m_aircraftIdentity = {};
    emit aircraftIdentityChanged(m_aircraftIdentity);
    m_hasSnapshot = false;
    m_snapshot = {};
    m_lastPacketAtMs = -1;
    setState(Msfs24ConnectionState::Disconnected);
}

void Msfs24Connection::pump()
{
    Q_ASSERT(QThread::currentThread() == thread());
#ifdef SX_ENABLE_MSFS24_SIMCONNECT
    if (!m_impl->handle) {
        return;
    }
    if (!m_impl->timingWindow.isValid()) m_impl->timingWindow.start();
    QElapsedTimer dispatchTimer; dispatchTimer.start();
    const HRESULT result = SimConnect_CallDispatch(m_impl->handle, dispatchCallback, this);
    m_impl->dispatchUs += dispatchTimer.nsecsElapsed() / 1000;
    ++m_impl->dispatchCount;
    if (FAILED(result)) {
        log(QStringLiteral("SimConnect dispatch failed (HRESULT 0x%1).")
                .arg(static_cast<quint32>(result), 8, 16, QLatin1Char('0')));
        disconnectFromSimulator();
    }
    bool staleChanged = false;
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    const QMutexLocker snapshotLocker(&m_snapshotMutex);
    for (auto& value : m_simVarValues) {
        if (value.status == Msfs24VariableStatus::Available &&
            value.updatedAtMs > 0 && now - value.updatedAtMs > 3000) {
            value.status = Msfs24VariableStatus::Stale;
            staleChanged = true;
            log(QStringLiteral("Catalog row marked stale: %1.")
                    .arg(value.descriptor.simVarName));
        }
    }
    if (staleChanged) {
        emit simVarValuesUpdated();
    }
    if (m_impl->timingWindow.elapsed() >= 1000) {
        qCInfo(sxMsfs24Log).noquote() << QStringLiteral("MSFS24 timing dispatch=%1us decode=%2us dispatches=%3 decodes=%4")
            .arg(m_impl->dispatchCount ? m_impl->dispatchUs / m_impl->dispatchCount : 0)
            .arg(m_impl->decodeCount ? m_impl->decodeUs / m_impl->decodeCount : 0)
            .arg(m_impl->dispatchCount).arg(m_impl->decodeCount);
        m_impl->timingWindow.restart(); m_impl->dispatchUs = m_impl->decodeUs = 0;
        m_impl->dispatchCount = m_impl->decodeCount = 0;
    }
#endif
}

void Msfs24Connection::handleReceive(unsigned int receiveId, const void* data)
{
#ifdef SX_ENABLE_MSFS24_SIMCONNECT
    const auto* receive = static_cast<const SIMCONNECT_RECV*>(data);
    switch (receiveId) {
    case SIMCONNECT_RECV_ID_OPEN: {
        const auto* open = static_cast<const SIMCONNECT_RECV_OPEN*>(receive);
        log(QStringLiteral("Connected to %1; SimConnect %2.%3 build %4.%5.")
                .arg(QString::fromLocal8Bit(open->szApplicationName))
                .arg(open->dwSimConnectVersionMajor).arg(open->dwSimConnectVersionMinor)
                .arg(open->dwSimConnectBuildMajor).arg(open->dwSimConnectBuildMinor));
        emit simulatorBuildChanged(
            QStringLiteral("SimConnect %1.%2 build %3.%4")
                .arg(open->dwSimConnectVersionMajor).arg(open->dwSimConnectVersionMinor)
                .arg(open->dwSimConnectBuildMajor).arg(open->dwSimConnectBuildMinor));

        const auto add = [this](const char* name, const char* unit, DWORD definition) {
            const HRESULT result = SimConnect_AddToDataDefinition(
                m_impl->handle, definition, name, unit, SIMCONNECT_DATATYPE_FLOAT64);
            if (FAILED(result)) {
                log(QStringLiteral("Could not register data field %1.").arg(QString::fromLatin1(name)));
                return false;
            }
            return true;
        };
        bool ok = add("PLANE LATITUDE", "degrees", TelemetryDefinition) &&
                  add("PLANE LONGITUDE", "degrees", TelemetryDefinition) &&
                  add("PLANE ALTITUDE", "feet", TelemetryDefinition) &&
                  add("PLANE HEADING DEGREES TRUE", "degrees", TelemetryDefinition) &&
                  add("GROUND VELOCITY", "knots", TelemetryDefinition) &&
                  add("AIRSPEED TRUE", "knots", TelemetryDefinition);
        const auto addBoolean = [this](const char* name) {
            const HRESULT result = SimConnect_AddToDataDefinition(
                m_impl->handle, TelemetryDefinition, name, "bool", SIMCONNECT_DATATYPE_INT32);
            if (FAILED(result)) {
                log(QStringLiteral("Could not register data field %1.").arg(QString::fromLatin1(name)));
                return false;
            }
            return true;
        };
        ok = addBoolean("SIM ON GROUND") && ok;
        ok = addBoolean("BRAKE PARKING POSITION") && ok;
        ok = addBoolean("GENERAL ENG COMBUSTION:1") && ok;
        ok = addBoolean("IS PAUSED") && ok;
        if (!ok) {
            disconnectFromSimulator();
            setState(Msfs24ConnectionState::Failed);
            break;
        }
        const HRESULT titleResult = SimConnect_AddToDataDefinition(
            m_impl->handle, TitleDefinition, "TITLE", "NULL",
            SIMCONNECT_DATATYPE_STRING128);
        const HRESULT aircraftLoadedResult = SimConnect_SubscribeToSystemEvent(
            m_impl->handle, AircraftLoadedEvent, "AircraftLoaded");
        const HRESULT crashedResult = SimConnect_SubscribeToSystemEvent(
            m_impl->handle, CrashedEvent, "Crashed");
        const HRESULT crashResetResult = SimConnect_SubscribeToSystemEvent(
            m_impl->handle, CrashResetEvent, "CrashReset");
        const struct {
            DWORD id;
            const char* name;
        } lifecycleEvents[] = {
            {FlightLoadedEvent, "FlightLoaded"},
            {PositionChangedEvent, "PositionChanged"},
            {PauseEx1Event, "Pause_EX1"},
            {SimStartEvent, "SimStart"},
            {SimStopEvent, "SimStop"},
            {FlightPlanActivatedEvent, "FlightPlanActivated"},
            {FlightPlanDeactivatedEvent, "FlightPlanDeactivated"},
        };
        bool lifecycleSetupFailed = false;
        for (const auto& lifecycleEvent : lifecycleEvents) {
            lifecycleSetupFailed = FAILED(SimConnect_SubscribeToSystemEvent(
                m_impl->handle, lifecycleEvent.id, lifecycleEvent.name)) || lifecycleSetupFailed;
        }
        const HRESULT telemetryRequest = SimConnect_RequestDataOnSimObject(
            m_impl->handle, TelemetryRequest, TelemetryDefinition, SIMCONNECT_OBJECT_ID_USER,
            SIMCONNECT_PERIOD_VISUAL_FRAME, 0, 0, 6, 0);
        const bool eventSetupFailed = FAILED(aircraftLoadedResult) || FAILED(crashedResult) ||
                                      FAILED(crashResetResult) || lifecycleSetupFailed;
        const bool catalogSetupFailed = !registerSimVarCatalog();
        if (FAILED(titleResult) || FAILED(telemetryRequest) || eventSetupFailed || catalogSetupFailed) {
            const HRESULT failedResult = FAILED(titleResult) ? titleResult :
                (FAILED(telemetryRequest) ? telemetryRequest :
                 (FAILED(aircraftLoadedResult) ? aircraftLoadedResult :
                  (FAILED(crashedResult) ? crashedResult : crashResetResult)));
            log(QStringLiteral("Failed to initialize active-aircraft telemetry (HRESULT 0x%1).")
                    .arg(static_cast<quint32>(failedResult),
                         8, 16, QLatin1Char('0')));
            disconnectFromSimulator();
            setState(Msfs24ConnectionState::Failed);
            break;
        }
        m_connectionTimeout.stop();
        setState(Msfs24ConnectionState::Connected);
        requestAircraftIdentity();
        log(QStringLiteral("Telemetry request active at approximately 10 Hz (every 6 visual frames)."));
        break;
    }
    case SIMCONNECT_RECV_ID_SIMOBJECT_DATA: {
        const auto* objectData = static_cast<const SIMCONNECT_RECV_SIMOBJECT_DATA*>(receive);
        if (objectData->dwRequestID == TitleRequest) {
            const auto* title = reinterpret_cast<const TitleData*>(&objectData->dwData);
            qsizetype titleLength = 0;
            while (titleLength < static_cast<qsizetype>(sizeof(title->title)) &&
                   title->title[titleLength] != '\0') {
                ++titleLength;
            }
            m_snapshot.aircraftTitle = QString::fromLocal8Bit(title->title, titleLength);
            m_aircraftIdentity.title = m_snapshot.aircraftTitle;
            m_aircraftIdentity.updatedAtMs = QDateTime::currentMSecsSinceEpoch();
            emit aircraftIdentityChanged(m_aircraftIdentity);
            log(QStringLiteral("Active aircraft identity refreshed: %1").arg(m_snapshot.aircraftTitle));
            break;
        }
        if (m_impl->catalogRequestIndexes.contains(objectData->dwRequestID)) {
            QElapsedTimer decodeTimer; decodeTimer.start();
            const QMutexLocker locker(&m_snapshotMutex);
            const auto* bytes = reinterpret_cast<const char*>(&objectData->dwData);
            const qsizetype dataOffset = offsetof(SIMCONNECT_RECV_SIMOBJECT_DATA, dwData);
            const qsizetype byteCount = static_cast<qsizetype>(receive->dwSize) - dataOffset;
            qsizetype offset = 0;
            while (offset + static_cast<qsizetype>(sizeof(DWORD) + sizeof(double)) <= byteCount) {
                DWORD datumId = 0;
                double rawValue = 0.0;
                std::memcpy(&datumId, bytes + offset, sizeof(datumId));
                std::memcpy(&rawValue, bytes + offset + sizeof(datumId), sizeof(rawValue));
                offset += sizeof(datumId) + sizeof(rawValue);
                const int catalogIndex = m_impl->catalogDatumIndexes.value(datumId, -1);
                if (catalogIndex < 0 || catalogIndex >= m_simVarValues.size()) {
                    log(QStringLiteral("Tagged catalog response contained unknown DatumID=%1.").arg(datumId));
                    continue;
                }
                const auto& descriptor = m_simVarValues.at(catalogIndex).descriptor;
                const bool firstUpdate = m_simVarValues.at(catalogIndex).status !=
                                         Msfs24VariableStatus::Available;
                m_simVarValues[catalogIndex].value = descriptor.dataType == 1
                    ? QVariant(rawValue != 0.0)
                    : (descriptor.dataType == 2
                       ? QVariant(static_cast<qint32>(rawValue))
                       : QVariant(rawValue));
                m_simVarValues[catalogIndex].rawValue = rawValue;
                const bool finite = std::isfinite(rawValue);
                const bool underflowArtifact = finite && rawValue != 0.0 &&
                                               std::abs(rawValue) < 1.0e-30;
                m_simVarValues[catalogIndex].status = finite && !underflowArtifact
                    ? Msfs24VariableStatus::Available : Msfs24VariableStatus::Unavailable;
                m_simVarValues[catalogIndex].updatedAtMs = QDateTime::currentMSecsSinceEpoch();
                if (firstUpdate) {
                    log(QStringLiteral("Decoded DatumID=%1 SimVar=%2 raw=%3.")
                            .arg(datumId).arg(descriptor.simVarName)
                            .arg(QString::number(rawValue, 'g', 16)));
                }
                if (underflowArtifact) {
                    log(QStringLiteral("Catalog value flagged unavailable as an implausible underflow artifact: %1.")
                            .arg(descriptor.simVarName));
                }
                if (firstUpdate) {
                    log(QStringLiteral("Catalog value available: %1.").arg(descriptor.simVarName));
                }
            }
            emit simVarValuesUpdated();
            if (m_impl->catalogRefreshActive && --m_impl->catalogRefreshPending <= 0) {
                m_impl->catalogRefreshActive = false;
                emit catalogRefreshCompleted(true);
            }
            m_impl->decodeUs += decodeTimer.nsecsElapsed() / 1000;
            ++m_impl->decodeCount;
            break;
        }
        if (objectData->dwRequestID == TelemetryRequest) {
            const auto* dataValues = reinterpret_cast<const TelemetryData*>(&objectData->dwData);
            m_snapshot.latitudeDegrees = dataValues->latitude;
            m_snapshot.longitudeDegrees = dataValues->longitude;
            m_snapshot.altitudeFeet = dataValues->altitude;
            m_snapshot.trueHeadingDegrees = dataValues->trueHeading;
            m_snapshot.groundSpeedKnots = dataValues->groundSpeed;
            m_snapshot.trueAirspeedKnots = dataValues->trueAirspeed;
            m_snapshot.onGround = dataValues->onGround != 0;
            m_snapshot.parkingBrakeSet = dataValues->parkingBrake != 0;
            m_snapshot.engineRunning = dataValues->engineCombustion != 0;
            m_snapshot.paused = dataValues->paused != 0;
            QString reason;
            if (!isValidTelemetry(m_snapshot, &reason)) {
                log(QStringLiteral("Invalid telemetry packet: %1").arg(reason));
                break;
            }
            m_lastPacketAtMs = QDateTime::currentMSecsSinceEpoch();
            m_hasSnapshot = true;
            emit telemetryUpdated(m_snapshot);
        }
        break;
    }
    case SIMCONNECT_RECV_ID_EVENT: {
        const auto* event = static_cast<const SIMCONNECT_RECV_EVENT*>(receive);
        if (event->uEventID == AircraftLoadedEvent) {
            m_aircraftIdentity = {};
            emit aircraftIdentityChanged(m_aircraftIdentity);
            log(QStringLiteral("AircraftLoaded event received; cleared active-aircraft identity."));
            requestAircraftIdentity();
        } else if (event->uEventID == CrashedEvent) {
            log(QStringLiteral("Crashed event received."));
        } else if (event->uEventID == CrashResetEvent) {
            log(QStringLiteral("CrashReset event received."));
            requestAircraftIdentity();
        } else {
            const QHash<DWORD, QString> lifecycleNames = {
                {FlightLoadedEvent, QStringLiteral("FlightLoaded")},
                {PositionChangedEvent, QStringLiteral("PositionChanged")},
                {PauseEx1Event, QStringLiteral("Pause_EX1")},
                {SimStartEvent, QStringLiteral("SimStart")},
                {SimStopEvent, QStringLiteral("SimStop")},
                {FlightPlanActivatedEvent, QStringLiteral("FlightPlanActivated")},
                {FlightPlanDeactivatedEvent, QStringLiteral("FlightPlanDeactivated")},
            };
            log(QStringLiteral("System event received: %1.")
                    .arg(lifecycleNames.value(event->uEventID,
                                              QStringLiteral("unknown (%1)").arg(event->uEventID))));
        }
        break;
    }
    case SIMCONNECT_RECV_ID_EVENT_FILENAME: {
        const auto* event = static_cast<const SIMCONNECT_RECV_EVENT_FILENAME*>(receive);
        if (event->uEventID == AircraftLoadedEvent) {
            m_aircraftIdentity.loadedAircraftPath =
                QString::fromLocal8Bit(event->szFileName);
            emit aircraftIdentityChanged(m_aircraftIdentity);
            log(QStringLiteral("AircraftLoaded path: %1")
                    .arg(m_aircraftIdentity.loadedAircraftPath));
            requestAircraftIdentity();
        }
        break;
    }
    case SIMCONNECT_RECV_ID_EXCEPTION: {
        const auto* exception = static_cast<const SIMCONNECT_RECV_EXCEPTION*>(receive);
        log(QStringLiteral("SimConnect exception %1 (send index %2).")
                .arg(exception->dwException).arg(exception->dwSendID));
        break;
    }
    case SIMCONNECT_RECV_ID_QUIT:
        log(QStringLiteral("The simulator sent a quit notification."));
        disconnectFromSimulator();
        break;
    default:
        break;
    }
#else
    Q_UNUSED(receiveId)
    Q_UNUSED(data)
#endif
}

void Msfs24Connection::setState(Msfs24ConnectionState state)
{
    if (m_state == state) {
        return;
    }
    m_state = state;
    emit stateChanged(state);
}

void Msfs24Connection::log(const QString& message)
{
    qCInfo(sxMsfs24Log).noquote() << message;
    emit eventLogged(message);
}

} // namespace sx::msfs24
