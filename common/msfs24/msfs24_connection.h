#pragma once

#include "msfs24_types.h"

#include <QObject>
#include <QTimer>
#include <QMutex>

#include <memory>

namespace sx::msfs24 {

// Owns one SimConnect handle and all SDK calls. The object must be created and
// used on one Qt thread; the SDK dispatch callback is pumped by its timer on
// that same thread. Destruction closes the handle and stops the request.
class Msfs24Connection final : public QObject {
    Q_OBJECT

public:
    explicit Msfs24Connection(QObject* parent = nullptr);
    ~Msfs24Connection() override;

    Msfs24ConnectionState state() const { return m_state; }
    Msfs24TelemetrySnapshot snapshot() const { return m_snapshot; }
    Msfs24AircraftIdentity aircraftIdentity() const { return m_aircraftIdentity; }
    QVector<Msfs24SimVarValue> simVarValues() const;
    bool hasSnapshot() const { return m_hasSnapshot; }
    qint64 lastPacketAgeMs() const;
    // Called synchronously by the SDK dispatch callback on the owning thread.
    void handleReceive(unsigned int receiveId, const void* data);

public slots:
    // Transitions through Connecting and only becomes Connected after the
    // SIMCONNECT_RECV_OPEN handshake and data-definition registration.
    void connectToSimulator();
    // Idempotently stops dispatching, closes the SDK handle, and clears the
    // last snapshot. No game or persistent state is touched.
    void disconnectFromSimulator();
    void requestCatalogRefresh();

signals:
    void stateChanged(sx::msfs24::Msfs24ConnectionState state);
    void simulatorBuildChanged(const QString& build);
    void aircraftIdentityChanged(const sx::msfs24::Msfs24AircraftIdentity& identity);
    void simVarValuesUpdated();
    void telemetryUpdated(const sx::msfs24::Msfs24TelemetrySnapshot& snapshot);
    void catalogRefreshCompleted(bool success);
    void eventLogged(const QString& message);

private slots:
    void pump();

private:
    struct Impl;
    void setState(Msfs24ConnectionState state);
    void log(const QString& message);
    void requestAircraftIdentity();
    bool registerSimVarCatalog();
    void markSimVarsStale();

    std::unique_ptr<Impl> m_impl;
    QTimer m_pumpTimer;
    QTimer m_connectionTimeout;
    Msfs24ConnectionState m_state = Msfs24ConnectionState::Disconnected;
    Msfs24TelemetrySnapshot m_snapshot;
    Msfs24AircraftIdentity m_aircraftIdentity;
    QVector<Msfs24SimVarValue> m_simVarValues;
    bool m_hasSnapshot = false;
    qint64 m_lastPacketAtMs = -1;
    mutable QMutex m_snapshotMutex;
};

} // namespace sx::msfs24

Q_DECLARE_METATYPE(sx::msfs24::Msfs24ConnectionState)
Q_DECLARE_METATYPE(sx::msfs24::Msfs24TelemetrySnapshot)
Q_DECLARE_METATYPE(sx::msfs24::Msfs24AircraftIdentity)
Q_DECLARE_METATYPE(sx::msfs24::Msfs24SimVarValue)
