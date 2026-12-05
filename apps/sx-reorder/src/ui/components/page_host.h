#pragma once

#include "application/page_id.h"

#include <QHash>
#include <QStackedWidget>

class ApplicationState;
class EnvironmentStore;
class ProductCatalogGateway;

class PageHost final : public QStackedWidget {
    Q_OBJECT

public:
    explicit PageHost(ApplicationState* state,
                      EnvironmentStore* environmentStore,
                      ProductCatalogGateway* catalogGateway,
                      QWidget* parent = nullptr);

signals:
    void signOutRequested();

private:
    void registerPage(PageId page, QWidget* view);
    void showPage(PageId page);

    QHash<int, int> m_pageIndexes;
};
