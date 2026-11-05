#include "ui/app/dashboard_window.h"

#include <logging/logging.h>
#include <logging/logging_categories.h>
#include <sx/version.h>

#include <QApplication>
#include <QDebug>
#include <QFile>

namespace {

void appendStyleSheet(QApplication& application, const QString& resourcePath)
{
    QFile styleSheet(resourcePath);
    if (!styleSheet.open(QFile::ReadOnly | QFile::Text)) {
        qWarning() << "Could not open stylesheet:" << resourcePath
                   << styleSheet.errorString();
        return;
    }

    application.setStyleSheet(application.styleSheet()
                              + QString::fromUtf8(styleSheet.readAll()));
}

void applyDashboardStyle(QApplication& application)
{
    appendStyleSheet(application, QStringLiteral(":/qdarkstyle/dark/darkstyle.qss"));
    appendStyleSheet(application, QStringLiteral(":/sx-world-sphere/application.qss"));
    appendStyleSheet(application, QStringLiteral(":/sx-world-sphere/dashboard.qss"));
}

} // namespace

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    QApplication::setApplicationName(QStringLiteral("SX Dashboard"));
    QApplication::setApplicationVersion(SX_GIT_VERSION);

    SxLogging::initialize(QStringLiteral("sx-dashboard"));
    qCInfo(sxAppLog) << "Starting SX Dashboard version" << SX_GIT_VERSION;

    applyDashboardStyle(application);

    DashboardWindow window;
    window.resize(1100, 700);
    window.show();

    return QApplication::exec();
}
