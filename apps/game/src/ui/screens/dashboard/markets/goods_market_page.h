#pragma once

#include <QString>
#include <QWidget>

class CandlestickChart;
class QButtonGroup;
class QDoubleSpinBox;
class QFrame;
class QLabel;
class QPushButton;
class QStackedWidget;
class QTableWidget;
class QTabWidget;
class VolumeChart;

class GoodsMarketPage final : public QWidget {
    Q_OBJECT

public:
    explicit GoodsMarketPage(QWidget* parent = nullptr);

private:
    QWidget* createMarketBrowserPage();
    QWidget* createCommodityDetailPage();
    QWidget* createOrderTicketPage();
    QFrame* createChartPanel(QWidget* parent,
                             CandlestickChart*& candleChart,
                             VolumeChart*& volumeChart,
                             bool compact);

    void selectQuote();
    void updateCharts();
    void updateOrderPreview();
    void executeMockOrder();

    QButtonGroup* m_navigation = nullptr;
    QStackedWidget* m_pages = nullptr;
    QTableWidget* m_marketTable = nullptr;

    CandlestickChart* m_detailCandles = nullptr;
    VolumeChart* m_detailVolume = nullptr;
    CandlestickChart* m_orderCandles = nullptr;
    VolumeChart* m_orderVolume = nullptr;

    QTabWidget* m_orderTabs = nullptr;
    QDoubleSpinBox* m_quantity = nullptr;
    QPushButton* m_action = nullptr;

    QLabel* m_detailCommodity = nullptr;
    QLabel* m_detailStatus = nullptr;
    QLabel* m_detailBuy = nullptr;
    QLabel* m_detailSell = nullptr;
    QLabel* m_detailStock = nullptr;
    QLabel* m_detailChange = nullptr;
    QLabel* m_orderCommodity = nullptr;
    QLabel* m_quote = nullptr;
    QLabel* m_estimate = nullptr;
    QLabel* m_orderStatus = nullptr;

    QString m_commodity;
    QString m_unit;
    double m_ask = 0.0;
    double m_bid = 0.0;
};
