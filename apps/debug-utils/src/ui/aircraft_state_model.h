#pragma once

#include <QAbstractItemModel>
#include <QHash>
#include <QVector>

#include <msfs24/msfs24_types.h>

class AircraftStateModel final : public QAbstractItemModel {
public:
    explicit AircraftStateModel(QObject* parent = nullptr);
    ~AircraftStateModel() override;

    QModelIndex index(int row, int column,
                      const QModelIndex& parent = {}) const override;
    QModelIndex parent(const QModelIndex& child) const override;
    int rowCount(const QModelIndex& parent = {}) const override;
    int columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;

    void applySnapshot(const QVector<sx::msfs24::Msfs24SimVarValue>& values);

private:
    struct Node {
        Node* parent = nullptr;
        QString label;
        QString descriptorId;
        QVector<Node*> children;
        sx::msfs24::Msfs24SimVarValue value;
        bool leaf = false;
    };

    static QString statusText(sx::msfs24::Msfs24VariableStatus status);
    static QString sourceText(sx::msfs24::Msfs24CatalogSource source);
    static QString valueText(const sx::msfs24::Msfs24SimVarValue& value);
    Node* nodeForIndex(const QModelIndex& index) const;
    void deleteNode(Node* node);

    Node* m_root = nullptr;
    QHash<QString, Node*> m_leaves;
};
