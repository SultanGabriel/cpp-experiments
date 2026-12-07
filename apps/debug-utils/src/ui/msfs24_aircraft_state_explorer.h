#pragma once
#include <QHash>
#include <QWidget>
#include <msfs24/msfs24_types.h>
namespace sx::msfs24 { class Msfs24Connection; }
class AircraftStateModel; class QTreeView; class QListWidget; class QLabel; class QPushButton; class QTimer; class QCheckBox;
struct Msfs24ObservedCatalogEntry { QString simVar, unit, group, source; qint64 firstSeenMs=0, lastSeenMs=0; sx::msfs24::Msfs24VariableStatus status=sx::msfs24::Msfs24VariableStatus::Available; };
class Msfs24AircraftStateExplorer final : public QWidget {
public: explicit Msfs24AircraftStateExplorer(sx::msfs24::Msfs24Connection*, QWidget* parent=nullptr);
    void refreshNow();
    void setLiveUpdatesEnabled(bool enabled);
private: void queueRefresh(); void flushValues(); void copyObservedCatalog() const; static QString statusText(sx::msfs24::Msfs24VariableStatus); static QString sourceText(sx::msfs24::Msfs24CatalogSource);
 QTreeView* m_tree=nullptr; AircraftStateModel* m_model=nullptr; QListWidget* m_runtimeObserved=nullptr; QLabel* m_runtimeObservedCount=nullptr; QPushButton* m_copyObservedButton=nullptr; QTimer* m_updateTimer=nullptr; sx::msfs24::Msfs24Connection* m_connection=nullptr; QHash<QString,sx::msfs24::Msfs24SimVarValue> m_lastValues; QHash<QString,Msfs24ObservedCatalogEntry> m_observed; bool m_refreshDirty=false;
 QPushButton* m_refreshButton=nullptr; QCheckBox* m_liveUpdates=nullptr; QLabel* m_refreshStatus=nullptr; bool m_manualRefresh=false;
};
