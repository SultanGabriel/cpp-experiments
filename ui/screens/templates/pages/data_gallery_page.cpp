#include "data_gallery_page.h"

#include "../template_helpers.h"

#include <QComboBox>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QList>
#include <QStackedWidget>
#include <QTableWidget>
#include <QStringList>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QVBoxLayout>

DataGalleryPage::DataGalleryPage(QWidget* parent)
    : TemplatePage(
          "08 / presentation patterns",
          "Data presentation gallery",
          "Compare several ways of presenting the same airport data before committing a pattern to the real application.",
          parent)
{
    auto* selectorRow = new QHBoxLayout();
    selectorRow->addWidget(new QLabel("Presentation", this));
    auto* selector = new QComboBox(this);
    selector->addItems({"Table", "Cards", "Tree", "Key-value", "Timeline", "Map"});
    selectorRow->addWidget(selector);
    selectorRow->addStretch();

    auto* views = new QStackedWidget(this);
    views->addWidget(TemplateHelpers::makeAirportTable(this));

    auto* cardsPage = new QWidget(this);
    auto* cardsLayout = new QGridLayout(cardsPage);
    cardsLayout->setSpacing(12);
    const QList<QStringList> cards = {
        {"EDDF", "Frankfurt Main", "Germany"},
        {"EGLL", "London Heathrow", "United Kingdom"},
        {"KJFK", "John F. Kennedy", "United States"},
        {"LOWW", "Vienna International", "Austria"}
    };
    for (int i = 0; i < cards.size(); ++i) {
        auto* card = TemplateHelpers::makePanel(cardsPage);
        auto* cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(16, 16, 16, 16);
        auto* ident = new QLabel(cards.at(i).at(0), card);
        ident->setObjectName("sectionTitle");
        cardLayout->addWidget(ident);
        cardLayout->addWidget(new QLabel(cards.at(i).at(1), card));
        auto* country = new QLabel(cards.at(i).at(2), card);
        country->setObjectName("mutedText");
        cardLayout->addWidget(country);
        cardsLayout->addWidget(card, i / 2, i % 2);
    }
    views->addWidget(cardsPage);

    auto* tree = new QTreeWidget(this);
    tree->setHeaderLabels({"Feature hierarchy", "Value"});
    auto* airports = new QTreeWidgetItem(tree, {"Airports", "4"});
    new QTreeWidgetItem(airports, {"EDDF", "Frankfurt Main"});
    new QTreeWidgetItem(airports, {"EGLL", "London Heathrow"});
    new QTreeWidgetItem(airports, {"KJFK", "John F. Kennedy"});
    new QTreeWidgetItem(airports, {"LOWW", "Vienna International"});
    airports->setExpanded(true);
    views->addWidget(tree);

    auto* keyValue = TemplateHelpers::makePanel(this);
    auto* keyValueForm = new QFormLayout(keyValue);
    keyValueForm->setContentsMargins(28, 28, 28, 28);
    keyValueForm->addRow("Ident", new QLabel("EDDF", keyValue));
    keyValueForm->addRow("Name", new QLabel("Frankfurt Main", keyValue));
    keyValueForm->addRow("Country", new QLabel("Germany", keyValue));
    keyValueForm->addRow("Latitude", new QLabel("50.0379", keyValue));
    keyValueForm->addRow("Longitude", new QLabel("8.5622", keyValue));
    views->addWidget(keyValue);

    auto* timeline = new QWidget(this);
    auto* timelineLayout = new QVBoxLayout(timeline);
    const QList<QStringList> events = {
        {"08:30", "Database loaded", "Airport records available"},
        {"08:32", "Overlay refreshed", "1,000 markers prepared"},
        {"08:35", "Route selected", "EDDF to LOWW"},
        {"08:37", "Workspace ready", "No pending actions"}
    };
    for (const auto& event : events) {
        auto* row = new QFrame(timeline);
        row->setObjectName("timelineRow");
        auto* rowLayout = new QHBoxLayout(row);
        rowLayout->addWidget(new QLabel(event.at(0), row));
        auto* eventTitle = new QLabel(event.at(1), row);
        eventTitle->setObjectName("sectionTitle");
        rowLayout->addWidget(eventTitle);
        rowLayout->addWidget(new QLabel(event.at(2), row), 1);
        timelineLayout->addWidget(row);
    }
    timelineLayout->addStretch();
    views->addWidget(timeline);

    auto* map = TemplateHelpers::makePanel(this);
    auto* mapLayout = new QVBoxLayout(map);
    mapLayout->addStretch();
    auto* mapTitle = new QLabel("Map presentation", map);
    mapTitle->setObjectName("sectionTitle");
    mapLayout->addWidget(mapTitle, 0, Qt::AlignHCenter);
    mapLayout->addWidget(new QLabel(
        "The same records could become markers, clusters, heatmaps, or selected regions.",
        map), 0, Qt::AlignHCenter);
    mapLayout->addStretch();
    views->addWidget(map);

    contentLayout()->addLayout(selectorRow);
    contentLayout()->addWidget(views, 1);
    connect(selector,
            qOverload<int>(&QComboBox::currentIndexChanged),
            views,
            &QStackedWidget::setCurrentIndex);
}
