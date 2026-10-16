#include "settings_page.h"

#include "ui/components/widget_helpers.h"

#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>

SettingsPage::SettingsPage(QWidget* parent)
    : TemplatePage(
          "06 / configuration",
          "Settings and preferences",
          "A categorized form pattern for appearance, data sources, renderer preferences, and application behavior.",
          parent)
{
    auto* panel = TemplateHelpers::makePanel(this);
    auto* form = new QFormLayout(panel);
    form->setContentsMargins(24, 24, 24, 24);
    form->setHorizontalSpacing(22);
    form->setVerticalSpacing(14);

    auto* theme = new QComboBox(panel);
    theme->addItems({"Dark", "Light", "System"});
    auto* database = new QLineEdit("little_navmap_msfs24.sqlite", panel);
    auto* textureResolution = new QComboBox(panel);
    textureResolution->addItems({"1k", "2k", "4k", "10k"});
    textureResolution->setCurrentText("10k");
    auto* markerLimit = new QSpinBox(panel);
    markerLimit->setRange(100, 10000);
    markerLimit->setValue(1000);
    auto* rememberLayout = new QCheckBox("Remember panel layout", panel);
    rememberLayout->setChecked(true);

    form->addRow("Theme", theme);
    form->addRow("Database", database);
    form->addRow("Texture resolution", textureResolution);
    form->addRow("Overlay marker limit", markerLimit);
    form->addRow("Workspace", rememberLayout);

    contentLayout()->addWidget(panel);
    contentLayout()->addStretch();
}
