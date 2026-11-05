#include "ui/app/game_window.h"

#include <logging/logging.h>
#include <logging/logging_categories.h>
#include <sx/version.h>

#include <QApplication>
#include <QDebug>
#include <QFile>

namespace {

void applyGameStyle(QApplication& application)
{
    QFile darkStyle(":/qdarkstyle/dark/darkstyle.qss");
    if (darkStyle.open(QFile::ReadOnly | QFile::Text)) {
        application.setStyleSheet(QString::fromUtf8(darkStyle.readAll()));
    }

    QFile semanticStyle(":/sx-world-sphere/application.qss");
    if (semanticStyle.open(QFile::ReadOnly | QFile::Text)) {
        application.setStyleSheet(application.styleSheet()
                                  + QString::fromUtf8(semanticStyle.readAll()));
    } else {
        qWarning() << "Could not open game stylesheet:" << semanticStyle.errorString();
    }

    QFile gameStyle(":/sx-world-sphere/game.qss");
    if (gameStyle.open(QFile::ReadOnly | QFile::Text)) {
        application.setStyleSheet(application.styleSheet()
                                  + QString::fromUtf8(gameStyle.readAll()));
    } else {
        qWarning() << "Could not open game-specific stylesheet:" << gameStyle.errorString();
    }
}

} // namespace

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    QApplication::setApplicationName(SX_PRODUCT_NAME);
    QApplication::setApplicationVersion(SX_GIT_VERSION);
    SxLogging::initialize("game");
    qCInfo(sxAppLog) << "Starting" << SX_PRODUCT_NAME
                     << "version" << SX_GIT_VERSION;
    applyGameStyle(application);

    GameWindow window;
    window.resize(1280, 720);
    window.show();

    return QApplication::exec();
}
