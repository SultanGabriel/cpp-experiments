#include "world_builder_market_profiles_panel.h"

#include "ui/components/widget_helpers.h"

#include <QLabel>
#include <QVBoxLayout>

WorldBuilderMarketProfilesPanel::WorldBuilderMarketProfilesPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    auto* panel = TemplateHelpers::makePanel(this);
    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setContentsMargins(22, 22, 22, 22);
    panelLayout->setSpacing(10);

    auto* title = new QLabel("Generated market profiles", panel);
    title->setObjectName("sectionTitle");
    auto* text = new QLabel(
        "Market profiles are derived during world creation from airport characteristics, deterministic profile seeds, and the commodity definitions.\n\n"
        "This tab is intentionally a preview surface for future per-region tuning, bulk editing, and profile templates. The first builder pass generates them from stable rules.",
        panel);
    text->setObjectName("wizardPreviewText");
    text->setWordWrap(true);
    panelLayout->addWidget(title);
    panelLayout->addWidget(text);
    panelLayout->addStretch();
    layout->addWidget(panel, 1);
}
