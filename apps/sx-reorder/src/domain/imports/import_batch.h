#pragma once

#include <QDateTime>
#include <QString>

enum class ImportBatchStatus {
    Draft,
    Parsing,
    NeedsReview,
    Ready,
    Completed,
    Failed,
};

struct ImportBatch {
    QString id;
    QString sourceName;
    QString supplier;
    ImportBatchStatus status = ImportBatchStatus::Draft;
    int itemCount = 0;
    int issueCount = 0;
    QDateTime createdAt;
};
