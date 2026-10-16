#include "world_builder_commodities_panel.h"

#include "ui/components/widget_helpers.h"

#include <QAbstractItemView>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSet>
#include <QSignalBlocker>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

WorldBuilderCommoditiesPanel::WorldBuilderCommoditiesPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    auto* toolbar = new QHBoxLayout();
    auto* title = new QLabel("Game commodities", this);
    title->setObjectName("sectionTitle");
    m_filter = new QLineEdit(this);
    m_filter->setPlaceholderText("Filter commodities...");
    auto* addButton = new QPushButton("Add", this);
    addButton->setObjectName("secondaryButton");
    auto* removeButton = new QPushButton("Remove", this);
    removeButton->setObjectName("secondaryButton");
    auto* resetButton = new QPushButton("Reset defaults", this);
    resetButton->setObjectName("secondaryButton");
    toolbar->addWidget(title);
    toolbar->addStretch();
    toolbar->addWidget(m_filter, 1);
    toolbar->addWidget(addButton);
    toolbar->addWidget(removeButton);
    toolbar->addWidget(resetButton);

    m_table = new QTableWidget(this);
    m_table->setObjectName("exampleTable");
    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels({"ID", "Name", "Base price", "Volatility", "Target stock"});
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->verticalHeader()->setVisible(false);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::DoubleClicked |
                             QAbstractItemView::EditKeyPressed |
                             QAbstractItemView::SelectedClicked);

    auto* hint = new QLabel(
        "These definitions are game-owned, not imported from LNM. Changes remain in this authoring session and are included when world.db is created.",
        this);
    hint->setObjectName("mutedText");
    hint->setWordWrap(true);

    layout->addLayout(toolbar);
    layout->addWidget(m_table, 1);
    layout->addWidget(hint);

    connect(m_filter, &QLineEdit::textChanged,
            this, &WorldBuilderCommoditiesPanel::filterRows);
    connect(addButton, &QPushButton::clicked,
            this, [this]() {
                const int row = m_table->rowCount();
                m_table->insertRow(row);
                m_table->setItem(row, 0, new QTableWidgetItem("new_commodity"));
                m_table->setItem(row, 1, new QTableWidgetItem("New Commodity"));
                m_table->setItem(row, 2, new QTableWidgetItem("10.00"));
                m_table->setItem(row, 3, new QTableWidgetItem("0.20"));
                m_table->setItem(row, 4, new QTableWidgetItem("1000"));
                m_table->selectRow(row);
            });
    connect(removeButton, &QPushButton::clicked,
            this, [this]() {
                const int row = m_table->currentRow();
                if (row >= 0) {
                    m_table->removeRow(row);
                }
            });
    connect(resetButton, &QPushButton::clicked,
            this, &WorldBuilderCommoditiesPanel::resetDefaults);
}

void WorldBuilderCommoditiesPanel::filterRows(const QString& text)
{
    const QString filter = text.trimmed();
    for (int row = 0; row < m_table->rowCount(); ++row) {
        bool matches = filter.isEmpty();
        for (int column = 0; !matches && column < m_table->columnCount(); ++column) {
            const auto* item = m_table->item(row, column);
            matches = item && item->text().contains(filter, Qt::CaseInsensitive);
        }
        m_table->setRowHidden(row, !matches);
    }
}

QVector<WorldCommodityDefinition> WorldBuilderCommoditiesPanel::definitions(QString* error) const
{
    QVector<WorldCommodityDefinition> definitions;
    QSet<QString> ids;
    for (int row = 0; row < m_table->rowCount(); ++row) {
        const QString id = m_table->item(row, 0)->text().trimmed();
        const QString name = m_table->item(row, 1)->text().trimmed();
        bool basePriceOk = false;
        bool volatilityOk = false;
        bool targetStockOk = false;
        const double basePrice = m_table->item(row, 2)->text().toDouble(&basePriceOk);
        const double volatility = m_table->item(row, 3)->text().toDouble(&volatilityOk);
        const double targetStock = m_table->item(row, 4)->text().toDouble(&targetStockOk);

        if (id.isEmpty() || name.isEmpty() || ids.contains(id) || !basePriceOk
            || !volatilityOk || !targetStockOk || basePrice <= 0.0
            || volatility < 0.0 || targetStock <= 0.0) {
            if (error) {
                *error = QString("Commodity row %1 is invalid or duplicated. Check ID, name, price, volatility, and target stock.")
                              .arg(row + 1);
            }
            return {};
        }
        ids.insert(id);
        definitions.push_back({id, name, basePrice, volatility, targetStock});
    }

    if (definitions.isEmpty() && error) {
        *error = "At least one commodity is required.";
    }
    return definitions;
}

void WorldBuilderCommoditiesPanel::resetDefaults()
{
    const QSignalBlocker blocker(m_table);
    const QVector<WorldCommodityDefinition> defaults = defaultWorldCommodities();
    m_table->setRowCount(0);
    for (int row = 0; row < defaults.size(); ++row) {
        const auto& commodity = defaults.at(row);
        m_table->insertRow(row);
        m_table->setItem(row, 0, new QTableWidgetItem(commodity.id));
        m_table->setItem(row, 1, new QTableWidgetItem(commodity.name));
        m_table->setItem(row, 2, new QTableWidgetItem(QString::number(commodity.basePrice, 'f', 2)));
        m_table->setItem(row, 3, new QTableWidgetItem(QString::number(commodity.volatility, 'f', 2)));
        m_table->setItem(row, 4, new QTableWidgetItem(QString::number(commodity.targetStock, 'f', 0)));
    }
    filterRows(m_filter->text());
}
