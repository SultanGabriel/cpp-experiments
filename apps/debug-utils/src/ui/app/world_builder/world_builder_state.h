#pragma once

#include <QHash>
#include <QSet>
#include <QString>

// Data shared by the builder panels. Widget-specific paging, sorting, and
// editor controls stay with their owning panel; this is the cross-panel
// authoring session that the future workspace will expose to all panels.
struct WorldBuilderState {
    QSet<int> selectedAirportIds;
    QHash<int, QString> airportIdentById;
    bool sourceReady = false;
};
