#pragma once

#include <QWidget>
#include <QHash>
#include <QVector>

#include <msfs24/msfs24_types.h>

namespace sx::msfs24 {
class Msfs24Connection;
struct Msfs24SimVarValue;
}

class QTreeWidget;
class QTreeWidgetItem;

class Msfs24AircraftStateExplorer final : public QWidget {
public:
    explicit Msfs24AircraftStateExplorer(sx::msfs24::Msfs24Connection* connection,
                                         QWidget* parent = nullptr);

private:
    void updateValues(const QVector<sx::msfs24::Msfs24SimVarValue>& values);
    static QString statusText(sx::msfs24::Msfs24VariableStatus status);
    static QString sourceText(sx::msfs24::Msfs24CatalogSource source);
    QTreeWidget* m_tree = nullptr;
    QHash<QString, QTreeWidgetItem*> m_rows;
};
