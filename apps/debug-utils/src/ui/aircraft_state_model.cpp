#include "aircraft_state_model.h"

#include <msfs24/msfs24_simvar_catalog.h>

#include <QDateTime>
#include <QStringList>
#include <algorithm>

AircraftStateModel::AircraftStateModel(QObject* parent)
    : QAbstractItemModel(parent), m_root(new Node{nullptr, QStringLiteral("root")})
{
    Node* aircraftState = new Node{m_root, tr("Aircraft State")};
    m_root->children.push_back(aircraftState);
    QHash<QString, Node*> groups;
    for (const auto& descriptor : sx::msfs24::msfs24PistonEngineHealthCatalog()) {
        const auto parts = descriptor.groupPath.split('/');
        QString path;
        Node* parent = aircraftState;
        for (const auto& part : parts) {
            path = path.isEmpty() ? part : path + '/' + part;
            if (!groups.contains(path)) {
                auto* group = new Node{parent, part};
                parent->children.push_back(group);
                groups.insert(path, group);
            }
            parent = groups.value(path);
        }
        auto* leaf = new Node{parent, descriptor.label, descriptor.id, {},
                              {descriptor, {}, 0.0, sx::msfs24::Msfs24VariableStatus::Untested, 0}, true};
        parent->children.push_back(leaf);
        m_leaves.insert(descriptor.id, leaf);
    }
    auto* diagnostics = new Node{aircraftState, tr("Catalog diagnostics")};
    aircraftState->children.push_back(diagnostics);
    diagnostics->children.push_back(new Node{diagnostics, tr("Official generic coverage")});
}

AircraftStateModel::~AircraftStateModel()
{
    deleteNode(m_root);
}

void AircraftStateModel::deleteNode(Node* node)
{
    if (!node) return;
    for (auto* child : node->children) deleteNode(child);
    delete node;
}

AircraftStateModel::Node* AircraftStateModel::nodeForIndex(const QModelIndex& index) const
{
    return index.isValid() ? static_cast<Node*>(index.internalPointer()) : m_root;
}

QModelIndex AircraftStateModel::index(int row, int column, const QModelIndex& parent) const
{
    auto* node = nodeForIndex(parent);
    if (row < 0 || row >= node->children.size() || column < 0 || column >= 7) return {};
    return createIndex(row, column, node->children.at(row));
}

QModelIndex AircraftStateModel::parent(const QModelIndex& child) const
{
    if (!child.isValid()) return {};
    auto* node = nodeForIndex(child)->parent;
    if (!node || node == m_root) return {};
    return createIndex(node->parent->children.indexOf(node), 0, node);
}

int AircraftStateModel::rowCount(const QModelIndex& parent) const
{
    return nodeForIndex(parent)->children.size();
}

int AircraftStateModel::columnCount(const QModelIndex&) const { return 7; }

QVariant AircraftStateModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || role != Qt::DisplayRole) return {};
    const auto* node = nodeForIndex(index);
    if (!node->leaf) return index.column() == 0 ? node->label : QVariant();
    switch (index.column()) {
    case 0: return node->value.descriptor.label;
    case 1: return valueText(node->value);
    case 2: return node->value.descriptor.unitName;
    case 3: return node->value.descriptor.simVarName;
    case 4: return sourceText(node->value.descriptor.source);
    case 5: return statusText(node->value.status);
    case 6: return node->value.updatedAtMs > 0
        ? QDateTime::fromMSecsSinceEpoch(node->value.updatedAtMs).toString(QStringLiteral("HH:mm:ss"))
        : QStringLiteral("—");
    default: return {};
    }
}

QVariant AircraftStateModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole) return {};
    return QStringList{tr("Label"), tr("Value"), tr("Unit"), tr("SimVar"),
                       tr("Source"), tr("Status"), tr("Last update")}.value(section);
}

Qt::ItemFlags AircraftStateModel::flags(const QModelIndex& index) const
{
    return index.isValid() ? QAbstractItemModel::flags(index) : Qt::NoItemFlags;
}

void AircraftStateModel::applySnapshot(const QVector<sx::msfs24::Msfs24SimVarValue>& values)
{
    QHash<Node*, sx::msfs24::Msfs24SimVarValue> changed;
    for (const auto& value : values) {
        auto* leaf = m_leaves.value(value.descriptor.id, nullptr);
        if (!leaf) continue;
        if (leaf->value.value != value.value || leaf->value.rawValue != value.rawValue ||
            leaf->value.status != value.status || leaf->value.updatedAtMs != value.updatedAtMs) {
            changed.insert(leaf, value);
        }
    }
    if (changed.isEmpty()) return;
    QHash<Node*, QVector<int>> rows;
    for (auto it = changed.cbegin(); it != changed.cend(); ++it) {
        auto* leaf = it.key();
        leaf->value = it.value();
        rows[leaf->parent].push_back(leaf->parent->children.indexOf(leaf));
    }
    for (auto it = rows.cbegin(); it != rows.cend(); ++it) {
        auto indexes = it.value();
        std::sort(indexes.begin(), indexes.end());
        int start = indexes.first();
        int previous = start;
        for (int i = 1; i <= indexes.size(); ++i) {
            if (i < indexes.size() && indexes.at(i) == previous + 1) {
                previous = indexes.at(i);
                continue;
            }
            const auto* group = it.key();
            const QModelIndex groupIndex = group == m_root
                ? QModelIndex{}
                : createIndex(group->parent->children.indexOf(group), 0, group);
            emit dataChanged(index(start, 0, groupIndex), index(previous, 6, groupIndex));
            if (i < indexes.size()) start = previous = indexes.at(i);
        }
    }
}

QString AircraftStateModel::statusText(sx::msfs24::Msfs24VariableStatus status)
{
    switch (status) {
    case sx::msfs24::Msfs24VariableStatus::Available: return tr("Available");
    case sx::msfs24::Msfs24VariableStatus::Unavailable: return tr("Unavailable");
    case sx::msfs24::Msfs24VariableStatus::RequestFailed: return tr("Request failed");
    case sx::msfs24::Msfs24VariableStatus::Stale: return tr("Stale");
    case sx::msfs24::Msfs24VariableStatus::Untested: return tr("Untested");
    }
    return tr("Untested");
}

QString AircraftStateModel::sourceText(sx::msfs24::Msfs24CatalogSource source)
{
    switch (source) {
    case sx::msfs24::Msfs24CatalogSource::Official: return tr("Official");
    case sx::msfs24::Msfs24CatalogSource::Observed: return tr("Observed");
    case sx::msfs24::Msfs24CatalogSource::Community: return tr("Community");
    }
    return tr("Unknown");
}

QString AircraftStateModel::valueText(const sx::msfs24::Msfs24SimVarValue& value)
{
    if (value.status == sx::msfs24::Msfs24VariableStatus::Untested) return QStringLiteral("—");
    return QStringLiteral("%1 (raw %2)").arg(value.value.toString())
        .arg(QString::number(value.rawValue, 'g', 12));
}
