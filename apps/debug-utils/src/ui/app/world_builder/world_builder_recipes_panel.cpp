#include "world_builder_recipes_panel.h"

#include "ui/components/widget_helpers.h"

#include <QLabel>
#include <QVBoxLayout>

WorldBuilderRecipesPanel::WorldBuilderRecipesPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    auto* panel = TemplateHelpers::makePanel(this);
    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setContentsMargins(22, 22, 22, 22);

    auto* title = new QLabel("Recipes and facilities", panel);
    title->setObjectName("sectionTitle");
    auto* text = new QLabel(
        "Reserved for the next authoring slice:\n\n"
        "• facility types\n"
        "• recipes and input/output definitions\n"
        "• region-specific content\n"
        "• validation and dependency previews",
        panel);
    text->setObjectName("mutedText");
    text->setWordWrap(true);
    panelLayout->addWidget(title);
    panelLayout->addWidget(text);
    panelLayout->addStretch();
    layout->addWidget(panel, 1);
}
