#include "msfs24_connection_dock.h"

#include <msfs24/msfs24_connection.h>

#include <QDateTime>
#include <QDebug>
#include <QElapsedTimer>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QTimer>
#include <QThread>
#include <QVBoxLayout>

using sx::msfs24::Msfs24ConnectionState;

Msfs24ConnectionDock::Msfs24ConnectionDock(QWidget* parent)
    : QWidget(parent), m_connection(new sx::msfs24::Msfs24Connection), m_connectionThread(new QThread(this))
{
    m_logTiming = new QElapsedTimer;
    m_logTiming->start();
    m_connection->moveToThread(m_connectionThread);
    m_connectionThread->start();
    setObjectName(QStringLiteral("msfs24ConnectionDock"));
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(8, 8, 8, 8);
    root->setSpacing(8);

    auto* sessionTitle = new QLabel(tr("Session"), this);
    sessionTitle->setStyleSheet(QStringLiteral("font-weight: 700;"));
    root->addWidget(sessionTitle);
    auto* buttons = new QHBoxLayout();
    auto* connectButton = new QPushButton(tr("Connect"), this);
    auto* disconnectButton = new QPushButton(tr("Disconnect"), this);
    auto* clearButton = new QPushButton(tr("Clear log"), this);
    buttons->addWidget(connectButton);
    buttons->addWidget(disconnectButton);
    buttons->addStretch();
    buttons->addWidget(clearButton);
    root->addLayout(buttons);

    auto* telemetryTitle = new QLabel(tr("Live Telemetry"), this);
    telemetryTitle->setStyleSheet(QStringLiteral("font-weight: 700;"));
    root->addWidget(telemetryTitle);
    auto* details = new QFormLayout();
    m_connectionLabel = new QLabel(tr("Disconnected"), this);
    m_simulatorBuildLabel = new QLabel(tr("—"), this);
    m_aircraftLabel = new QLabel(tr("—"), this);
    m_loadedAircraftPathLabel = new QLabel(tr("—"), this);
    m_identityUpdatedLabel = new QLabel(tr("—"), this);
    m_positionLabel = new QLabel(tr("—"), this);
    m_altitudeLabel = new QLabel(tr("—"), this);
    m_headingLabel = new QLabel(tr("—"), this);
    m_speedLabel = new QLabel(tr("—"), this);
    m_onGroundLabel = new QLabel(tr("—"), this);
    m_parkingBrakeLabel = new QLabel(tr("—"), this);
    m_engineLabel = new QLabel(tr("—"), this);
    m_pausedLabel = new QLabel(tr("—"), this);
    m_lastPacketLabel = new QLabel(tr("—"), this);
    details->addRow(tr("Connection:"), m_connectionLabel);
    details->addRow(tr("SimConnect version/build:"), m_simulatorBuildLabel);
    details->addRow(tr("Aircraft:"), m_aircraftLabel);
    details->addRow(tr("Loaded aircraft path:"), m_loadedAircraftPathLabel);
    details->addRow(tr("Identity updated:"), m_identityUpdatedLabel);
    details->addRow(tr("Position:"), m_positionLabel);
    details->addRow(tr("Altitude:"), m_altitudeLabel);
    details->addRow(tr("True heading:"), m_headingLabel);
    details->addRow(tr("Speed:"), m_speedLabel);
    auto* derivedTitle = new QLabel(tr("Derived Flight State"), this);
    derivedTitle->setStyleSheet(QStringLiteral("font-weight: 700;"));
    root->addWidget(derivedTitle);
    details->addRow(tr("On ground:"), m_onGroundLabel);
    details->addRow(tr("Parking brake:"), m_parkingBrakeLabel);
    details->addRow(tr("Engine:"), m_engineLabel);
    details->addRow(tr("Paused:"), m_pausedLabel);
    details->addRow(tr("Last packet:"), m_lastPacketLabel);
    root->addLayout(details);

    auto* controlsTitle = new QLabel(tr("Simulator Controls"), this);
    controlsTitle->setStyleSheet(QStringLiteral("font-weight: 700;"));
    root->addWidget(controlsTitle);
    auto* controlsNote = new QLabel(
        tr("Read-only foundation. Simulator write controls are intentionally not armed."), this);
    controlsNote->setWordWrap(true);
    controlsNote->setEnabled(false);
    root->addWidget(controlsNote);

    auto* overlayTitle = new QLabel(tr("Globe Overlay"), this);
    overlayTitle->setStyleSheet(QStringLiteral("font-weight: 700;"));
    root->addWidget(overlayTitle);
    auto* overlayNote = new QLabel(
        tr("Connected aircraft telemetry is shown on the debug globe."), this);
    overlayNote->setWordWrap(true);
    root->addWidget(overlayNote);

    auto* protocolTitle = new QLabel(tr("Protocol Log"), this);
    protocolTitle->setStyleSheet(QStringLiteral("font-weight: 700;"));
    root->addWidget(protocolTitle);
    root->addWidget(new QLabel(tr("Active aircraft history"), this));
    m_aircraftHistory = new QListWidget(this);
    m_aircraftHistory->setMaximumHeight(90);
    root->addWidget(m_aircraftHistory);
    m_eventLog = new QListWidget(this);
    m_eventLog->setObjectName(QStringLiteral("msfs24EventLog"));
    m_eventLog->setUniformItemSizes(true);
    root->addWidget(m_eventLog, 1);

    connect(connectButton, &QPushButton::clicked,
            m_connection, &sx::msfs24::Msfs24Connection::connectToSimulator);
    connect(disconnectButton, &QPushButton::clicked,
            m_connection, &sx::msfs24::Msfs24Connection::disconnectFromSimulator);
    connect(clearButton, &QPushButton::clicked, m_eventLog, &QListWidget::clear);
    connect(m_connection, &sx::msfs24::Msfs24Connection::eventLogged,
            this, &Msfs24ConnectionDock::appendLog);
    connect(m_connection, &sx::msfs24::Msfs24Connection::stateChanged,
            this, [this](Msfs24ConnectionState) { refreshDiagnostics(); });
    connect(m_connection, &sx::msfs24::Msfs24Connection::simulatorBuildChanged,
            m_simulatorBuildLabel, &QLabel::setText);
    connect(m_connection, &sx::msfs24::Msfs24Connection::aircraftIdentityChanged,
            this, [this](const sx::msfs24::Msfs24AircraftIdentity& identity) {
                m_aircraftLabel->setText(identity.title.isEmpty() ? tr("—") : identity.title);
                m_loadedAircraftPathLabel->setText(identity.loadedAircraftPath.isEmpty()
                                                       ? tr("—") : identity.loadedAircraftPath);
                m_identityUpdatedLabel->setText(identity.updatedAtMs > 0
                    ? QDateTime::fromMSecsSinceEpoch(identity.updatedAtMs)
                          .toString(QStringLiteral("yyyy-MM-dd HH:mm:ss"))
                    : tr("—"));
                if (!identity.title.isEmpty()) {
                    const QString history = identity.loadedAircraftPath.isEmpty()
                        ? identity.title
                        : identity.title + QStringLiteral(" — ") + identity.loadedAircraftPath;
                    m_aircraftHistory->insertItem(0, history);
                    while (m_aircraftHistory->count() > 8) {
                        delete m_aircraftHistory->takeItem(m_aircraftHistory->count() - 1);
                    }
                }
            });
    connect(m_connection, &sx::msfs24::Msfs24Connection::telemetryUpdated,
            this, [this](const sx::msfs24::Msfs24TelemetrySnapshot& snapshot) {
                m_staleWarningShown = false;
                refreshDiagnostics();
                emit telemetryUpdated(snapshot);
            });

    m_refreshTimer = new QTimer(this);
    m_refreshTimer->setInterval(250);
    connect(m_refreshTimer, &QTimer::timeout,
            this, &Msfs24ConnectionDock::refreshDiagnostics);
    m_refreshTimer->start();
    refreshDiagnostics();
}

Msfs24ConnectionDock::~Msfs24ConnectionDock()
{
    if (!m_connectionThread) return;
    QMetaObject::invokeMethod(m_connection, "disconnectFromSimulator", Qt::BlockingQueuedConnection);
    m_connectionThread->quit();
    m_connectionThread->wait();
    delete m_connection;
    m_connection = nullptr;
    delete m_logTiming;
    m_logTiming = nullptr;
}

void Msfs24ConnectionDock::refreshDiagnostics()
{
    const auto state = m_connection->state();
    switch (state) {
    case Msfs24ConnectionState::Disconnected: m_connectionLabel->setText(tr("Disconnected")); break;
    case Msfs24ConnectionState::Connecting: m_connectionLabel->setText(tr("Connecting")); break;
    case Msfs24ConnectionState::Connected: m_connectionLabel->setText(tr("Connected")); break;
    case Msfs24ConnectionState::Failed: m_connectionLabel->setText(tr("Failed")); break;
    }

    if (!m_connection->hasSnapshot()) {
        m_aircraftLabel->setText(tr("—"));
        m_loadedAircraftPathLabel->setText(tr("—"));
        m_identityUpdatedLabel->setText(tr("—"));
        m_positionLabel->setText(tr("—"));
        m_altitudeLabel->setText(tr("—"));
        m_headingLabel->setText(tr("—"));
        m_speedLabel->setText(tr("—"));
        m_onGroundLabel->setText(tr("—"));
        m_parkingBrakeLabel->setText(tr("—"));
        m_engineLabel->setText(tr("—"));
        m_pausedLabel->setText(tr("—"));
        m_lastPacketLabel->setText(tr("—"));
        return;
    }

    const auto snapshot = m_connection->snapshot();
    const qint64 ageMs = m_connection->lastPacketAgeMs();
    m_positionLabel->setText(QStringLiteral("%1, %2")
                                 .arg(snapshot.latitudeDegrees, 0, 'f', 4)
                                 .arg(snapshot.longitudeDegrees, 0, 'f', 4));
    m_altitudeLabel->setText(QStringLiteral("%1 ft").arg(snapshot.altitudeFeet, 0, 'f', 0));
    m_headingLabel->setText(QStringLiteral("%1° true")
                                .arg(snapshot.trueHeadingDegrees, 0, 'f', 1));
    m_speedLabel->setText(QStringLiteral("%1 kt ground / %2 kt true air")
                              .arg(snapshot.groundSpeedKnots, 0, 'f', 1)
                              .arg(snapshot.trueAirspeedKnots, 0, 'f', 1));
    m_onGroundLabel->setText(snapshot.onGround ? tr("yes") : tr("no"));
    m_parkingBrakeLabel->setText(snapshot.parkingBrakeSet ? tr("set") : tr("released"));
    m_engineLabel->setText(snapshot.engineRunning ? tr("running") : tr("stopped"));
    m_pausedLabel->setText(snapshot.paused ? tr("yes") : tr("no"));
    m_lastPacketLabel->setText(tr("%1 ms ago").arg(ageMs));

    if (ageMs > 2000 && !m_staleWarningShown) {
        m_staleWarningShown = true;
        appendLog(tr("Telemetry is stale: no packet received for %1 ms.").arg(ageMs));
    }
}

void Msfs24ConnectionDock::appendLog(const QString& message)
{
    QElapsedTimer appendTimer;
    appendTimer.start();
    m_eventLog->addItem(QStringLiteral("%1  %2")
                            .arg(QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss")),
                                 message));
    m_eventLog->scrollToBottom();
    while (m_eventLog->count() > 300) {
        delete m_eventLog->takeItem(0);
    }
    m_logAppendUs += appendTimer.nsecsElapsed() / 1000;
    ++m_logAppendCount;
    if (m_logTiming->elapsed() >= 1000) {
        qInfo().noquote() << QStringLiteral("MSFS24 timing protocol_append=%1us appends=%2")
            .arg(m_logAppendCount ? m_logAppendUs / m_logAppendCount : 0)
            .arg(m_logAppendCount);
        m_logTiming->restart(); m_logAppendUs = 0; m_logAppendCount = 0;
    }
}
