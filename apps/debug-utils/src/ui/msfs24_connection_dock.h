#pragma once

#include <QWidget>

#include <msfs24/msfs24_types.h>

namespace sx::msfs24 {
class Msfs24Connection;
}

class QLabel;
class QListWidget;
class QPushButton;
class QTimer;
class QThread;
class QElapsedTimer;

class Msfs24ConnectionDock final : public QWidget {
    Q_OBJECT

public:
    explicit Msfs24ConnectionDock(QWidget* parent = nullptr);
    ~Msfs24ConnectionDock() override;
    sx::msfs24::Msfs24Connection* connection() const { return m_connection; }

signals:
    void telemetryUpdated(const sx::msfs24::Msfs24TelemetrySnapshot& snapshot);

private slots:
    void refreshDiagnostics();
    void appendLog(const QString& message);

private:
    sx::msfs24::Msfs24Connection* m_connection = nullptr;
    QThread* m_connectionThread = nullptr;
    QLabel* m_connectionLabel = nullptr;
    QLabel* m_simulatorBuildLabel = nullptr;
    QLabel* m_aircraftLabel = nullptr;
    QLabel* m_loadedAircraftPathLabel = nullptr;
    QLabel* m_identityUpdatedLabel = nullptr;
    QLabel* m_positionLabel = nullptr;
    QLabel* m_altitudeLabel = nullptr;
    QLabel* m_headingLabel = nullptr;
    QLabel* m_speedLabel = nullptr;
    QLabel* m_onGroundLabel = nullptr;
    QLabel* m_parkingBrakeLabel = nullptr;
    QLabel* m_engineLabel = nullptr;
    QLabel* m_pausedLabel = nullptr;
    QLabel* m_lastPacketLabel = nullptr;
    QListWidget* m_eventLog = nullptr;
    QListWidget* m_aircraftHistory = nullptr;
    QTimer* m_refreshTimer = nullptr;
    bool m_staleWarningShown = false;
    QElapsedTimer* m_logTiming = nullptr;
    qint64 m_logAppendUs = 0;
    int m_logAppendCount = 0;
};
