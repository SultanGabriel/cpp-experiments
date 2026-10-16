#pragma once

#include "../template_page.h"

#include "database/world_builder_service.h"

#include <QHash>
#include <QSet>

class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QComboBox;
class QCheckBox;
class QSpinBox;
class QTableView;
class QTableWidget;
class QStandardItemModel;
class QSortFilterProxyModel;
class QTabWidget;

class WorldBuilderPage : public TemplatePage {
    Q_OBJECT

public:
    explicit WorldBuilderPage(QWidget* parent = nullptr);

private:
    QWidget* makeSetupTab();
    QWidget* makeAirportsTab();
    QWidget* makeImportListTab();
    QWidget* makeCommoditiesTab();
    QWidget* makeMarketProfilesTab();
    QWidget* makeRecipesTab();
    void previewSource();
    void loadAirportLocationValues();
    void loadAirportPage(int page);
    void searchAirports();
    void clearAirportFilters();
    void refreshAirportPage();
    void sortAirports(int column, bool descending);
    AirportQuery currentAirportQuery() const;
    void createWorld();
    void appendLog(const QString& message);
    void applyAirportFilters();
    void updateAirportSelectionStatus();
    void setVisibleAirportSelection(Qt::CheckState state);
    void populateAirportTable(const QVector<Airport>& airports);
    QVector<int> selectedAirportIds() const;
    QStringList parsedImportIdentifiers() const;
    void refreshImportListFromSelection();
    void applyImportList();
    void saveImportListToFile();
    void filterTable(QTableWidget* table, const QString& text) const;
    QVector<WorldCommodityDefinition> commodityDefinitionsFromTable(QString* error = nullptr) const;
    void resetCommodityTable();

    QLineEdit* m_sourcePath = nullptr;
    QLineEdit* m_outputPath = nullptr;
    QLineEdit* m_worldId = nullptr;
    QLineEdit* m_contentVersion = nullptr;
    QSpinBox* m_airportLimit = nullptr;

    QPushButton* m_previewButton = nullptr;
    QPushButton* m_createButton = nullptr;
    QLabel* m_sourceStatus = nullptr;
    QLabel* m_buildStatus = nullptr;
    QLabel* m_previewSummary = nullptr;
    QLabel* m_airportSelectionStatus = nullptr;
    QTableView* m_previewTable = nullptr;
    QStandardItemModel* m_airportModel = nullptr;
    QSortFilterProxyModel* m_airportProxy = nullptr;
    QPlainTextEdit* m_importListEdit = nullptr;
    QLabel* m_importListStatus = nullptr;
    QTableWidget* m_commodityTable = nullptr;
    QLineEdit* m_airportFilter = nullptr;
    QLineEdit* m_identFilter = nullptr;
    QLineEdit* m_icaoFilter = nullptr;
    QLineEdit* m_cityFilter = nullptr;
    QComboBox* m_countryFilter = nullptr;
    QSpinBox* m_minRunways = nullptr;
    QSpinBox* m_minLongestRunway = nullptr;
    QSpinBox* m_minApproaches = nullptr;
    QSpinBox* m_airportPageSize = nullptr;
    QCheckBox* m_onlySelectedAirports = nullptr;
    QLineEdit* m_commodityFilter = nullptr;
    QPlainTextEdit* m_log = nullptr;
    QTabWidget* m_tabs = nullptr;
    QPushButton* m_previousAirportPage = nullptr;
    QPushButton* m_nextAirportPage = nullptr;
    QLabel* m_airportPageStatus = nullptr;

    QSet<int> m_selectedAirportIds;
    QHash<int, QString> m_airportIdentById;
    bool m_sourceReady = false;
    int m_airportPage = 0;
    int m_totalAirportCount = 0;
    int m_sortColumn = 1;
    bool m_sortDescending = false;

    WorldBuilderService m_builder;
};
