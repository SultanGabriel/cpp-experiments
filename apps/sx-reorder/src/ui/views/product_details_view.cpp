#include "product_details_view.h"

#include "application/application_state.h"
#include "infrastructure/network/product_catalog_gateway.h"

#include <QFormLayout>
#include <QFrame>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonValue>
#include <QLabel>
#include <QLocale>
#include <QPushButton>
#include <QScrollArea>
#include <QTabWidget>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QVBoxLayout>

namespace {

QString textOrDash(const QString& value)
{
    return value.trimmed().isEmpty() ? QStringLiteral("—") : value;
}

QString numberOrDash(double value, int precision = 4)
{
    return value == 0.0
        ? QStringLiteral("—")
        : QLocale().toString(value, 'f', precision);
}

QString integerOrDash(int value)
{
    return value == 0 ? QStringLiteral("—") : QLocale().toString(value);
}

QString dateOrDash(const QDateTime& value)
{
    return value.isValid()
        ? QLocale().toString(value.toLocalTime(), QLocale::LongFormat)
        : QStringLiteral("—");
}

QFrame* makeSection(const QString& title,
                    const QList<QPair<QString, QString>>& fields,
                    QWidget* parent)
{
    auto* section = new QFrame(parent);
    section->setObjectName(QStringLiteral("productDetailSection"));
    auto* layout = new QVBoxLayout(section);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(10);

    auto* titleLabel = new QLabel(title, section);
    titleLabel->setObjectName(QStringLiteral("sectionTitle"));
    layout->addWidget(titleLabel);

    auto* form = new QFormLayout();
    form->setContentsMargins(0, 0, 0, 0);
    form->setHorizontalSpacing(22);
    form->setVerticalSpacing(8);
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    for (const auto& field : fields) {
        auto* value = new QLabel(textOrDash(field.second), section);
        value->setObjectName(QStringLiteral("productDetailValue"));
        value->setWordWrap(true);
        value->setTextInteractionFlags(Qt::TextSelectableByMouse
                                       | Qt::LinksAccessibleByMouse);
        value->setOpenExternalLinks(false);
        form->addRow(field.first, value);
    }
    layout->addLayout(form);
    return section;
}

QString jsonScalarText(const QJsonValue& value)
{
    if (value.isNull() || value.isUndefined()) {
        return QStringLiteral("null");
    }
    if (value.isBool()) {
        return value.toBool() ? QStringLiteral("true") : QStringLiteral("false");
    }
    if (value.isDouble()) {
        return QString::number(value.toDouble(), 'g', 15);
    }
    if (value.isString()) {
        return value.toString();
    }
    return {};
}

void appendJsonValue(QTreeWidgetItem* parent,
                     const QString& key,
                     const QJsonValue& value)
{
    auto* item = new QTreeWidgetItem(parent);
    item->setText(0, key);
    if (value.isObject()) {
        item->setText(1, QStringLiteral("Object (%1 fields)")
                             .arg(value.toObject().size()));
        const QJsonObject object = value.toObject();
        for (auto it = object.cbegin(); it != object.cend(); ++it) {
            appendJsonValue(item, it.key(), it.value());
        }
    } else if (value.isArray()) {
        const QJsonArray array = value.toArray();
        item->setText(1, QStringLiteral("Array (%1 items)").arg(array.size()));
        for (int index = 0; index < array.size(); ++index) {
            appendJsonValue(item, QStringLiteral("[%1]").arg(index), array.at(index));
        }
    } else {
        item->setText(1, jsonScalarText(value));
    }
}

} // namespace

ProductDetailsView::ProductDetailsView(ApplicationState* state,
                                       ProductCatalogGateway* catalogGateway,
                                       QWidget* parent)
    : PageView(QStringLiteral("Server catalog"),
               QStringLiteral("Product details"),
               QStringLiteral("A complete read-only representation of the selected server product."),
               parent)
    , m_state(state)
    , m_catalogGateway(catalogGateway)
{
    auto* back = new QPushButton(QStringLiteral("Back to catalog"), this);
    back->setObjectName(QStringLiteral("secondaryButton"));
    actionsLayout()->addWidget(back);

    auto* identity = new QFrame(this);
    identity->setObjectName(QStringLiteral("productDetailHero"));
    auto* identityLayout = new QVBoxLayout(identity);
    identityLayout->setContentsMargins(18, 16, 18, 16);
    identityLayout->setSpacing(4);
    m_productName = new QLabel(QStringLiteral("No product selected"), identity);
    m_productName->setObjectName(QStringLiteral("templateHeroTitle"));
    m_productIdentity = new QLabel(identity);
    m_productIdentity->setObjectName(QStringLiteral("mutedText"));
    m_productIdentity->setWordWrap(true);
    m_loadStatus = new QLabel(identity);
    m_loadStatus->setObjectName(QStringLiteral("reorderInlineStatus"));
    m_loadStatus->setWordWrap(true);
    identityLayout->addWidget(m_productName);
    identityLayout->addWidget(m_productIdentity);
    identityLayout->addWidget(m_loadStatus);

    auto* tabs = new QTabWidget(this);
    tabs->setObjectName(QStringLiteral("productDetailsTabs"));
    m_overview = new QScrollArea(tabs);
    m_overview->setObjectName(QStringLiteral("productDetailsOverview"));
    m_overview->setWidgetResizable(true);
    m_overview->setFrameShape(QFrame::NoFrame);
    m_rawFields = new QTreeWidget(tabs);
    m_rawFields->setObjectName(QStringLiteral("productRawFields"));
    m_rawFields->setHeaderLabels(
        {QStringLiteral("API field"), QStringLiteral("Value")});
    m_rawFields->setAlternatingRowColors(true);
    m_rawFields->setUniformRowHeights(true);
    m_rawFields->setColumnWidth(0, 310);
    tabs->addTab(m_overview, QStringLiteral("Overview"));
    tabs->addTab(m_rawFields, QStringLiteral("All API fields"));

    contentLayout()->addWidget(identity);
    contentLayout()->addWidget(tabs, 1);

    connect(back, &QPushButton::clicked, this, [this]() {
        if (m_state) {
            m_lastRequestedId.clear();
            m_state->setCurrentPage(PageId::ServerCatalog);
        }
    });
    if (m_state) {
        connect(m_state, &ApplicationState::selectedProductChanged,
                this, &ProductDetailsView::refresh);
        connect(m_state, &ApplicationState::currentPageChanged,
                this, [this](PageId page) {
            if (page == PageId::ProductDetails) {
                refresh();
            } else {
                m_lastRequestedId.clear();
            }
        });
    }
    if (m_catalogGateway) {
        connect(m_catalogGateway,
                &ProductCatalogGateway::productDetailsLoadingChanged,
                this, &ProductDetailsView::setDetailsLoading);
        connect(m_catalogGateway, &ProductCatalogGateway::productDetailsFailed,
                this, &ProductDetailsView::showDetailsFailure);
        connect(m_catalogGateway, &ProductCatalogGateway::productDetailsLoaded,
                this, [this](const ProductRecord& product) {
            m_loadStatus->setText(QStringLiteral("Complete server record loaded."));
            if (m_state) {
                m_state->selectProduct(product);
            }
        });
    }
    refresh();
}

void ProductDetailsView::refresh()
{
    if (!m_state || !m_state->selectedProduct().has_value()) {
        m_productName->setText(QStringLiteral("No product selected"));
        m_productIdentity->setText(
            QStringLiteral("Return to the server catalog and choose a product."));
        m_loadStatus->clear();
    } else {
        const auto& product = *m_state->selectedProduct();
        m_productName->setText(textOrDash(product.name));
        m_productIdentity->setText(
            QStringLiteral("%1 · %2 · %3")
                .arg(textOrDash(product.articleNumber),
                     textOrDash(product.ean), textOrDash(product.id)));
        if (m_catalogGateway
            && m_state->currentPage() == PageId::ProductDetails
            && !product.id.isEmpty()
            && m_lastRequestedId != product.id) {
            m_lastRequestedId = product.id;
            m_catalogGateway->loadProductDetails(product.id);
        }
    }
    rebuildOverview();
    rebuildRawFields();
}

void ProductDetailsView::setDetailsLoading(bool loading)
{
    if (loading) {
        m_loadStatus->setText(
            QStringLiteral("Loading the complete product record from the server…"));
    }
}

void ProductDetailsView::showDetailsFailure(const QString& message)
{
    m_loadStatus->setText(
        QStringLiteral("Could not load additional product fields: %1. Showing catalog data.")
            .arg(message));
}

void ProductDetailsView::rebuildOverview()
{
    if (QWidget* previous = m_overview->takeWidget()) {
        previous->deleteLater();
    }
    auto* content = new QWidget(m_overview);
    auto* layout = new QVBoxLayout(content);
    layout->setContentsMargins(0, 12, 12, 12);
    layout->setSpacing(12);

    if (!m_state || !m_state->selectedProduct().has_value()) {
        layout->addStretch();
        m_overview->setWidget(content);
        return;
    }
    const auto& product = *m_state->selectedProduct();
    layout->addWidget(makeSection(
        QStringLiteral("Identity"),
        {{QStringLiteral("Server ID"), product.id},
         {QStringLiteral("State"), product.status == ProductStatus::Disabled
              ? QStringLiteral("Disabled") : QStringLiteral("Active")},
         {QStringLiteral("Product name"), product.name},
         {QStringLiteral("Article number"), product.articleNumber},
         {QStringLiteral("EAN"), product.ean},
         {QStringLiteral("Carton EAN"), product.cartonEan},
         {QStringLiteral("Description"), product.description}},
        content));
    layout->addWidget(makeSection(
        QStringLiteral("Classification & ownership"),
        {{QStringLiteral("Category"), product.category},
         {QStringLiteral("Product group"), product.productGroup},
         {QStringLiteral("Batch group"), product.batchGroup},
         {QStringLiteral("Brand / producer"), product.brandName},
         {QStringLiteral("Producer group"), product.producerGroup},
         {QStringLiteral("Producer address"), product.producerAddress},
         {QStringLiteral("Supplier"), product.supplier},
         {QStringLiteral("Supplier ID"), product.supplierId},
         {QStringLiteral("Country"), product.countryCode}},
        content));
    layout->addWidget(makeSection(
        QStringLiteral("Commercial"),
        {{QStringLiteral("Price per carton"), numberOrDash(product.pricePerCarton)},
         {QStringLiteral("Minimum order quantity"), integerOrDash(product.minimumOrderQuantity)},
         {QStringLiteral("Batch minimum quantity"), integerOrDash(product.batchMinimumOrderQuantity)},
         {QStringLiteral("Supplier full-pallet price"), numberOrDash(product.supplierFullPalletPrice)},
         {QStringLiteral("Deposit per piece"), numberOrDash(product.depositPerPiece)},
         {QStringLiteral("Packaging"), product.packaging}},
        content));
    layout->addWidget(makeSection(
        QStringLiteral("Pallet sale prices"),
        {{QStringLiteral("1/32 pallet"), numberOrDash(product.thirtySecondPalletPrice)},
         {QStringLiteral("1/16 pallet"), numberOrDash(product.sixteenthPalletPrice)},
         {QStringLiteral("1/8 pallet"), numberOrDash(product.eighthPalletPrice)},
         {QStringLiteral("1/4 pallet"), numberOrDash(product.quarterPalletPrice)},
         {QStringLiteral("1/2 pallet"), numberOrDash(product.halfPalletPrice)},
         {QStringLiteral("Full pallet"), numberOrDash(product.fullPalletPrice)}},
        content));
    layout->addWidget(makeSection(
        QStringLiteral("Logistics & presentation"),
        {{QStringLiteral("Pieces per carton"), integerOrDash(product.piecesPerCarton)},
         {QStringLiteral("Cartons per pallet"), integerOrDash(product.cartonsPerPallet)},
         {QStringLiteral("Weight / volume per carton"), product.weightPerCarton},
         {QStringLiteral("Weight / volume standard"), product.weightStandard},
         {QStringLiteral("Only full pallets"), product.onlyFullPallets
              ? QStringLiteral("Yes") : QStringLiteral("No")},
         {QStringLiteral("Display item"), product.showcaseDisplay
              ? QStringLiteral("Yes") : QStringLiteral("No")},
         {QStringLiteral("Image references"), product.imageUrls.join(QChar('\n'))}},
        content));
    layout->addWidget(makeSection(
        QStringLiteral("Server metadata"),
        {{QStringLiteral("Created"), dateOrDash(product.createdAt)},
         {QStringLiteral("Updated"), dateOrDash(product.updatedAt)},
         {QStringLiteral("Server version"), integerOrDash(product.serverVersion)},
         {QStringLiteral("Raw top-level fields"), QString::number(product.rawData.size())}},
        content));
    layout->addStretch();
    m_overview->setWidget(content);
}

void ProductDetailsView::rebuildRawFields()
{
    m_rawFields->clear();
    if (!m_state || !m_state->selectedProduct().has_value()) {
        return;
    }
    const QJsonObject raw = m_state->selectedProduct()->rawData;
    for (auto it = raw.cbegin(); it != raw.cend(); ++it) {
        auto* item = new QTreeWidgetItem(m_rawFields);
        item->setText(0, it.key());
        if (it.value().isObject()) {
            item->setText(1, QStringLiteral("Object (%1 fields)")
                                 .arg(it.value().toObject().size()));
            const QJsonObject object = it.value().toObject();
            for (auto child = object.cbegin(); child != object.cend(); ++child) {
                appendJsonValue(item, child.key(), child.value());
            }
        } else if (it.value().isArray()) {
            const QJsonArray array = it.value().toArray();
            item->setText(1, QStringLiteral("Array (%1 items)").arg(array.size()));
            for (int index = 0; index < array.size(); ++index) {
                appendJsonValue(item, QStringLiteral("[%1]").arg(index), array.at(index));
            }
        } else {
            item->setText(1, jsonScalarText(it.value()));
        }
    }
    m_rawFields->expandToDepth(0);
    m_rawFields->resizeColumnToContents(0);
}
