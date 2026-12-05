#pragma once

#include "ui/components/page_view.h"

class ApplicationState;
class QLabel;
class ProductCatalogGateway;
class QScrollArea;
class QTreeWidget;

class ProductDetailsView final : public PageView {
public:
    explicit ProductDetailsView(ApplicationState* state,
                                ProductCatalogGateway* catalogGateway,
                                QWidget* parent = nullptr);

private:
    void refresh();
    void rebuildOverview();
    void rebuildRawFields();
    void setDetailsLoading(bool loading);
    void showDetailsFailure(const QString& message);

    ApplicationState* m_state = nullptr;
    ProductCatalogGateway* m_catalogGateway = nullptr;
    QLabel* m_productName = nullptr;
    QLabel* m_productIdentity = nullptr;
    QLabel* m_loadStatus = nullptr;
    QScrollArea* m_overview = nullptr;
    QTreeWidget* m_rawFields = nullptr;
    QString m_lastRequestedId;
};
