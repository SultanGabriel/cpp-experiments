#include "logging.h"

#include "logging_categories.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMutex>
#include <QMutexLocker>
#include <QStandardPaths>

#include <cstdio>

namespace {

constexpr qint64 MaxLogBytes = 5 * 1024 * 1024;
constexpr int MaxRotatedLogs = 3;

QMutex g_mutex;
QFile g_logFile;
QString g_logPath;
QtMessageHandler g_previousHandler = nullptr;
bool g_initialized = false;

QChar severityLetter(QtMsgType type)
{
    switch (type) {
    case QtDebugMsg: return QLatin1Char('D');
    case QtInfoMsg: return QLatin1Char('I');
    case QtWarningMsg: return QLatin1Char('W');
    case QtCriticalMsg: return QLatin1Char('C');
    case QtFatalMsg: return QLatin1Char('F');
    }
    return QLatin1Char('?');
}

void rotateLogs(const QString& path)
{
    if (!QFileInfo::exists(path) || QFileInfo(path).size() < MaxLogBytes) {
        return;
    }

    for (int index = MaxRotatedLogs - 1; index >= 1; --index) {
        const QString older = path + "." + QString::number(index);
        const QString newer = path + "." + QString::number(index + 1);
        QFile::remove(newer);
        QFile::rename(older, newer);
    }

    QFile::remove(path + ".1");
    QFile::rename(path, path + ".1");
}

void messageHandler(QtMsgType type,
                    const QMessageLogContext& context,
                    const QString& message)
{
    const QString timestamp = QDateTime::currentDateTime().toString(Qt::ISODateWithMs);
    const QString category = context.category ? QString::fromUtf8(context.category)
                                              : QStringLiteral("default");
    const QString source = context.file
        ? QString(" (%1:%2)").arg(QString::fromUtf8(context.file)).arg(context.line)
        : QString();
    const QString line = QString("%1 %2 [%3] %4%5\n")
                             .arg(QString(severityLetter(type)), timestamp,
                                  category, message, source);

    {
        QMutexLocker locker(&g_mutex);
        const QByteArray output = line.toLocal8Bit();
        std::fwrite(output.constData(), 1, static_cast<size_t>(output.size()), stderr);
        std::fflush(stderr);

        if (g_logFile.isOpen()) {
            g_logFile.write(line.toUtf8());
            g_logFile.flush();
        }
    }
}

} // namespace

namespace SxLogging {

void initialize(const QString& applicationId)
{
    QString initializedPath;
    {
        QMutexLocker locker(&g_mutex);
        if (g_initialized) {
            return;
        }

        const QString baseDirectory = QStandardPaths::writableLocation(
            QStandardPaths::AppLocalDataLocation);
        const QString logDirectory = baseDirectory.isEmpty()
            ? QDir::currentPath() + "/logs"
            : baseDirectory + "/logs";
        QDir().mkpath(logDirectory);

        g_logPath = QDir(logDirectory).filePath(applicationId + ".log");
        rotateLogs(g_logPath);
        g_logFile.setFileName(g_logPath);
        g_logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);

        g_previousHandler = qInstallMessageHandler(messageHandler);
        g_initialized = true;
        initializedPath = g_logPath;
    }

#ifdef SX_DEBUG_BUILD
    // Keep our development diagnostics visible while the applications are
    // still being built out. QT_LOGGING_RULES can override this at runtime.
    QLoggingCategory::setFilterRules(QStringLiteral("sx.*.debug=true"));
#endif

    // FIXME {SX-TASK}: Load persisted/user-facing logging rules instead of
    // relying on this development default.

    qCInfo(sxAppLog) << "Logging initialized. File:" << initializedPath;
}

void shutdown()
{
    QMutexLocker locker(&g_mutex);
    if (!g_initialized) {
        return;
    }

    qInstallMessageHandler(g_previousHandler);
    g_previousHandler = nullptr;
    g_logFile.close();
    g_logPath.clear();
    g_initialized = false;
}

QString logFilePath()
{
    QMutexLocker locker(&g_mutex);
    return g_logPath;
}

void setFilterRules(const QString& rules)
{
    QLoggingCategory::setFilterRules(rules);
}

} // namespace SxLogging
