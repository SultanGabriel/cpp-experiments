#pragma once

#include <QMetaType>

enum class PageId {
    Dashboard,
    ServerCatalog,
    ProductDetails,
    Imports,
    DraftItems,
    Changes,
    Suppliers,
    Activity,
    Settings,
};

Q_DECLARE_METATYPE(PageId)
