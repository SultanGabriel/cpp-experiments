#pragma once

#include <QString>
#include <QStringList>

enum class ChangeKind {
    Create,
    Update,
    Conflict,
    Unchanged,
};

struct PlannedChange {
    QString draftId;
    QString serverId;
    QString productName;
    ChangeKind kind = ChangeKind::Unchanged;
    QStringList changedFields;
    bool approved = false;
};
