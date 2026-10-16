#include "flight_plan_page.h"

#include "ui/components/widget_helpers.h"

#include <QAbstractItemView>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLineEdit>
#include <QPushButton>
#include <QStringList>
#include <QTableWidget>
#include <QTableWidgetItem>

FlightPlanPage::FlightPlanPage(QWidget* parent)
    : TemplatePage(
          "04 / workflow",
          "Flight-plan builder",
          "A workflow template for editable route input, ordered legs, validation, and selected-leg details.",
          parent)
{
    auto* routeRow = new QHBoxLayout();
    auto* routeInput = new QLineEdit(this);
    routeInput->setPlaceholderText("EDDF DCT SOBRA UL603 BOMBI DCT LOWW");
    auto* parseButton = new QPushButton("Preview route", this);
    parseButton->setObjectName("primaryButton");
    routeRow->addWidget(routeInput, 1);
    routeRow->addWidget(parseButton);

    auto* table = new QTableWidget(this);
    table->setObjectName("exampleTable");
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"Order", "Leg", "Type", "Status"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    auto populate = [table](const QString& route) {
        const QStringList legs = route.trimmed().isEmpty()
            ? QStringList{"EDDF", "SOBRA", "BOMBI", "LOWW"}
            : route.split(' ', Qt::SkipEmptyParts);
        table->setRowCount(0);
        for (int i = 0; i < legs.size(); ++i) {
            table->insertRow(i);
            table->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
            table->setItem(i, 1, new QTableWidgetItem(legs.at(i)));
            table->setItem(i, 2, new QTableWidgetItem(
                i == 0 || i == legs.size() - 1 ? "Airport" : "Fix"));
            table->setItem(i, 3, new QTableWidgetItem("Ready"));
        }
    };

    contentLayout()->addLayout(routeRow);
    contentLayout()->addWidget(table, 1);
    populate(QString());

    connect(parseButton, &QPushButton::clicked,
            this, [routeInput, populate]() {
                populate(routeInput->text());
            });
}
