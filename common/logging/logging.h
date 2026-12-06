#pragma once

#include <QString>

namespace SxLogging {

// Process-global logging service. initialize() installs one global Qt message
// handler and opens the application's rotating log file. Call it once after
// QApplication has set its application name.
void initialize(const QString& applicationId);

// Restores the previous Qt handler and closes the log file. This is mainly
// useful for tests; normal applications can let process shutdown clean it up.
void shutdown();

QString logFilePath();

// Output goes to stderr and the rotating log file. Uses Qt's normal category
// rules, for example:
//   SxLogging::setFilterRules("sx.database.debug=false\nsx.game.save.info=false");
// The same rules can also be supplied through QT_LOGGING_RULES without code.
// Category names, stderr behavior, and rotation policy are process-facing
// contracts and must not change silently during refactors.
void setFilterRules(const QString& rules);

} // namespace SxLogging
