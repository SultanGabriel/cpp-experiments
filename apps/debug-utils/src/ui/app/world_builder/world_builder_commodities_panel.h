#pragma once

#include "database/world_builder_service.h"

#include <QVector>
#include <QWidget>

class QLineEdit;
class QTableWidget;

class WorldBuilderCommoditiesPanel final : public QWidget {
    Q_OBJECT

public:
    explicit WorldBuilderCommoditiesPanel(QWidget* parent = nullptr);

    QVector<WorldCommodityDefinition> definitions(QString* error = nullptr) const;
    void resetDefaults();

private:
    void filterRows(const QString& text);

    QLineEdit* m_filter = nullptr;
    QTableWidget* m_table = nullptr;
};
