#include "goods_market_page.h"

#include "ui/components/candlestick_chart.h"
#include "ui/components/volume_chart.h"

#include <algorithm>
#include <cmath>

#include <QAbstractItemView>
#include <QButtonGroup>
#include <QDateTime>
#include <QDoubleSpinBox>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QRandomGenerator>
#include <QSize>
#include <QStringList>
#include <QStackedWidget>
#include <QTabWidget>
#include <QTableWidget>
#include <QVector>
#include <QVBoxLayout>

namespace {

struct MarketQuote {
    QString commodity;
    QString unit;
    double buy;
    double sell;
    int stock;
    QString change;
    QString volume;
};

const QVector<MarketQuote> kQuotes = {
    {"Medicine", "kg", 31.20, 28.70, 420, "+8.4%", "1,820 kg"},
    {"Machine Parts", "kg", 18.40, 16.95, 1280, "-4.2%", "3,460 kg"},
    {"Food", "kg", 4.21, 3.94, 840, "+2.1%", "6,120 kg"},
    {"Fuel", "L", 2.04, 1.88, 9400, "+0.8%", "18,400 L"},
    {"Electronics", "kg", 42.60, 39.80, 180, "+5.7%", "620 kg"}
};

QLabel* makeLabel(const QString& text, const char* objectName, QWidget* parent)
{
    auto* label = new QLabel(text, parent);
    label->setObjectName(objectName);
    return label;
}

QFrame* makeMetric(const QString& name,
                   const QString& value,
                   QWidget* parent)
{
    auto* metric = new QFrame(parent);
    metric->setObjectName("templateStat");
    auto* layout = new QVBoxLayout(metric);
    layout->setContentsMargins(12, 10, 12, 10);
    layout->setSpacing(3);
    layout->addWidget(makeLabel(name, "cardEyebrow", metric));
    layout->addWidget(makeLabel(value, "templateStatValue", metric));
    return metric;
}

void configureTable(QTableWidget* table)
{
    table->setObjectName("gameDataTable");
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setStretchLastSection(true);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
}

} // namespace

GoodsMarketPage::GoodsMarketPage(QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 10, 0, 0);
    root->setSpacing(12);

    root->addWidget(makeLabel("Goods market", "pageTitle", this));
    root->addWidget(makeLabel(
        "Browse a local market, study its movement, then prepare a buy or sell order.",
        "pageSubtitle", this));

    auto* context = new QFrame(this);
    context->setObjectName("gameWorldContext");
    auto* contextLayout = new QHBoxLayout(context);
    contextLayout->setContentsMargins(12, 8, 12, 8);
    contextLayout->addWidget(makeLabel("EDKA · Aachen-Merzbrück", "cardTitle", context));
    contextLayout->addStretch();
    contextLayout->addWidget(makeLabel("DAY 8 · MOCK MARKET", "dashboardStatus", context));
    root->addWidget(context);

    auto* navigation = new QHBoxLayout();
    navigation->setSpacing(6);
    m_navigation = new QButtonGroup(this);
    m_navigation->setExclusive(true);

    const QStringList stages = {"Market browser", "Commodity detail", "Order ticket"};
    for (int index = 0; index < stages.size(); ++index) {
        auto* button = new QPushButton(stages.at(index), this);
        button->setObjectName("dashboardSubnavButton");
        button->setCheckable(true);
        button->setMinimumHeight(34);
        navigation->addWidget(button);
        m_navigation->addButton(button, index);
    }
    navigation->addStretch();
    root->addLayout(navigation);

    m_pages = new QStackedWidget(this);
    m_pages->setObjectName("marketPages");
    m_pages->addWidget(createMarketBrowserPage());
    m_pages->addWidget(createCommodityDetailPage());
    m_pages->addWidget(createOrderTicketPage());
    root->addWidget(m_pages, 1);

    connect(m_navigation, &QButtonGroup::idClicked,
            m_pages, &QStackedWidget::setCurrentIndex);
    m_navigation->button(0)->setChecked(true);
    m_pages->setCurrentIndex(0);

    connect(m_marketTable, &QTableWidget::itemSelectionChanged,
            this, &GoodsMarketPage::selectQuote);
    connect(m_orderTabs, &QTabWidget::currentChanged,
            this, [this] { updateOrderPreview(); });
    connect(m_quantity, qOverload<double>(&QDoubleSpinBox::valueChanged),
            this, [this] { updateOrderPreview(); });
    connect(m_action, &QPushButton::clicked,
            this, &GoodsMarketPage::executeMockOrder);

    m_marketTable->selectRow(0);
}

QWidget* GoodsMarketPage::createMarketBrowserPage()
{
    auto* page = new QWidget(m_pages);
    auto* root = new QVBoxLayout(page);
    root->setContentsMargins(0, 10, 0, 0);
    root->setSpacing(10);

    auto* metrics = new QGridLayout();
    metrics->setHorizontalSpacing(10);
    metrics->addWidget(makeMetric("MARKET", "EDKA", page), 0, 0);
    metrics->addWidget(makeMetric("TRACKED GOODS", "5", page), 0, 1);
    metrics->addWidget(makeMetric("MARKET VOLUME", "30,420 kg", page), 0, 2);
    metrics->addWidget(makeMetric("STATUS", "Active", page), 0, 3);
    root->addLayout(metrics);

    auto* heading = new QHBoxLayout();
    heading->addWidget(makeLabel("Local quotes", "sectionTitle", page));
    heading->addStretch();
    heading->addWidget(makeLabel(
        "Select a row to inspect the commodity.", "mutedText", page));
    root->addLayout(heading);

    m_marketTable = new QTableWidget(kQuotes.size(), 7, page);
    m_marketTable->setHorizontalHeaderLabels({
        "Commodity", "Buy", "Sell", "Stock", "24h", "Volume", "Unit"
    });
    configureTable(m_marketTable);
    m_marketTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);

    for (int row = 0; row < kQuotes.size(); ++row) {
        const MarketQuote& quote = kQuotes.at(row);
        const QStringList values = {
            quote.commodity,
            QString("€%1").arg(quote.buy, 0, 'f', 2),
            QString("€%1").arg(quote.sell, 0, 'f', 2),
            QString::number(quote.stock) + " " + quote.unit,
            quote.change,
            quote.volume,
            quote.unit
        };
        for (int column = 0; column < values.size(); ++column) {
            m_marketTable->setItem(row, column, new QTableWidgetItem(values.at(column)));
        }
    }
    root->addWidget(m_marketTable, 1);

    auto* footer = new QFrame(page);
    footer->setObjectName("emptyState");
    auto* footerLayout = new QHBoxLayout(footer);
    footerLayout->setContentsMargins(14, 10, 14, 10);
    footerLayout->addWidget(makeLabel(
        "Mock market data · later supplied by the market simulation service.",
        "mockNotice", footer));
    footerLayout->addStretch();
    auto* next = new QPushButton("Open selected commodity", footer);
    next->setObjectName("primaryButton");
    footerLayout->addWidget(next);
    connect(next, &QPushButton::clicked, this, [this] {
        m_pages->setCurrentIndex(1);
        m_navigation->button(1)->setChecked(true);
    });
    root->addWidget(footer);

    return page;
}

QWidget* GoodsMarketPage::createCommodityDetailPage()
{
    auto* page = new QWidget(m_pages);
    auto* root = new QVBoxLayout(page);
    root->setContentsMargins(0, 10, 0, 0);
    root->setSpacing(10);

    auto* heading = new QHBoxLayout();
    auto* titleColumn = new QVBoxLayout();
    titleColumn->setSpacing(2);
    m_detailCommodity = makeLabel("Medicine", "pageTitle", page);
    titleColumn->addWidget(m_detailCommodity);
    m_detailStatus = makeLabel("EDKA · hourly market history · mocked", "pageSubtitle", page);
    titleColumn->addWidget(m_detailStatus);
    heading->addLayout(titleColumn, 1);
    auto* tradeButton = new QPushButton("Open order ticket", page);
    tradeButton->setObjectName("primaryButton");
    heading->addWidget(tradeButton, 0, Qt::AlignVCenter);
    root->addLayout(heading);

    auto* metrics = new QGridLayout();
    metrics->setHorizontalSpacing(10);
    m_detailBuy = makeLabel("€31.20 / kg", "templateStatValue", page);
    m_detailSell = makeLabel("€28.70 / kg", "templateStatValue", page);
    m_detailStock = makeLabel("420 kg", "templateStatValue", page);
    m_detailChange = makeLabel("+8.4%", "positiveValue", page);
    auto* buyMetric = new QFrame(page);
    buyMetric->setObjectName("templateStat");
    auto* buyLayout = new QVBoxLayout(buyMetric);
    buyLayout->addWidget(makeLabel("BUY QUOTE", "cardEyebrow", buyMetric));
    buyLayout->addWidget(m_detailBuy);
    auto* sellMetric = new QFrame(page);
    sellMetric->setObjectName("templateStat");
    auto* sellLayout = new QVBoxLayout(sellMetric);
    sellLayout->addWidget(makeLabel("SELL QUOTE", "cardEyebrow", sellMetric));
    sellLayout->addWidget(m_detailSell);
    auto* stockMetric = new QFrame(page);
    stockMetric->setObjectName("templateStat");
    auto* stockLayout = new QVBoxLayout(stockMetric);
    stockLayout->addWidget(makeLabel("LOCAL STOCK", "cardEyebrow", stockMetric));
    stockLayout->addWidget(m_detailStock);
    auto* changeMetric = new QFrame(page);
    changeMetric->setObjectName("templateStat");
    auto* changeLayout = new QVBoxLayout(changeMetric);
    changeLayout->addWidget(makeLabel("24H CHANGE", "cardEyebrow", changeMetric));
    changeLayout->addWidget(m_detailChange);
    metrics->addWidget(buyMetric, 0, 0);
    metrics->addWidget(sellMetric, 0, 1);
    metrics->addWidget(stockMetric, 0, 2);
    metrics->addWidget(changeMetric, 0, 3);
    root->addLayout(metrics);

    root->addWidget(createChartPanel(page, m_detailCandles, m_detailVolume, false), 1);

    connect(tradeButton, &QPushButton::clicked, this, [this] {
        m_pages->setCurrentIndex(2);
        m_navigation->button(2)->setChecked(true);
    });

    return page;
}

QWidget* GoodsMarketPage::createOrderTicketPage()
{
    auto* page = new QWidget(m_pages);
    auto* root = new QVBoxLayout(page);
    root->setContentsMargins(0, 10, 0, 0);
    root->setSpacing(10);

    auto* heading = new QHBoxLayout();
    auto* titleColumn = new QVBoxLayout();
    titleColumn->setSpacing(2);
    m_orderCommodity = makeLabel("Medicine order", "pageTitle", page);
    titleColumn->addWidget(m_orderCommodity);
    titleColumn->addWidget(makeLabel(
        "Review the live-looking mock quote before preparing a transaction.",
        "pageSubtitle", page));
    heading->addLayout(titleColumn, 1);
    heading->addWidget(makeLabel("NO ENGINE CONNECTION", "mockNotice", page),
                       0, Qt::AlignVCenter);
    root->addLayout(heading);

    auto* content = new QHBoxLayout();
    content->setSpacing(12);
    content->addWidget(createChartPanel(page, m_orderCandles, m_orderVolume, true), 3);

    auto* orderPanel = new QFrame(page);
    orderPanel->setObjectName("tradeTicket");
    auto* orderLayout = new QVBoxLayout(orderPanel);
    orderLayout->setContentsMargins(16, 14, 16, 14);
    orderLayout->setSpacing(8);
    orderLayout->addWidget(makeLabel("Order ticket", "cardTitle", orderPanel));

    m_orderTabs = new QTabWidget(orderPanel);
    m_orderTabs->setObjectName("marketOrderTabs");
    auto* buyTab = new QWidget(m_orderTabs);
    auto* buyLayout = new QVBoxLayout(buyTab);
    buyLayout->setContentsMargins(8, 8, 8, 8);
    buyLayout->addWidget(makeLabel("Buy goods from local market stock.", "mutedText", buyTab));
    buyLayout->addStretch();
    auto* sellTab = new QWidget(m_orderTabs);
    auto* sellLayout = new QVBoxLayout(sellTab);
    sellLayout->setContentsMargins(8, 8, 8, 8);
    sellLayout->addWidget(makeLabel("Sell goods from company inventory at this airport.", "mutedText", sellTab));
    sellLayout->addStretch();
    m_orderTabs->addTab(buyTab, "Buy");
    m_orderTabs->addTab(sellTab, "Sell");
    orderLayout->addWidget(m_orderTabs);

    orderLayout->addWidget(makeLabel("Quantity", "cardEyebrow", orderPanel));
    m_quantity = new QDoubleSpinBox(orderPanel);
    m_quantity->setRange(1.0, 10000.0);
    m_quantity->setValue(25.0);
    m_quantity->setDecimals(1);
    m_quantity->setSuffix(" kg");
    orderLayout->addWidget(m_quantity);
    m_quote = makeLabel("Buy quote · €31.20 / kg", "mutedText", orderPanel);
    orderLayout->addWidget(m_quote);
    m_estimate = makeLabel("Estimated cost · €780.00", "templateStatValue", orderPanel);
    orderLayout->addWidget(m_estimate);
    orderLayout->addWidget(makeLabel(
        "Mock only · no cash, inventory, or market state will change.",
        "mockNotice", orderPanel));
    m_action = new QPushButton("Mock buy", orderPanel);
    m_action->setObjectName("primaryButton");
    orderLayout->addWidget(m_action);
    m_orderStatus = makeLabel("", "mutedText", orderPanel);
    m_orderStatus->setWordWrap(true);
    orderLayout->addWidget(m_orderStatus);
    orderLayout->addStretch();
    content->addWidget(orderPanel, 2);
    root->addLayout(content, 1);

    return page;
}

QFrame* GoodsMarketPage::createChartPanel(QWidget* parent,
                                          CandlestickChart*& candleChart,
                                          VolumeChart*& volumeChart,
                                          bool compact)
{
    auto* panel = new QFrame(parent);
    panel->setObjectName("marketChartPanel");
    auto* layout = new QVBoxLayout(panel);
    layout->setContentsMargins(12, 10, 12, 10);
    layout->setSpacing(4);
    layout->addWidget(makeLabel("Hourly price and volume", "cardTitle", panel));

    candleChart = new CandlestickChart(panel);
    candleChart->setTitle("Medicine · hourly price");
    candleChart->setShowVolume(false);
    candleChart->setShowGrid(true);
    candleChart->setMinimumSize(compact ? QSize(360, 190) : QSize(560, 260));
    layout->addWidget(candleChart, 3);

    volumeChart = new VolumeChart(panel);
    volumeChart->setTitle("Hourly volume");
    volumeChart->setShowGrid(true);
    volumeChart->setMinimumSize(compact ? QSize(360, 80) : QSize(560, 110));
    layout->addWidget(volumeChart, 1);
    return panel;
}

void GoodsMarketPage::selectQuote()
{
    const int row = m_marketTable->currentRow();
    if (row < 0 || row >= kQuotes.size()) {
        return;
    }

    const MarketQuote& quote = kQuotes.at(row);
    m_commodity = quote.commodity;
    m_unit = quote.unit;
    m_ask = quote.buy;
    m_bid = quote.sell;
    m_quantity->setSuffix(" " + quote.unit);
    m_detailCommodity->setText(quote.commodity);
    m_detailStatus->setText(QString("EDKA · hourly market history · %1 volume")
                                .arg(quote.volume));
    m_detailBuy->setText(QString("€%1 / %2").arg(quote.buy, 0, 'f', 2).arg(quote.unit));
    m_detailSell->setText(QString("€%1 / %2").arg(quote.sell, 0, 'f', 2).arg(quote.unit));
    m_detailStock->setText(QString::number(quote.stock) + " " + quote.unit);
    m_detailChange->setText(quote.change);
    m_orderCommodity->setText(quote.commodity + " order");
    updateCharts();
    updateOrderPreview();
}

void GoodsMarketPage::updateCharts()
{
    if (m_ask <= 0.0) {
        return;
    }

    QVector<Candlestick> candles;
    QVector<VolumePoint> volumes;
    candles.reserve(72);
    volumes.reserve(72);

    const int row = std::max(0, m_marketTable->currentRow());
    QRandomGenerator generator(static_cast<quint32>(0x51A7u + row * 137u));
    const QDateTime start = QDateTime::currentDateTime().addSecs(-71 * 3600);
    double previousClose = m_ask * (0.88 + row * 0.018);

    for (int index = 0; index < 72; ++index) {
        const double open = previousClose;
        const double wave = std::sin(index * 0.24 + row) * 0.004;
        const double noise = (generator.generateDouble() - 0.5) * 0.012;
        const double close = std::max(0.01, open * (1.0 + wave + noise));
        const double wick = open * (0.004 + generator.generateDouble() * 0.012);
        const double quantity = 300.0 + generator.generateDouble() * 1400.0
                                + std::abs(close - open) * 22.0;

        Candlestick candle;
        candle.timestamp = start.addSecs(index * 3600);
        candle.open = open;
        candle.close = close;
        candle.high = std::max(open, close) + wick;
        candle.low = std::max(0.01, std::min(open, close) - wick);
        candle.quantity = quantity;
        candle.volume = quantity;
        candles.push_back(candle);

        VolumePoint point;
        point.timestamp = candle.timestamp;
        point.quantity = quantity;
        point.rising = close >= open;
        volumes.push_back(point);
        previousClose = close;
    }

    const auto apply = [&candles, &volumes](CandlestickChart* candleChart,
                                             VolumeChart* volumeChart,
                                             const QString& title) {
        if (!candleChart || !volumeChart) {
            return;
        }
        candleChart->setTitle(title);
        candleChart->setCandles(candles);
        candleChart->resetView();
        volumeChart->setPoints(volumes);
        volumeChart->resetView();
    };

    apply(m_detailCandles, m_detailVolume, m_commodity + " · hourly price");
    apply(m_orderCandles, m_orderVolume, m_commodity + " · order context");
}

void GoodsMarketPage::updateOrderPreview()
{
    if (!m_quantity || !m_orderTabs) {
        return;
    }

    const bool buying = m_orderTabs->currentIndex() == 0;
    const double price = buying ? m_ask : m_bid;
    const double total = price * m_quantity->value();
    const QString side = buying ? "Buy" : "Sell";
    m_quote->setText(QString("%1 quote · €%2 / %3")
                         .arg(side)
                         .arg(price, 0, 'f', 2)
                         .arg(m_unit));
    m_estimate->setText(QString("Estimated %1 · €%2")
                            .arg(buying ? "cost" : "proceeds")
                            .arg(total, 0, 'f', 2));
    m_action->setText(buying ? "Mock buy" : "Mock sell");
}

void GoodsMarketPage::executeMockOrder()
{
    const bool buying = m_orderTabs->currentIndex() == 0;
    const double price = buying ? m_ask : m_bid;
    m_orderStatus->setText(QString("Mock %1 prepared: %2 %3 %4 at €%5 / %3. Engine integration pending.")
                               .arg(buying ? "buy" : "sell")
                               .arg(m_quantity->value(), 0, 'f', 1)
                               .arg(m_unit)
                               .arg(m_commodity)
                               .arg(price, 0, 'f', 2));
}
