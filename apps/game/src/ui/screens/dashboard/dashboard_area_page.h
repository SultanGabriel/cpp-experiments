#pragma once

#include <QString>
#include <functional>
#include <QVector>
#include <QWidget>

class QButtonGroup;
class QStackedWidget;

using DashboardPageFactory = std::function<QWidget*(QWidget* parent)>;

struct DashboardSubpage {
    QString title;
    QString subtitle;
    DashboardPageFactory factory;
};

class DashboardAreaPage final : public QWidget {
    Q_OBJECT

public:
    explicit DashboardAreaPage(QString title,
                               QString subtitle,
                               QVector<DashboardSubpage> subpages,
                               QWidget* parent = nullptr);

private:
    QButtonGroup* m_navigation = nullptr;
    QStackedWidget* m_pages = nullptr;
};
