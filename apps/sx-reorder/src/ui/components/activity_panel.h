#pragma once

#include <QWidget>

class QListWidget;

class ActivityPanel final : public QWidget {
    Q_OBJECT

public:
    explicit ActivityPanel(QWidget* parent = nullptr);

public slots:
    void appendEvent(const QString& message);

private:
    QListWidget* m_events = nullptr;
};
