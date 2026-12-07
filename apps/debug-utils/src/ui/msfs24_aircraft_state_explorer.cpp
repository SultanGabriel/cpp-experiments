#include "msfs24_aircraft_state_explorer.h"
#include "aircraft_state_model.h"
#include <msfs24/msfs24_connection.h>
#include <QAbstractItemView>
#include <QApplication>
#include <QCheckBox>
#include <QClipboard>
#include <QDateTime>
#include <QDebug>
#include <QElapsedTimer>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QTimer>
#include <QTime>
#include <QTreeView>
#include <QVBoxLayout>

Msfs24AircraftStateExplorer::Msfs24AircraftStateExplorer(sx::msfs24::Msfs24Connection* connection, QWidget* parent)
    : QWidget(parent), m_tree(new QTreeView(this)), m_model(new AircraftStateModel(this)), m_connection(connection)
{
    m_tree->setModel(m_model); m_tree->setRootIsDecorated(true); m_tree->setAlternatingRowColors(true); m_tree->expandAll();
    m_tree->setUniformRowHeights(true); m_tree->setAnimated(false); m_tree->setSortingEnabled(false);
    auto* h=m_tree->header(); h->setSectionResizeMode(0,QHeaderView::ResizeToContents); h->setSectionResizeMode(1,QHeaderView::ResizeToContents); h->setSectionResizeMode(2,QHeaderView::ResizeToContents); h->setSectionResizeMode(3,QHeaderView::Stretch); h->setSectionResizeMode(4,QHeaderView::ResizeToContents); h->setSectionResizeMode(5,QHeaderView::ResizeToContents); h->setSectionResizeMode(6,QHeaderView::ResizeToContents);
    auto* layout=new QVBoxLayout(this); layout->setContentsMargins(8,8,8,8);
    auto* note=new QLabel(tr("Damage flags and crash events are direct simulator evidence. Sensor values are operational condition evidence; missing data does not imply damage."),this); note->setWordWrap(true); layout->addWidget(note);
    auto* controls=new QHBoxLayout(); m_refreshButton=new QPushButton(tr("Refresh now"),this); m_liveUpdates=new QCheckBox(tr("Live updates"),this); m_liveUpdates->setChecked(false); m_refreshStatus=new QLabel(tr("Snapshot paused"),this); controls->addWidget(m_refreshButton); controls->addWidget(m_liveUpdates); controls->addStretch(); controls->addWidget(m_refreshStatus); layout->addLayout(controls);
    auto* header=new QHBoxLayout(); m_runtimeObservedCount=new QLabel(tr("Runtime observed: 0 values"),this); m_copyObservedButton=new QPushButton(tr("Copy observed catalog"),this); m_copyObservedButton->setEnabled(false); header->addWidget(m_runtimeObservedCount); header->addStretch(); header->addWidget(m_copyObservedButton); layout->addLayout(header);
    m_runtimeObserved=new QListWidget(this); m_runtimeObserved->setMaximumHeight(120); m_runtimeObserved->setSelectionMode(QAbstractItemView::NoSelection); layout->addWidget(m_runtimeObserved); m_tree->setMinimumHeight(200); layout->addWidget(m_tree, 1);
    m_updateTimer=new QTimer(this); m_updateTimer->setSingleShot(true); m_updateTimer->setInterval(225); connect(m_updateTimer,&QTimer::timeout,this,&Msfs24AircraftStateExplorer::flushValues); connect(m_copyObservedButton,&QPushButton::clicked,this,&Msfs24AircraftStateExplorer::copyObservedCatalog); connect(m_refreshButton,&QPushButton::clicked,this,&Msfs24AircraftStateExplorer::refreshNow); connect(m_liveUpdates,&QCheckBox::toggled,this,&Msfs24AircraftStateExplorer::setLiveUpdatesEnabled);
    if (m_connection) { connect(m_connection,&sx::msfs24::Msfs24Connection::simVarValuesUpdated,this,[this](){ if(m_liveUpdates->isChecked()||m_manualRefresh) queueRefresh(); },Qt::QueuedConnection); connect(m_connection,&sx::msfs24::Msfs24Connection::catalogRefreshCompleted,this,[this](bool success){ if(m_manualRefresh){m_manualRefresh=false;m_refreshButton->setEnabled(true);if(success){queueRefresh();m_refreshStatus->setText(tr("Last refresh: %1").arg(QTime::currentTime().toString(QStringLiteral("HH:mm:ss"))));}else m_refreshStatus->setText(tr("Snapshot paused"));}},Qt::QueuedConnection); refreshNow(); }
    QTimer::singleShot(0, m_tree, &QTreeView::expandAll);
}
void Msfs24AircraftStateExplorer::queueRefresh(){ m_refreshDirty=true; if(!m_updateTimer->isActive()) m_updateTimer->start(); }
void Msfs24AircraftStateExplorer::refreshNow(){ if(!m_connection||m_manualRefresh)return; m_manualRefresh=true; m_refreshButton->setEnabled(false); m_refreshStatus->setText(tr("Refreshing…")); QMetaObject::invokeMethod(m_connection,"requestCatalogRefresh",Qt::QueuedConnection); }
void Msfs24AircraftStateExplorer::setLiveUpdatesEnabled(bool enabled){ if(enabled){m_refreshStatus->setText(tr("Live")); queueRefresh();} else {m_updateTimer->stop();m_refreshDirty=false;m_refreshStatus->setText(tr("Snapshot paused"));} }
void Msfs24AircraftStateExplorer::flushValues(){
    if(!m_refreshDirty||!m_connection) return; m_refreshDirty=false; QElapsedTimer timer; timer.start(); const auto values=m_connection->simVarValues(); const qint64 snapshotUs=timer.nsecsElapsed()/1000; const qint64 now=QDateTime::currentMSecsSinceEpoch();
    for(const auto& value:values){ const auto previous=m_lastValues.value(value.descriptor.id); if(value.status==sx::msfs24::Msfs24VariableStatus::Available&&previous.status!=sx::msfs24::Msfs24VariableStatus::Available&&!m_observed.contains(value.descriptor.id)&&m_observed.size()<100){ auto& e=m_observed[value.descriptor.id]; e.simVar=value.descriptor.simVarName; e.unit=value.descriptor.unitName; e.group=value.descriptor.groupPath; e.source=sourceText(value.descriptor.source); e.firstSeenMs=e.lastSeenMs=now; e.status=value.status; m_runtimeObserved->addItem(QStringLiteral("%1  [%2]").arg(e.simVar,e.unit)); m_runtimeObservedCount->setText(tr("Runtime observed: %1 values").arg(m_observed.size())); m_copyObservedButton->setEnabled(true); } else if(m_observed.contains(value.descriptor.id)&&value.status==sx::msfs24::Msfs24VariableStatus::Available) m_observed[value.descriptor.id].lastSeenMs=now; m_lastValues.insert(value.descriptor.id,value); }
    const qint64 observedUs=timer.nsecsElapsed()/1000-snapshotUs; m_model->applySnapshot(values); const qint64 modelUs=timer.nsecsElapsed()/1000-snapshotUs-observedUs;
    static QElapsedTimer report; static qint64 a=0,b=0,c=0; static int n=0; if(!report.isValid()) report.start(); a+=snapshotUs;b+=observedUs;c+=modelUs;++n; if(report.elapsed()>=1000){ qInfo().noquote()<<QStringLiteral("MSFS24 timing ui snapshot=%1us observed=%2us model=%3us updates=%4").arg(a/n).arg(b/n).arg(c/n).arg(n); report.restart();a=b=c=n=0; }
}
void Msfs24AircraftStateExplorer::copyObservedCatalog() const { QStringList lines{QStringLiteral("SimVar\tUnit\tCatalog group\tSource\tFirst seen\tLast seen\tStatus")}; for(const auto& e:m_observed) lines<<QStringLiteral("%1\t%2\t%3\t%4\t%5\t%6\t%7").arg(e.simVar,e.unit,e.group,e.source,QDateTime::fromMSecsSinceEpoch(e.firstSeenMs).toString(Qt::ISODate),QDateTime::fromMSecsSinceEpoch(e.lastSeenMs).toString(Qt::ISODate),statusText(e.status)); if(auto* c=QApplication::clipboard()) c->setText(lines.join('\n')); }
QString Msfs24AircraftStateExplorer::statusText(sx::msfs24::Msfs24VariableStatus s){ switch(s){case sx::msfs24::Msfs24VariableStatus::Available:return QObject::tr("Available");case sx::msfs24::Msfs24VariableStatus::Unavailable:return QObject::tr("Unavailable");case sx::msfs24::Msfs24VariableStatus::RequestFailed:return QObject::tr("Request failed");case sx::msfs24::Msfs24VariableStatus::Stale:return QObject::tr("Stale");case sx::msfs24::Msfs24VariableStatus::Untested:return QObject::tr("Untested");}return QObject::tr("Untested"); }
QString Msfs24AircraftStateExplorer::sourceText(sx::msfs24::Msfs24CatalogSource s){ switch(s){case sx::msfs24::Msfs24CatalogSource::Official:return QObject::tr("Official");case sx::msfs24::Msfs24CatalogSource::Observed:return QObject::tr("Observed");case sx::msfs24::Msfs24CatalogSource::Community:return QObject::tr("Community");}return QObject::tr("Unknown"); }
