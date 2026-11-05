#pragma once

#include <QString>
#include <QWidget>

class DashboardModulePage final : public QWidget {
    Q_OBJECT

public:
    explicit DashboardModulePage(QString title,
                                  QString subtitle,
                                  QWidget* parent = nullptr);
};
