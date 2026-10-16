#include "panel_lab_page.h"

#include "ui/components/widget_helpers.h"

#include <QDockWidget>
#include <QFormLayout>
#include <QLabel>
#include <QListWidget>
#include <QMainWindow>
#include <QPlainTextEdit>
#include <QTableWidget>
#include <QVBoxLayout>

PanelLabPage::PanelLabPage(QWidget* parent)
    : TemplatePage(
          "07 / layout laboratory",
          "Windowed panel / component lab",
          "A hands-on reference for dockable panels, tables, previews, inspectors, and console areas.",
          parent)
{
    auto* workspace = new QMainWindow(this);
    workspace->setObjectName("panelLabWorkspace");
    workspace->setDockNestingEnabled(true);

    auto* preview = new QWidget(workspace);
    auto* previewLayout = new QVBoxLayout(preview);
    previewLayout->setContentsMargins(18, 18, 18, 18);
    previewLayout->addWidget(new QLabel("Central preview", preview));
    previewLayout->addWidget(new QLabel(
        "This area represents the primary content of a workspace. The panels around it can be moved, resized, floated, or tabified.",
        preview));
    previewLayout->addWidget(TemplateHelpers::makeAirportTable(preview), 1);
    workspace->setCentralWidget(preview);

    auto* componentsDock = new QDockWidget("Components", workspace);
    componentsDock->setObjectName("componentsDock");
    auto* components = new QListWidget(componentsDock);
    components->addItems({"Table", "Preview", "Inspector", "Timeline", "Console"});
    componentsDock->setWidget(components);
    workspace->addDockWidget(Qt::LeftDockWidgetArea, componentsDock);

    auto* inspectorDock = new QDockWidget("Inspector", workspace);
    inspectorDock->setObjectName("inspectorDock");
    auto* inspector = new QFormLayout();
    auto* inspectorWidget = new QWidget(inspectorDock);
    inspectorWidget->setLayout(inspector);
    inspector->addRow("Component", new QLabel("Airport table", inspectorWidget));
    inspector->addRow("Rows", new QLabel("4", inspectorWidget));
    inspector->addRow("Selection", new QLabel("None", inspectorWidget));
    inspectorDock->setWidget(inspectorWidget);
    workspace->addDockWidget(Qt::RightDockWidgetArea, inspectorDock);

    auto* consoleDock = new QDockWidget("Console", workspace);
    consoleDock->setObjectName("consoleDock");
    auto* console = new QPlainTextEdit(consoleDock);
    console->setReadOnly(true);
    console->setPlainText(
        "[info] Panel layout initialized\n"
        "[info] Preview table loaded\n"
        "[info] No active selection");
    consoleDock->setWidget(console);
    workspace->addDockWidget(Qt::BottomDockWidgetArea, consoleDock);

    workspace->resizeDocks({componentsDock, inspectorDock}, {220, 240}, Qt::Horizontal);
    workspace->resizeDocks({consoleDock}, {130}, Qt::Vertical);
    contentLayout()->addWidget(workspace, 1);
}
