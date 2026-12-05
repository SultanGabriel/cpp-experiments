#include "activity_panel.h"

#include <QDateTime>
#include <QLabel>
#include <QListWidget>
#include <QVBoxLayout>

ActivityPanel::ActivityPanel(QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("reorderActivityPanel"));

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 8, 10, 10);
    layout->setSpacing(5);

    auto* hint = new QLabel(
        QStringLiteral("Session events summarize authentication, catalog requests, and local workflow activity."),
        this);
    hint->setObjectName(QStringLiteral("mutedText"));
    m_events = new QListWidget(this);
    m_events->setObjectName(QStringLiteral("reorderActivityList"));
    m_events->setSelectionMode(QAbstractItemView::NoSelection);

    layout->addWidget(hint);
    layout->addWidget(m_events, 1);

    appendEvent(QStringLiteral("Application shell initialized"));
    appendEvent(QStringLiteral("Network services ready"));
}

void ActivityPanel::appendEvent(const QString& message)
{
    const QString timestamp = QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss"));
    m_events->insertItem(0, QStringLiteral("%1  %2").arg(timestamp, message));
}
