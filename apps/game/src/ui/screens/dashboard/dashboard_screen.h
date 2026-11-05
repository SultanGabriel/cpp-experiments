#pragma once

#include "dashboard_area_page.h"
#include "save/save_types.h"

#include <QWidget>

class QButtonGroup;
class QLabel;
class QStackedWidget;

class DashboardScreen final : public QWidget {
    Q_OBJECT

public:
    explicit DashboardScreen(QWidget* parent = nullptr);

    void setSaveSummary(const SaveSummary& summary);

signals:
    void exitRequested();

private:
    QWidget* createOverviewPage();
    void addPrimaryArea(const QString& title,
                        const QString& subtitle,
                        const QVector<DashboardSubpage>& subpages);

    QButtonGroup* m_navigation = nullptr;
    QStackedWidget* m_pages = nullptr;
    QLabel* m_saveContext = nullptr;
    QLabel* m_day = nullptr;
    QLabel* m_cash = nullptr;
};
