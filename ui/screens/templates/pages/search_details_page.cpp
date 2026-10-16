#include "search_details_page.h"

#include "ui/components/widget_helpers.h"

#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QSplitter>
#include <QVBoxLayout>

SearchDetailsPage::SearchDetailsPage(QWidget* parent)
    : TemplatePage(
          "02 / master detail",
          "Search and details",
          "A practical pattern for finding airports, navigation aids, or database records and inspecting one selected result.",
          parent)
{
    auto* splitter = new QSplitter(Qt::Horizontal, this);
    auto* resultsPanel = TemplateHelpers::makePanel(splitter);
    auto* resultsLayout = new QVBoxLayout(resultsPanel);
    auto* search = new QLineEdit(resultsPanel);
    search->setPlaceholderText("Search airports or navigation data...");
    auto* results = new QListWidget(resultsPanel);
    results->addItems({
        "EDDF  Frankfurt Main",
        "EGLL  London Heathrow",
        "KJFK  John F. Kennedy",
        "LOWW  Vienna International"
    });
    resultsLayout->addWidget(new QLabel("Search", resultsPanel));
    resultsLayout->addWidget(search);
    resultsLayout->addWidget(new QLabel("Results", resultsPanel));
    resultsLayout->addWidget(results, 1);

    auto* detailPanel = TemplateHelpers::makePanel(splitter);
    auto* detailLayout = new QVBoxLayout(detailPanel);
    auto* detailTitle = new QLabel("EDDF / Frankfurt Main", detailPanel);
    detailTitle->setObjectName("sectionTitle");
    auto* detailText = new QLabel(
        "Selected feature\n\n"
        "Type: Airport\n"
        "Country: Germany\n"
        "Elevation: 364 ft\n"
        "Runways: 4\n\n"
        "This panel can later be connected to the airport repository and feature-selection service.",
        detailPanel);
    detailText->setObjectName("mutedText");
    detailText->setWordWrap(true);
    detailLayout->addWidget(detailTitle);
    detailLayout->addWidget(detailText);
    detailLayout->addStretch();

    splitter->addWidget(resultsPanel);
    splitter->addWidget(detailPanel);
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 2);

    contentLayout()->addWidget(splitter, 1);

    connect(results, &QListWidget::currentTextChanged,
            detailTitle, [detailTitle](const QString& text) {
                detailTitle->setText(text);
            });
    results->setCurrentRow(0);
}
