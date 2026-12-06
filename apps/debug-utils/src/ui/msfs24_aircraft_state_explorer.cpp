#include "msfs24_aircraft_state_explorer.h"

#include <msfs24/msfs24_connection.h>
#include <msfs24/msfs24_simvar_catalog.h>

#include <QHash>
#include <QDateTime>
#include <QHeaderView>
#include <QLabel>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QVBoxLayout>

Msfs24AircraftStateExplorer::Msfs24AircraftStateExplorer(
    sx::msfs24::Msfs24Connection* connection, QWidget* parent)
    : QWidget(parent), m_tree(new QTreeWidget(this))
{
    setObjectName(QStringLiteral("msfs24AircraftStateExplorer"));
    m_tree->setColumnCount(7);
    m_tree->setHeaderLabels({tr("Label"), tr("Value"), tr("Unit"), tr("SimVar"),
                             tr("Source"), tr("Status"), tr("Last update")});
    m_tree->setRootIsDecorated(true);
    m_tree->setAlternatingRowColors(true);
    m_tree->header()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_tree->header()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_tree->header()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_tree->header()->setSectionResizeMode(3, QHeaderView::Stretch);
    m_tree->header()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    m_tree->header()->setSectionResizeMode(5, QHeaderView::ResizeToContents);
    m_tree->header()->setSectionResizeMode(6, QHeaderView::ResizeToContents);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    auto* note = new QLabel(
        tr("Damage flags and crash events are direct simulator evidence. "
           "Pressure, temperature, vibration, fuel, touchdown, and ice values "
           "are operational condition evidence; missing data does not imply damage."), this);
    note->setWordWrap(true);
    layout->addWidget(note);
    layout->addWidget(m_tree);

    QHash<QString, QTreeWidgetItem*> groups;
    auto* aircraftState = new QTreeWidgetItem(m_tree, {tr("Aircraft State")});
    for (const auto& descriptor : sx::msfs24::msfs24PistonEngineHealthCatalog()) {
        const auto parts = descriptor.groupPath.split('/');
        QString path;
        QTreeWidgetItem* parentItem = nullptr;
        for (const auto& part : parts) {
            path = path.isEmpty() ? part : path + '/' + part;
            if (!groups.contains(path)) {
                auto* item = parentItem
                    ? new QTreeWidgetItem(parentItem, {part})
                    : new QTreeWidgetItem(aircraftState, {part});
                groups.insert(path, item);
            }
            parentItem = groups.value(path);
        }
        auto* row = new QTreeWidgetItem(parentItem,
            {descriptor.label, QStringLiteral("—"), descriptor.unitName,
             descriptor.simVarName, sourceText(descriptor.source),
             statusText(sx::msfs24::Msfs24VariableStatus::Untested), QStringLiteral("—")});
        m_rows.insert(descriptor.id, row);
    }
    auto* diagnostics = new QTreeWidgetItem(aircraftState, {tr("Catalog diagnostics")});
    new QTreeWidgetItem(diagnostics,
        {tr("Official generic piston coverage"), tr("Read-only"), QString(),
         QString(), tr("Official"), tr("Untested"), QStringLiteral("—")});
    m_tree->expandAll();
    if (connection) {
        connect(connection, &sx::msfs24::Msfs24Connection::simVarValuesUpdated,
                this, [this, connection]() {
                    updateValues(connection->simVarValues());
                });
        updateValues(connection->simVarValues());
    }
}

void Msfs24AircraftStateExplorer::updateValues(
    const QVector<sx::msfs24::Msfs24SimVarValue>& values)
{
    for (const auto& value : values) {
        auto* row = m_rows.value(value.descriptor.id, nullptr);
        if (!row) {
            continue;
        }
        row->setText(1, value.status == sx::msfs24::Msfs24VariableStatus::Untested
                            ? QStringLiteral("—") : value.value.toString());
        row->setText(5, statusText(value.status));
        row->setText(6, value.updatedAtMs > 0
                            ? QDateTime::fromMSecsSinceEpoch(value.updatedAtMs)
                                  .toString(QStringLiteral("HH:mm:ss"))
                            : QStringLiteral("—"));
    }
}

QString Msfs24AircraftStateExplorer::statusText(sx::msfs24::Msfs24VariableStatus status)
{
    switch (status) {
    case sx::msfs24::Msfs24VariableStatus::Available: return QObject::tr("Available");
    case sx::msfs24::Msfs24VariableStatus::Unavailable: return QObject::tr("Unavailable");
    case sx::msfs24::Msfs24VariableStatus::RequestFailed: return QObject::tr("Request failed");
    case sx::msfs24::Msfs24VariableStatus::Stale: return QObject::tr("Stale");
    case sx::msfs24::Msfs24VariableStatus::Untested: return QObject::tr("Untested");
    }
    return QObject::tr("Untested");
}

QString Msfs24AircraftStateExplorer::sourceText(sx::msfs24::Msfs24CatalogSource source)
{
    switch (source) {
    case sx::msfs24::Msfs24CatalogSource::Official: return QObject::tr("Official");
    case sx::msfs24::Msfs24CatalogSource::Observed: return QObject::tr("Observed");
    case sx::msfs24::Msfs24CatalogSource::Community: return QObject::tr("Community");
    }
    return QObject::tr("Unknown");
}
