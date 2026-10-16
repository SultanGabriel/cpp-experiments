#include "empty_workspace_page.h"

#include "ui/components/widget_helpers.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

EmptyWorkspacePage::EmptyWorkspacePage(QWidget* parent)
    : TemplatePage(
          "01 / foundation",
          "Empty workspace",
          "A quiet starting point with a clear content area and room for future navigation.",
          parent)
{
    auto* emptyPanel = TemplateHelpers::makePanel(this);
    auto* emptyLayout = new QVBoxLayout(emptyPanel);
    emptyLayout->setContentsMargins(28, 28, 28, 28);
    emptyLayout->setSpacing(8);

    auto* title = new QLabel("Nothing is open", emptyPanel);
    title->setObjectName("sectionTitle");
    auto* text = new QLabel(
        "This is a useful default for a new session, an empty project, or a future map workspace before the user selects a data source.",
        emptyPanel);
    text->setObjectName("mutedText");
    text->setWordWrap(true);
    auto* openButton = new QPushButton("Open a data source", emptyPanel);
    openButton->setObjectName("primaryButton");

    emptyLayout->addWidget(title);
    emptyLayout->addWidget(text);
    emptyLayout->addSpacing(10);
    emptyLayout->addWidget(openButton, 0, Qt::AlignLeft);
    emptyLayout->addStretch();

    contentLayout()->addWidget(emptyPanel, 1);
}
