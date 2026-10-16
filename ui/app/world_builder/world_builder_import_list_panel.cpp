#include "world_builder_import_list_panel.h"

#include "ui/components/widget_helpers.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QVBoxLayout>

WorldBuilderImportListPanel::WorldBuilderImportListPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    auto* panel = TemplateHelpers::makePanel(this);
    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setContentsMargins(22, 22, 22, 22);
    panelLayout->setSpacing(10);

    auto* title = new QLabel("Airport import list", panel);
    title->setObjectName("sectionTitle");
    auto* description = new QLabel(
        "Keep a portable list of airport IDENT codes for authoring and repeatable imports. "
        "Paste values separated by commas; whitespace is trimmed and duplicate identifiers are removed.",
        panel);
    description->setObjectName("mutedText");
    description->setWordWrap(true);

    auto* actions = new QHBoxLayout();
    actions->setContentsMargins(0, 0, 0, 0);
    actions->setSpacing(6);
    auto* fromSelection = new QPushButton("From selection", panel);
    fromSelection->setObjectName("secondaryButton");
    auto* applyList = new QPushButton("Apply list to selection", panel);
    applyList->setObjectName("primaryButton");
    auto* saveList = new QPushButton("Save to file...", panel);
    saveList->setObjectName("secondaryButton");
    auto* clearList = new QPushButton("Clear text", panel);
    clearList->setObjectName("secondaryButton");
    actions->addWidget(fromSelection);
    actions->addWidget(applyList);
    actions->addWidget(saveList);
    actions->addWidget(clearList);
    actions->addStretch();

    m_editor = new QPlainTextEdit(panel);
    m_editor->setObjectName("worldBuilderImportList");
    m_editor->setPlaceholderText("EDDF, KJFK, EGLL, ...");
    m_editor->setLineWrapMode(QPlainTextEdit::WidgetWidth);
    m_editor->setMinimumHeight(180);

    m_status = new QLabel(
        "No import list loaded. Use From selection or paste a comma-separated list.", panel);
    m_status->setObjectName("wizardStatus");
    m_status->setWordWrap(true);

    auto* hint = new QLabel(
        "Examples accepted: EDDF,KJFK · EDDF, KJFK · EDDF ,  KJFK. "
        "Applying a list replaces the current airport selection with all matching open airports.",
        panel);
    hint->setObjectName("mutedText");
    hint->setWordWrap(true);

    panelLayout->addWidget(title);
    panelLayout->addWidget(description);
    panelLayout->addLayout(actions);
    panelLayout->addWidget(m_editor, 1);
    panelLayout->addWidget(m_status);
    panelLayout->addWidget(hint);
    layout->addWidget(panel, 1);

    connect(fromSelection, &QPushButton::clicked,
            this, &WorldBuilderImportListPanel::fromSelectionRequested);
    connect(applyList, &QPushButton::clicked,
            this, &WorldBuilderImportListPanel::applyListRequested);
    connect(saveList, &QPushButton::clicked,
            this, &WorldBuilderImportListPanel::saveListRequested);
    connect(clearList, &QPushButton::clicked,
            this, &WorldBuilderImportListPanel::clearTextRequested);
}

QString WorldBuilderImportListPanel::text() const
{
    return m_editor ? m_editor->toPlainText() : QString();
}

void WorldBuilderImportListPanel::setText(const QString& text)
{
    if (m_editor) {
        m_editor->setPlainText(text);
    }
}

void WorldBuilderImportListPanel::clearText()
{
    if (m_editor) {
        m_editor->clear();
    }
}

void WorldBuilderImportListPanel::setStatusText(const QString& text)
{
    if (m_status) {
        m_status->setText(text);
    }
}
