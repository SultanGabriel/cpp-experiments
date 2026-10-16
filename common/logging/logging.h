#pragma once

#include <QString>

namespace SxLogging {

// Installs the shared Qt message handler and opens the application's log file.
// Call this once after QApplication has set its application name.
void initialize(const QString& applicationId);

// Restores the previous Qt handler and closes the log file. This is mainly
// useful for tests; normal applications can let process shutdown clean it up.
void shutdown();

QString logFilePath();

// Uses Qt's normal category rules, for example:
//   SxLogging::setFilterRules("sx.world.debug=false\nsx.save.info=false");
// The same rules can also be supplied through QT_LOGGING_RULES without code.
void setFilterRules(const QString& rules);

} // namespace SxLogging
