#pragma once

#include <QWidget>

class QLineEdit;
class QPushButton;
class QListWidget;
class QCheckBox;
class QLabel;

class SearchDock : public QWidget {
    Q_OBJECT

public:
    explicit SearchDock(QWidget* parent = nullptr);

    void clearResults();
    void addResult(const QString& displayText, const QVariant& payload);
    void setStatusText(const QString& text);

signals:
    void searchRequested(
        const QString& text,
        bool airports,
        bool waypoints,
        bool vors,
        bool ndbs
    );

    void resultSelected(const QVariant& payload);

private:
    void emitSearch();

private:
    QLineEdit* m_searchInput = nullptr;
    QPushButton* m_searchButton = nullptr;
    QListWidget* m_resultsList = nullptr;

    QCheckBox* m_airportsBox = nullptr;
    QCheckBox* m_waypointsBox = nullptr;
    QCheckBox* m_vorsBox = nullptr;
    QCheckBox* m_ndbsBox = nullptr;

    QLabel* m_statusLabel = nullptr;
};
