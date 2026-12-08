// sx-world-sphere.cpp : Defines the entry point for the application.
//

#include "sx-world-sphere.h"
#include "debug_logging_categories.h"
#include "window_main.h"

#include <logging/logging.h>
#include <logging/logging_categories.h>
#include <sx/version.h>

#include <QApplication>
#include <QFile>
#include <QTextStream>
#include <QDebug>

using namespace std;


static void applyDarkStyle(QApplication& app)
{
	QFile file(":/qdarkstyle/dark/darkstyle.qss");

	if (!file.exists())   {
		qWarning("Unable to set stylesheet, file not found\n");
	}

    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        qWarning() << "Could not open stylesheet:"
                   << file.fileName()
                   << file.errorString();
        return;
    }

    app.setStyleSheet(QString::fromUtf8(file.readAll()));

    qDebug("Sucessfully loaded stylesheet!");

    QFile semanticStyle(":/sx-world-sphere/application.qss");
    if (semanticStyle.open(QFile::ReadOnly | QFile::Text)) {
        app.setStyleSheet(app.styleSheet()
                          + QString::fromUtf8(semanticStyle.readAll()));
    } else {
        qWarning() << "Could not open application stylesheet:"
                   << semanticStyle.fileName()
                   << semanticStyle.errorString();
    }
}

int main(int argc, char* argv[]) {
    QApplication a(argc, argv);
    a.setApplicationName("debug-utils");
    a.setApplicationVersion(SX_GIT_VERSION);
    SxLogging::initialize("debug-utils");
    qCInfo(sxAppLog) << "Starting debug-utils version" << SX_GIT_VERSION;
    qCDebug(sxDebugLog) << "MSFS24 Lab logging is available through sx.msfs24.";

    applyDarkStyle(a);

    MainWindow w;
    w.resize(1400, 800);
    w.show();

    return a.exec();
}
