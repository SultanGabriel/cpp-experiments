#pragma once

#include "save_creation/new_save_draft.h"

#include <QVector>

class WorldCatalog {
public:
    QVector<AirportOption> airports() const;
    QString worldName() const;
};
