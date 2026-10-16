#include "map_workspace_page.h"

#include "ui/components/widget_helpers.h"

#include <QCheckBox>
#include <QLabel>
#include <QSplitter>
#include <QVBoxLayout>

MapWorkspacePage::MapWorkspacePage(QWidget* parent)
    : TemplatePage(
          "03 / spatial workspace",
          "Globe / map workspace",
          "A clean application-facing map layout. The real renderer stays isolated in Debug until this workspace is ready to use it.",
          parent)
{
    auto* body = new QSplitter(Qt::Horizontal, this);
    auto* viewport = TemplateHelpers::makePanel(body);
    auto* viewportLayout = new QVBoxLayout(viewport);
    auto* viewportTitle = new QLabel("Map or globe viewport", viewport);
    viewportTitle->setObjectName("sectionTitle");
    auto* viewportText = new QLabel(
        "This placeholder represents the future user-facing renderer. Toolbars, overlays, selection, and map state can be layered around it.",
        viewport);
    viewportText->setObjectName("mutedText");
    viewportText->setWordWrap(true);
    viewportLayout->addStretch();
    viewportLayout->addWidget(viewportTitle, 0, Qt::AlignHCenter);
    viewportLayout->addWidget(viewportText, 0, Qt::AlignHCenter);
    viewportLayout->addStretch();

    auto* layers = TemplateHelpers::makePanel(body);
    auto* layerLayout = new QVBoxLayout(layers);
    layerLayout->addWidget(new QLabel("Layers and context", layers));
    for (const QString& layer : {"Airports", "VORs", "NDBs", "Airways", "Flight plan"}) {
        auto* check = new QCheckBox(layer, layers);
        check->setChecked(layer == "Airports" || layer == "VORs");
        layerLayout->addWidget(check);
    }
    layerLayout->addSpacing(12);
    layerLayout->addWidget(new QLabel("Selection", layers));
    auto* selection = new QLabel("No feature selected", layers);
    selection->setObjectName("mutedText");
    selection->setWordWrap(true);
    layerLayout->addWidget(selection);
    layerLayout->addStretch();

    body->addWidget(viewport);
    body->addWidget(layers);
    body->setStretchFactor(0, 3);
    body->setStretchFactor(1, 1);
    contentLayout()->addWidget(body, 1);
}
