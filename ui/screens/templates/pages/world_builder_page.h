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
class QDoubleSpinBox;
class QTableView;
class QTableWidget;
class QStandardItemModel;
class QSortFilterProxyModel;
class QTabWidget;
class QScrollArea;
class QSplitter;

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
    QWidget* makeWorldProfilesTab();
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
    void loadWorldProfilePage(int page);
    void searchWorldProfiles();
    void clearWorldProfileFilters();
    void refreshWorldProfilePage();
    void sortWorldProfiles(int column, bool descending);
    void showWorldProfile(int row);
    bool saveCurrentWorldProfile();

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
    QLineEdit* m_profileWorldPath = nullptr;
    QLineEdit* m_profileSearch = nullptr;
    QComboBox* m_profileRoleFilter = nullptr;
    QComboBox* m_profileClassFilter = nullptr;
    QSpinBox* m_profileMinFit = nullptr;
    QSpinBox* m_profilePageSize = nullptr;
    QTableWidget* m_profileTable = nullptr;
    QLabel* m_profilePageStatus = nullptr;
    QLabel* m_profileStatus = nullptr;
    QLabel* m_profileDetailTitle = nullptr;
    QLabel* m_profileSourceSummary = nullptr;
    QComboBox* m_profileRoleEditor = nullptr;
    QComboBox* m_profileClassEditor = nullptr;
    QCheckBox* m_profileHardRunwayEditor = nullptr;
    QCheckBox* m_profileInstrumentEditor = nullptr;
    QCheckBox* m_profilePrecisionEditor = nullptr;
    QCheckBox* m_profileVerticalGuidanceEditor = nullptr;
    QDoubleSpinBox* m_profileMarketEditor = nullptr;
    QDoubleSpinBox* m_profileCargoEditor = nullptr;
    QDoubleSpinBox* m_profileInfrastructureEditor = nullptr;
    QDoubleSpinBox* m_profileInstrumentScoreEditor = nullptr;
    QDoubleSpinBox* m_profileAccessEditor = nullptr;
    QDoubleSpinBox* m_profileRemoteEditor = nullptr;
    QDoubleSpinBox* m_profileLogisticsEditor = nullptr;
    QDoubleSpinBox* m_profileFlightEditor = nullptr;
    QDoubleSpinBox* m_profileDistinctivenessEditor = nullptr;
    QDoubleSpinBox* m_profileCompletenessEditor = nullptr;
    QSpinBox* m_profileFitEditor = nullptr;
    QPushButton* m_profileSaveButton = nullptr;
    QPushButton* m_previousProfilePage = nullptr;
    QPushButton* m_nextProfilePage = nullptr;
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
    QVector<WorldAirportProfile> m_profileRows;
    WorldAirportProfile m_currentWorldProfile;
    bool m_hasCurrentWorldProfile = false;
    int m_profilePage = 0;
    int m_totalProfileCount = 0;
    int m_profileSortColumn = 1;
    bool m_profileSortDescending = false;

    WorldBuilderService m_builder;
};
