#pragma once

#include <QString>
#include <QStringList>

enum class DraftItemStatus {
    NeedsReview,
    Invalid,
    Ready,
    Matched,
};

struct DraftItem {
    QString localId;
    QString articleNumber;
    QString ean;
    QString name;
    QString supplier;
    DraftItemStatus status = DraftItemStatus::NeedsReview;
    QString matchedServerId;
    QStringList validationMessages;
};
