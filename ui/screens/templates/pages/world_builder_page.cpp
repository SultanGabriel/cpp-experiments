#include "world_builder_page.h"

#include "../template_helpers.h"

#include <QAbstractItemView>
#include <QCheckBox>
#include <QComboBox>
#include <QCompleter>
#include <QCoreApplication>
#include <QDir>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFile>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QHash>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QList>
#include <QPair>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QMessageBox>
#include <QSignalBlocker>
#include <QSortFilterProxyModel>
#include <QSpinBox>
#include <QScrollArea>
#include <QStandardItemModel>
#include <QSplitter>
#include <QTabWidget>
#include <QTableView>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTextStream>
#include <QVBoxLayout>

#include <QSet>
#include <QStringList>

#include <algorithm>

namespace {

enum AirportColumn {
    IncludeColumn = 0,
    IdentColumn,
    IcaoColumn,
    IataColumn,
    AirportNameColumn,
    CityColumn,
    CountryColumn,
    RegionColumn,
    AltitudeColumn,
    RunwaysColumn,
    HardRunwaysColumn,
    SoftRunwaysColumn,
    WaterRunwaysColumn,
    LongestRunwayColumn,
    SurfaceColumn,
    ApproachesColumn,
    GatesColumn,
    RampsColumn,
    CargoColumn,
    HelipadsColumn,
    JetwaysColumn,
    RatingColumn,
    FuelColumn,
    LatitudeColumn,
    LongitudeColumn,
    MilitaryColumn,
    AddonColumn,
    TowerColumn,
    AirportColumnCount
};

enum WorldProfileColumn {
    ProfileAirportColumn = 0,
    ProfileIdentColumn,
    ProfileLocationColumn,
    ProfileRoleColumn,
    ProfileClassColumn,
    ProfileFitColumn,
    ProfileCargoColumn,
    ProfileRunwaysColumn,
    ProfileApproachesColumn,
    ProfileSurfaceColumn,
    WorldProfileColumnCount
};

QStringList worldProfileHeaders()
{
    return {"Airport", "Ident", "City / region", "Role", "Class", "Game fit",
            "Cargo", "Runways", "Approaches", "Longest surface"};
}

QString readableProfileToken(QString value)
{
    value.replace('_', ' ');
    if (!value.isEmpty()) {
        value[0] = value[0].toUpper();
    }
    return value;
}

QString profileBandForScore(int score)
{
    if (score >= 90) {
        return QStringLiteral("major_logistics_hub");
    }
    if (score >= 75) {
        return QStringLiteral("strong_game_location");
    }
    if (score >= 55) {
        return QStringLiteral("viable_regional_location");
    }
    if (score >= 30) {
        return QStringLiteral("specialist_or_remote_location");
    }
    return QStringLiteral("low_priority_flavour_location");
}

QString worldProfileSortKeyForColumn(int column)
{
    switch (column) {
    case ProfileRoleColumn: return QStringLiteral("role");
    case ProfileClassColumn: return QStringLiteral("class");
    case ProfileFitColumn: return QStringLiteral("fit");
    case ProfileCargoColumn: return QStringLiteral("cargo");
    case ProfileRunwaysColumn: return QStringLiteral("runways");
    case ProfileApproachesColumn: return QStringLiteral("approaches");
    default: return QStringLiteral("ident");
    }
}

QStringList airportHeaders()
{
    return {
        "Include", "Ident", "ICAO", "IATA", "Airport", "City", "Country name", "ICAO region",
        "Altitude ft", "Runways", "Hard", "Soft", "Water", "Longest ft", "Surface",
        "Approaches", "Gates", "Ramps", "Cargo", "Helipads", "Jetways", "Rating",
        "Fuel", "Latitude", "Longitude", "Military", "Add-on", "Tower"
    };
}

QString surfaceDescription(const QString& rawSurface)
{
    const QString code = rawSurface.trimmed().toUpper();
    static const QHash<QString, QString> descriptions = {
        {"A", "Asphalt"},
        {"B", "Bituminous"},
        {"C", "Concrete"},
        {"D", "Dirt"},
        {"G", "Grass"},
        {"GR", "Gravel"},
        {"W", "Water"},
        {"S", "Snow"},
        {"SN", "Snow"},
        {"M", "Mud"},
        {"CR", "Coral"},
        {"OT", "Other"},
        {"UNKNOWN", "Unknown"}
    };
    if (code.isEmpty()) {
        return QStringLiteral("Unknown");
    }
    return QStringLiteral("%1 — %2")
        .arg(code, descriptions.value(code, QStringLiteral("Source-specific / unknown")));
}

QString surfaceLegendText()
{
    return QStringLiteral(
        "Little Navmap surface codes:\n\n"
        "A  Asphalt\n"
        "B  Bituminous\n"
        "C  Concrete\n"
        "D  Dirt\n"
        "G  Grass\n"
        "GR Gravel\n"
        "W  Water\n"
        "S / SN  Snow\n"
        "M  Mud\n"
        "CR Coral\n"
        "OT / UNKNOWN  Other or unknown\n\n"
        "The raw source code is preserved. Unrecognized values remain visible instead of being silently reclassified.");
}

QString airportSortKeyForColumn(int column)
{
    switch (column) {
    case IdentColumn: return QStringLiteral("ident");
    case IcaoColumn: return QStringLiteral("icao");
    case IataColumn: return QStringLiteral("iata");
    case AirportNameColumn: return QStringLiteral("name");
    case CityColumn: return QStringLiteral("city");
    case CountryColumn: return QStringLiteral("country");
    case RegionColumn: return QStringLiteral("region");
    case AltitudeColumn: return QStringLiteral("altitude");
    case RunwaysColumn: return QStringLiteral("runways");
    case HardRunwaysColumn: return QStringLiteral("hard_runways");
    case SoftRunwaysColumn: return QStringLiteral("soft_runways");
    case WaterRunwaysColumn: return QStringLiteral("water_runways");
    case LongestRunwayColumn: return QStringLiteral("longest_runway");
    case SurfaceColumn: return QStringLiteral("surface");
    case ApproachesColumn: return QStringLiteral("approaches");
    case GatesColumn: return QStringLiteral("gates");
    case RampsColumn: return QStringLiteral("ramps");
    case CargoColumn: return QStringLiteral("cargo");
    case HelipadsColumn: return QStringLiteral("helipads");
    case JetwaysColumn: return QStringLiteral("jetways");
    case RatingColumn: return QStringLiteral("rating");
    case FuelColumn: return QStringLiteral("fuel");
    case LatitudeColumn: return QStringLiteral("latitude");
    case LongitudeColumn: return QStringLiteral("longitude");
    case MilitaryColumn: return QStringLiteral("military");
    case AddonColumn: return QStringLiteral("addon");
    case TowerColumn: return QStringLiteral("tower");
    case IncludeColumn: return QStringLiteral("id");
    default: return QStringLiteral("ident");
    }
}

QString resolvedLnmPath(const QString& configuredPath)
{
    const QFileInfo configured(configuredPath);
    const QString fileName = configured.fileName().isEmpty()
        ? QStringLiteral("little_navmap_msfs24.sqlite")
        : configured.fileName();
    QStringList candidates = {configuredPath};
    const auto addSearchParents = [&candidates, &fileName](QDir directory) {
        for (int level = 0; level < 5; ++level) {
            candidates.append(directory.filePath(fileName));
            candidates.append(directory.filePath(QStringLiteral("data/%1").arg(fileName)));
            if (!directory.cdUp()) {
                break;
            }
        }
    };
    addSearchParents(QDir(QCoreApplication::applicationDirPath()));
    addSearchParents(QDir(QDir::currentPath()));

    for (const QString& candidate : candidates) {
        const QFileInfo info(candidate);
        if (info.exists() && info.isFile()) {
            return info.absoluteFilePath();
        }
    }

    return configuredPath;
}

class AirportFilterProxyModel final : public QSortFilterProxyModel {
public:
    explicit AirportFilterProxyModel(QObject* parent = nullptr)
        : QSortFilterProxyModel(parent)
    {
    }

    void setOnlySelected(bool value)
    {
        m_onlySelected = value;
        invalidateFilter();
    }

    void setSelectedIds(const QSet<int>& selectedIds)
    {
        m_selectedIds = selectedIds;
        invalidateFilter();
    }

protected:
    bool filterAcceptsRow(int sourceRow,
                          const QModelIndex& sourceParent) const override
    {
        const auto* model = sourceModel();
        if (!model) {
            return false;
        }

        // Text, country, runway, and approach filters are applied by the
        // SQLite query. Keeping those filters out of the view proxy means the
        // table renders exactly the page returned by the database. The proxy
        // is only needed for the local "Only selected" view.
        if (!m_onlySelected) {
            return true;
        }

        const int airportId = model->index(sourceRow, IncludeColumn, sourceParent)
                                  .data(Qt::UserRole)
                                  .toInt();
        return m_selectedIds.contains(airportId);
    }

    bool lessThan(const QModelIndex& left,
                  const QModelIndex& right) const override
    {
        const bool numericColumn = left.column() == AltitudeColumn
            || left.column() == RunwaysColumn
            || left.column() == HardRunwaysColumn
            || left.column() == SoftRunwaysColumn
            || left.column() == WaterRunwaysColumn
            || left.column() == LongestRunwayColumn
            || left.column() == ApproachesColumn
            || left.column() == GatesColumn
            || left.column() == RampsColumn
            || left.column() == CargoColumn
            || left.column() == HelipadsColumn
            || left.column() == JetwaysColumn
            || left.column() == RatingColumn
            || left.column() == LatitudeColumn
            || left.column() == LongitudeColumn;
        if (numericColumn) {
            return left.data(Qt::EditRole).toDouble()
                   < right.data(Qt::EditRole).toDouble();
        }

        return left.data(Qt::DisplayRole).toString().localeAwareCompare(
                   right.data(Qt::DisplayRole).toString()) < 0;
    }

private:
    bool m_onlySelected = false;
    QSet<int> m_selectedIds;
};

QStandardItem* airportNumberItem(int value)
{
    auto* item = new QStandardItem(QString::number(value));
    item->setData(value, Qt::EditRole);
    item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
    return item;
}

QStandardItem* airportTextItem(const QString& value)
{
    auto* item = new QStandardItem(value);
    item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
    return item;
}

} // namespace

QWidget* WorldBuilderPage::makeSetupTab()
{
    auto* tab = new QWidget(this);
    auto* workspace = new QHBoxLayout(tab);
    workspace->setContentsMargins(0, 0, 0, 0);
    workspace->setSpacing(14);

    auto* settingsPanel = TemplateHelpers::makePanel(tab);
    settingsPanel->setMinimumWidth(330);
    settingsPanel->setMaximumWidth(410);
    auto* settings = new QVBoxLayout(settingsPanel);
    settings->setContentsMargins(20, 20, 20, 20);
    settings->setSpacing(12);

    auto* settingsTitle = new QLabel("Build configuration", settingsPanel);
    settingsTitle->setObjectName("sectionTitle");
    auto* settingsDescription = new QLabel(
        "The source is read-only. The builder creates a new world file and refuses to overwrite an existing output.",
        settingsPanel);
    settingsDescription->setObjectName("mutedText");
    settingsDescription->setWordWrap(true);
    settings->addWidget(settingsTitle);
    settings->addWidget(settingsDescription);

    auto* form = new QFormLayout();
    form->setHorizontalSpacing(12);
    form->setVerticalSpacing(10);

    auto* sourceRow = new QWidget(settingsPanel);
    auto* sourceLayout = new QHBoxLayout(sourceRow);
    sourceLayout->setContentsMargins(0, 0, 0, 0);
    sourceLayout->setSpacing(6);
    m_sourcePath = new QLineEdit(
        resolvedLnmPath(QStringLiteral("little_navmap_msfs24.sqlite")), sourceRow);
    auto* sourceBrowse = new QPushButton("...", sourceRow);
    sourceBrowse->setObjectName("secondaryButton");
    sourceBrowse->setToolTip("Choose a Little Navmap SQLite database");
    sourceLayout->addWidget(m_sourcePath, 1);
    sourceLayout->addWidget(sourceBrowse);

    auto* outputRow = new QWidget(settingsPanel);
    auto* outputLayout = new QHBoxLayout(outputRow);
    outputLayout->setContentsMargins(0, 0, 0, 0);
    outputLayout->setSpacing(6);
    m_outputPath = new QLineEdit("world.db", outputRow);
    auto* outputBrowse = new QPushButton("...", outputRow);
    outputBrowse->setObjectName("secondaryButton");
    outputBrowse->setToolTip("Choose where to create the world database");
    outputLayout->addWidget(m_outputPath, 1);
    outputLayout->addWidget(outputBrowse);

    m_worldId = new QLineEdit("msfs24-world", settingsPanel);
    m_contentVersion = new QLineEdit("0.1.0", settingsPanel);
    m_airportLimit = new QSpinBox(settingsPanel);
    m_airportLimit->setRange(1, 500000);
    m_airportLimit->setValue(500000);
    m_airportLimit->setSuffix(" query limit");

    form->addRow("LNM source", sourceRow);
    form->addRow("Output world", outputRow);
    form->addRow("World ID", m_worldId);
    form->addRow("Content version", m_contentVersion);
    form->addRow("Query limit", m_airportLimit);
    settings->addLayout(form);

    m_previewButton = new QPushButton("Load airports from LNM", settingsPanel);
    m_previewButton->setObjectName("secondaryButton");
    m_createButton = new QPushButton("Generate world file...", settingsPanel);
    m_createButton->setObjectName("primaryButton");
    m_createButton->setEnabled(false);
    m_sourceStatus = new QLabel(settingsPanel);
    m_sourceStatus->setObjectName("wizardStatus");
    m_sourceStatus->setWordWrap(true);
    m_buildStatus = new QLabel(settingsPanel);
    m_buildStatus->setObjectName("wizardStatus");
    m_buildStatus->setWordWrap(true);

    settings->addWidget(m_previewButton);
    settings->addWidget(m_createButton);
    settings->addWidget(m_sourceStatus);
    settings->addWidget(m_buildStatus);

    auto* separationNote = new QLabel(
        "SEPARATION\n\nThis is an authoring/import workflow. Gameplay will later open world.db read-only and write only to a save database.",
        settingsPanel);
    separationNote->setObjectName("wizardNote");
    separationNote->setWordWrap(true);
    settings->addWidget(separationNote);
    settings->addStretch();

    auto* summaryPanel = TemplateHelpers::makePanel(tab);
    auto* summaryLayout = new QVBoxLayout(summaryPanel);
    summaryLayout->setContentsMargins(20, 20, 20, 20);
    summaryLayout->setSpacing(10);

    auto* summaryTitle = new QLabel("Authoring pipeline", summaryPanel);
    summaryTitle->setObjectName("sectionTitle");
    m_previewSummary = new QLabel(
        "1. Load LNM through SQLite\n2. Review airports and definitions in the tabs\n3. Generate a new canonical world.db",
        summaryPanel);
    m_previewSummary->setObjectName("wizardPreviewText");
    m_previewSummary->setWordWrap(true);

    auto* logTitle = new QLabel("Build log", summaryPanel);
    logTitle->setObjectName("sectionTitle");
    m_log = new QPlainTextEdit(summaryPanel);
    m_log->setObjectName("worldBuilderLog");
    m_log->setReadOnly(true);

    summaryLayout->addWidget(summaryTitle);
    summaryLayout->addWidget(m_previewSummary);
    summaryLayout->addSpacing(12);
    summaryLayout->addWidget(logTitle);
    summaryLayout->addWidget(m_log, 1);

    workspace->addWidget(settingsPanel);
    workspace->addWidget(summaryPanel, 1);

    connect(sourceBrowse, &QPushButton::clicked,
            this, [this]() {
                const QString path = QFileDialog::getOpenFileName(
                    this,
                    "Choose Little Navmap database",
                    m_sourcePath->text(),
                    "SQLite databases (*.sqlite *.db);;All files (*.*)");
                if (!path.isEmpty()) {
                    m_sourcePath->setText(path);
                    previewSource();
                }
            });

    connect(outputBrowse, &QPushButton::clicked,
            this, [this]() {
                const QString path = QFileDialog::getSaveFileName(
                    this,
                    "Create world database",
                    m_outputPath->text(),
                    "SQLite databases (*.db);;All files (*.*)");
                if (!path.isEmpty()) {
                    m_outputPath->setText(path);
                }
            });

    connect(m_previewButton, &QPushButton::clicked,
            this, &WorldBuilderPage::previewSource);
    connect(m_createButton, &QPushButton::clicked,
            this, &WorldBuilderPage::createWorld);

    return tab;
}

QWidget* WorldBuilderPage::makeAirportsTab()
{
    auto* tab = new QWidget(this);
    auto* layout = new QVBoxLayout(tab);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    auto* titleRow = new QHBoxLayout();
    auto* title = new QLabel("Airports to import", tab);
    title->setObjectName("sectionTitle");
    m_airportSelectionStatus = new QLabel(tab);
    m_airportSelectionStatus->setObjectName("wizardStatus");
    titleRow->addWidget(title);
    titleRow->addStretch();
    titleRow->addWidget(m_airportSelectionStatus);

    auto* filtersPanel = TemplateHelpers::makePanel(tab);
    auto* filters = new QGridLayout(filtersPanel);
    filters->setContentsMargins(14, 12, 14, 12);
    filters->setHorizontalSpacing(10);
    filters->setVerticalSpacing(8);

    m_airportFilter = new QLineEdit(filtersPanel);
    m_airportFilter->setPlaceholderText("Search ident, airport, city, or country...");
    m_identFilter = new QLineEdit(filtersPanel);
    m_identFilter->setPlaceholderText("Ident contains...");
    m_icaoFilter = new QLineEdit(filtersPanel);
    m_icaoFilter->setPlaceholderText("ICAO contains...");
    m_cityFilter = new QLineEdit(filtersPanel);
    m_cityFilter->setPlaceholderText("City contains...");
    m_countryFilter = new QComboBox(filtersPanel);
    m_countryFilter->setEditable(true);
    m_countryFilter->setInsertPolicy(QComboBox::NoInsert);
    m_countryFilter->setDuplicatesEnabled(false);
    m_countryFilter->setPlaceholderText("Type country or ICAO region...");
    m_countryFilter->setToolTip(
        "Values come directly from Little Navmap. This database uses ICAO region codes when country names are unavailable.");
    m_countryFilter->lineEdit()->setClearButtonEnabled(true);
    if (auto* completer = m_countryFilter->completer()) {
        completer->setCaseSensitivity(Qt::CaseInsensitive);
        completer->setFilterMode(Qt::MatchContains);
        completer->setCompletionMode(QCompleter::PopupCompletion);
    }
    m_countryFilter->addItem("All countries / regions");
    m_minRunways = new QSpinBox(filtersPanel);
    m_minRunways->setRange(0, 20);
    m_minRunways->setSuffix(" runways min");
    m_minLongestRunway = new QSpinBox(filtersPanel);
    m_minLongestRunway->setRange(0, 20000);
    m_minLongestRunway->setSingleStep(500);
    m_minLongestRunway->setSuffix(" ft runway min");
    m_minApproaches = new QSpinBox(filtersPanel);
    m_minApproaches->setRange(0, 100);
    m_minApproaches->setSuffix(" approaches min");
    m_airportPageSize = new QSpinBox(filtersPanel);
    m_airportPageSize->setRange(25, 1000);
    m_airportPageSize->setSingleStep(25);
    m_airportPageSize->setValue(250);
    m_airportPageSize->setSuffix(" rows / page");
    m_onlySelectedAirports = new QCheckBox("Only selected", filtersPanel);
    m_onlySelectedAirports->setChecked(false);
    auto* searchFilters = new QPushButton("Search", filtersPanel);
    searchFilters->setObjectName("primaryButton");
    auto* clearFilters = new QPushButton("Clear filters", filtersPanel);
    clearFilters->setObjectName("secondaryButton");
    auto* refreshFilters = new QPushButton("Refresh", filtersPanel);
    refreshFilters->setObjectName("secondaryButton");
    auto* surfaceInfo = new QPushButton("Surface codes", filtersPanel);
    surfaceInfo->setObjectName("secondaryButton");

    filters->addWidget(new QLabel("Search", filtersPanel), 0, 0);
    filters->addWidget(m_airportFilter, 0, 1, 1, 3);
    filters->addWidget(m_onlySelectedAirports, 0, 4);
    filters->addWidget(new QLabel("Ident", filtersPanel), 1, 0);
    filters->addWidget(m_identFilter, 1, 1);
    filters->addWidget(new QLabel("ICAO", filtersPanel), 1, 2);
    filters->addWidget(m_icaoFilter, 1, 3);
    filters->addWidget(new QLabel("City", filtersPanel), 1, 4);
    filters->addWidget(m_cityFilter, 1, 5);
    filters->addWidget(new QLabel("Country / region", filtersPanel), 2, 0);
    filters->addWidget(m_countryFilter, 2, 1);
    filters->addWidget(m_minRunways, 2, 2);
    filters->addWidget(m_minLongestRunway, 2, 3);
    filters->addWidget(m_minApproaches, 2, 4);
    filters->addWidget(new QLabel("Page size", filtersPanel), 3, 0);
    filters->addWidget(m_airportPageSize, 3, 1);
    auto* filterActions = new QHBoxLayout();
    filterActions->setContentsMargins(0, 0, 0, 0);
    filterActions->setSpacing(6);
    filterActions->addWidget(searchFilters);
    filterActions->addWidget(clearFilters);
    filterActions->addWidget(refreshFilters);
    filterActions->addWidget(surfaceInfo);
    filters->addLayout(filterActions, 4, 0, 1, 6);

    auto* actions = new QHBoxLayout();
    auto* selectVisible = new QPushButton("Select visible", tab);
    selectVisible->setObjectName("secondaryButton");
    auto* clearVisible = new QPushButton("Clear visible", tab);
    clearVisible->setObjectName("secondaryButton");
    auto* selectAll = new QPushButton("Select page", tab);
    selectAll->setObjectName("secondaryButton");
    auto* clearAll = new QPushButton("Clear selection", tab);
    clearAll->setObjectName("secondaryButton");
    auto* hint = new QLabel(
        "Set filters, then click Search. Refresh repeats the current query; checked airports are written to world.db.",
        tab);
    hint->setObjectName("mutedText");
    hint->setWordWrap(true);
    actions->addWidget(selectVisible);
    actions->addWidget(clearVisible);
    actions->addWidget(selectAll);
    actions->addWidget(clearAll);
    actions->addSpacing(8);
    actions->addWidget(hint, 1);

    m_previousAirportPage = new QPushButton("‹ Previous", tab);
    m_previousAirportPage->setObjectName("secondaryButton");
    m_nextAirportPage = new QPushButton("Next ›", tab);
    m_nextAirportPage->setObjectName("secondaryButton");
    m_airportPageStatus = new QLabel("Page 0 / 0", tab);
    m_airportPageStatus->setObjectName("wizardStatus");
    actions->addWidget(m_previousAirportPage);
    actions->addWidget(m_airportPageStatus);
    actions->addWidget(m_nextAirportPage);

    m_airportModel = new QStandardItemModel(this);
    m_airportModel->setHorizontalHeaderLabels(airportHeaders());
    m_airportProxy = new AirportFilterProxyModel(this);
    m_airportProxy->setSourceModel(m_airportModel);
    m_airportProxy->setDynamicSortFilter(true);

    m_previewTable = new QTableView(tab);
    m_previewTable->setObjectName("exampleTable");
    m_previewTable->setModel(m_airportProxy);
    m_previewTable->setSortingEnabled(false);
    m_previewTable->horizontalHeader()->setSectionsClickable(true);
    m_previewTable->horizontalHeader()->setSortIndicatorShown(true);
    m_previewTable->horizontalHeader()->setSortIndicator(
        m_sortColumn, m_sortDescending ? Qt::DescendingOrder : Qt::AscendingOrder);
    m_previewTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_previewTable->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_previewTable->setEditTriggers(QAbstractItemView::AllEditTriggers);
    m_previewTable->verticalHeader()->setVisible(false);
    m_previewTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_previewTable->horizontalHeader()->setSectionResizeMode(AirportNameColumn, QHeaderView::Stretch);
    m_previewTable->horizontalHeader()->setSectionResizeMode(CityColumn, QHeaderView::Stretch);
    m_previewTable->setColumnWidth(0, 65);

    layout->addLayout(titleRow);
    layout->addWidget(filtersPanel);
    layout->addLayout(actions);
    layout->addWidget(m_previewTable, 1);

    connect(searchFilters, &QPushButton::clicked,
            this, &WorldBuilderPage::searchAirports);
    connect(clearFilters, &QPushButton::clicked,
            this, &WorldBuilderPage::clearAirportFilters);
    connect(refreshFilters, &QPushButton::clicked,
            this, &WorldBuilderPage::refreshAirportPage);
    connect(surfaceInfo, &QPushButton::clicked,
            this, [this]() {
                QMessageBox::information(this, "Runway surface codes", surfaceLegendText());
            });
    connect(m_previewTable->horizontalHeader(), &QHeaderView::sectionClicked,
        this, [this](int column) {
                const bool descending = column == m_sortColumn
                    ? !m_sortDescending
                    : false;
                sortAirports(column, descending);
            });
    connect(selectVisible, &QPushButton::clicked,
            this, [this]() { setVisibleAirportSelection(Qt::Checked); });
    connect(clearVisible, &QPushButton::clicked,
            this, [this]() { setVisibleAirportSelection(Qt::Unchecked); });
    connect(selectAll, &QPushButton::clicked,
            this, [this]() {
                setVisibleAirportSelection(Qt::Checked);
            });
    connect(clearAll, &QPushButton::clicked,
            this, [this]() {
                m_selectedAirportIds.clear();
                const QSignalBlocker blocker(m_airportModel);
                for (int row = 0; row < m_airportModel->rowCount(); ++row) {
                    m_airportModel->item(row, IncludeColumn)->setCheckState(Qt::Unchecked);
                }
                if (m_onlySelectedAirports->isChecked()) {
                    searchAirports();
                } else {
                    applyAirportFilters();
                }
            });
    connect(m_airportModel, &QStandardItemModel::itemChanged,
            this, [this](QStandardItem* item) {
                if (item && item->column() == 0) {
                    const int airportId = item->data(Qt::UserRole).toInt();
                    if (item->checkState() == Qt::Checked) {
                        m_selectedAirportIds.insert(airportId);
                    } else {
                        m_selectedAirportIds.remove(airportId);
                    }
                    applyAirportFilters();
                }
            });
    connect(m_previousAirportPage, &QPushButton::clicked,
            this, [this]() { loadAirportPage(m_airportPage - 1); });
    connect(m_nextAirportPage, &QPushButton::clicked,
            this, [this]() { loadAirportPage(m_airportPage + 1); });
    return tab;
}

QWidget* WorldBuilderPage::makeCommoditiesTab()
{
    auto* tab = new QWidget(this);
    auto* layout = new QVBoxLayout(tab);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    auto* toolbar = new QHBoxLayout();
    auto* title = new QLabel("Game commodities", tab);
    title->setObjectName("sectionTitle");
    m_commodityFilter = new QLineEdit(tab);
    m_commodityFilter->setPlaceholderText("Filter commodities...");
    auto* addButton = new QPushButton("Add", tab);
    addButton->setObjectName("secondaryButton");
    auto* removeButton = new QPushButton("Remove", tab);
    removeButton->setObjectName("secondaryButton");
    auto* resetButton = new QPushButton("Reset defaults", tab);
    resetButton->setObjectName("secondaryButton");

    toolbar->addWidget(title);
    toolbar->addStretch();
    toolbar->addWidget(m_commodityFilter, 1);
    toolbar->addWidget(addButton);
    toolbar->addWidget(removeButton);
    toolbar->addWidget(resetButton);

    m_commodityTable = new QTableWidget(tab);
    m_commodityTable->setObjectName("exampleTable");
    m_commodityTable->setColumnCount(5);
    m_commodityTable->setHorizontalHeaderLabels({"ID", "Name", "Base price", "Volatility", "Target stock"});
    m_commodityTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_commodityTable->verticalHeader()->setVisible(false);
    m_commodityTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_commodityTable->setEditTriggers(QAbstractItemView::DoubleClicked |
                                      QAbstractItemView::EditKeyPressed |
                                      QAbstractItemView::SelectedClicked);

    auto* hint = new QLabel(
        "These definitions are game-owned, not imported from LNM. Changes remain in this authoring session and are included when world.db is created.",
        tab);
    hint->setObjectName("mutedText");
    hint->setWordWrap(true);

    layout->addLayout(toolbar);
    layout->addWidget(m_commodityTable, 1);
    layout->addWidget(hint);

    connect(addButton, &QPushButton::clicked,
            this, [this]() {
                const int row = m_commodityTable->rowCount();
                m_commodityTable->insertRow(row);
                m_commodityTable->setItem(row, 0, new QTableWidgetItem("new_commodity"));
                m_commodityTable->setItem(row, 1, new QTableWidgetItem("New Commodity"));
                m_commodityTable->setItem(row, 2, new QTableWidgetItem("10.00"));
                m_commodityTable->setItem(row, 3, new QTableWidgetItem("0.20"));
                m_commodityTable->setItem(row, 4, new QTableWidgetItem("1000"));
                m_commodityTable->selectRow(row);
            });
    connect(removeButton, &QPushButton::clicked,
            this, [this]() {
                const int row = m_commodityTable->currentRow();
                if (row >= 0) {
                    m_commodityTable->removeRow(row);
                }
            });
    connect(resetButton, &QPushButton::clicked,
            this, &WorldBuilderPage::resetCommodityTable);

    return tab;
}

QWidget* WorldBuilderPage::makeImportListTab()
{
    auto* tab = new QWidget(this);
    auto* layout = new QVBoxLayout(tab);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    auto* panel = TemplateHelpers::makePanel(tab);
    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setContentsMargins(22, 22, 22, 22);
    panelLayout->setSpacing(10);

    auto* title = new QLabel("Airport import list", panel);
    title->setObjectName("sectionTitle");
    auto* description = new QLabel(
        "Keep a portable list of airport IDENT codes for authoring and repeatable imports. "
        "Paste values separated by commas; whitespace is trimmed and duplicate identifiers are removed.",
        panel);
    description->setObjectName("mutedText");
    description->setWordWrap(true);

    auto* actions = new QHBoxLayout();
    actions->setContentsMargins(0, 0, 0, 0);
    actions->setSpacing(6);
    auto* fromSelection = new QPushButton("From selection", panel);
    fromSelection->setObjectName("secondaryButton");
    auto* applyList = new QPushButton("Apply list to selection", panel);
    applyList->setObjectName("primaryButton");
    auto* saveList = new QPushButton("Save to file...", panel);
    saveList->setObjectName("secondaryButton");
    auto* clearList = new QPushButton("Clear text", panel);
    clearList->setObjectName("secondaryButton");
    actions->addWidget(fromSelection);
    actions->addWidget(applyList);
    actions->addWidget(saveList);
    actions->addWidget(clearList);
    actions->addStretch();

    m_importListEdit = new QPlainTextEdit(panel);
    m_importListEdit->setObjectName("worldBuilderImportList");
    m_importListEdit->setPlaceholderText("EDDF, KJFK, EGLL, ...");
    m_importListEdit->setLineWrapMode(QPlainTextEdit::WidgetWidth);
    m_importListEdit->setMinimumHeight(180);

    m_importListStatus = new QLabel(
        "No import list loaded. Use From selection or paste a comma-separated list.", panel);
    m_importListStatus->setObjectName("wizardStatus");
    m_importListStatus->setWordWrap(true);

    auto* hint = new QLabel(
        "Examples accepted: EDDF,KJFK · EDDF, KJFK · EDDF ,  KJFK. "
        "Applying a list replaces the current airport selection with all matching open airports.",
        panel);
    hint->setObjectName("mutedText");
    hint->setWordWrap(true);

    panelLayout->addWidget(title);
    panelLayout->addWidget(description);
    panelLayout->addLayout(actions);
    panelLayout->addWidget(m_importListEdit, 1);
    panelLayout->addWidget(m_importListStatus);
    panelLayout->addWidget(hint);
    layout->addWidget(panel, 1);

    connect(fromSelection, &QPushButton::clicked,
            this, &WorldBuilderPage::refreshImportListFromSelection);
    connect(applyList, &QPushButton::clicked,
            this, &WorldBuilderPage::applyImportList);
    connect(saveList, &QPushButton::clicked,
            this, &WorldBuilderPage::saveImportListToFile);
    connect(clearList, &QPushButton::clicked,
            this, [this]() {
                m_importListEdit->clear();
                m_importListStatus->setText("Import list text cleared. The airport selection was not changed.");
            });

    return tab;
}

QWidget* WorldBuilderPage::makeMarketProfilesTab()
{
    auto* tab = new QWidget(this);
    auto* layout = new QVBoxLayout(tab);
    layout->setContentsMargins(0, 0, 0, 0);

    auto* panel = TemplateHelpers::makePanel(tab);
    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setContentsMargins(22, 22, 22, 22);
    panelLayout->setSpacing(10);

    auto* title = new QLabel("Generated market profiles", panel);
    title->setObjectName("sectionTitle");
    auto* text = new QLabel(
        "Market profiles are derived during world creation from airport characteristics, deterministic profile seeds, and the commodity definitions.\n\n"
        "This tab is intentionally a preview surface for future per-region tuning, bulk editing, and profile templates. The first builder pass generates them from stable rules.",
        panel);
    text->setObjectName("wizardPreviewText");
    text->setWordWrap(true);
    panelLayout->addWidget(title);
    panelLayout->addWidget(text);
    panelLayout->addStretch();
    layout->addWidget(panel, 1);
    return tab;
}

QWidget* WorldBuilderPage::makeRecipesTab()
{
    auto* tab = new QWidget(this);
    auto* layout = new QVBoxLayout(tab);
    layout->setContentsMargins(0, 0, 0, 0);

    auto* panel = TemplateHelpers::makePanel(tab);
    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setContentsMargins(22, 22, 22, 22);

    auto* title = new QLabel("Recipes and facilities", panel);
    title->setObjectName("sectionTitle");
    auto* text = new QLabel(
        "Reserved for the next authoring slice:\n\n"
        "• facility types\n"
        "• recipes and input/output definitions\n"
        "• region-specific content\n"
        "• validation and dependency previews",
        panel);
    text->setObjectName("mutedText");
    text->setWordWrap(true);
    panelLayout->addWidget(title);
    panelLayout->addWidget(text);
    panelLayout->addStretch();
    layout->addWidget(panel, 1);
    return tab;
}

QWidget* WorldBuilderPage::makeWorldProfilesTab()
{
    auto* tab = new QWidget(this);
    auto* layout = new QVBoxLayout(tab);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    auto* heading = new QHBoxLayout();
    auto* title = new QLabel("World profile inspector", tab);
    title->setObjectName("sectionTitle");
    auto* explanation = new QLabel(
        "Browse the canonical airport profiles generated in world.db. Little Navmap facts stay read-only; the fields on the right are game-facing tuning values that can be changed and saved.",
        tab);
    explanation->setObjectName("mutedText");
    explanation->setWordWrap(true);
    heading->addWidget(title);
    heading->addSpacing(12);
    heading->addWidget(explanation, 1);

    auto* sourcePanel = TemplateHelpers::makePanel(tab);
    auto* sourceLayout = new QHBoxLayout(sourcePanel);
    sourceLayout->setContentsMargins(14, 10, 14, 10);
    sourceLayout->setSpacing(8);
    sourceLayout->addWidget(new QLabel("Saved world", sourcePanel));
    m_profileWorldPath = new QLineEdit("world.db", sourcePanel);
    m_profileWorldPath->setClearButtonEnabled(true);
    m_profileWorldPath->setPlaceholderText("Path to a generated world.db");
    auto* browseWorld = new QPushButton("...", sourcePanel);
    browseWorld->setObjectName("secondaryButton");
    browseWorld->setToolTip("Choose a generated world database");
    auto* loadWorld = new QPushButton("Load world", sourcePanel);
    loadWorld->setObjectName("primaryButton");
    sourceLayout->addWidget(m_profileWorldPath, 1);
    sourceLayout->addWidget(browseWorld);
    sourceLayout->addWidget(loadWorld);

    auto* filtersPanel = TemplateHelpers::makePanel(tab);
    auto* filters = new QGridLayout(filtersPanel);
    filters->setContentsMargins(14, 10, 14, 10);
    filters->setHorizontalSpacing(10);
    filters->setVerticalSpacing(8);
    m_profileSearch = new QLineEdit(filtersPanel);
    m_profileSearch->setPlaceholderText("Search ident, airport, city, country, region, role, or class...");
    m_profileRoleFilter = new QComboBox(filtersPanel);
    m_profileRoleFilter->addItem("All roles", "");
    m_profileRoleFilter->addItem("Hub", "hub");
    m_profileRoleFilter->addItem("Cargo", "cargo");
    m_profileRoleFilter->addItem("Regional", "regional");
    m_profileRoleFilter->addItem("General aviation", "general_aviation");
    m_profileRoleFilter->addItem("Remote", "remote");
    m_profileRoleFilter->addItem("Military", "military");
    m_profileRoleFilter->addItem("Helicopter", "helicopter");
    m_profileClassFilter = new QComboBox(filtersPanel);
    m_profileClassFilter->addItem("All classes", "");
    m_profileClassFilter->addItem("Small", "small");
    m_profileClassFilter->addItem("Medium", "medium");
    m_profileClassFilter->addItem("Large", "large");
    m_profileClassFilter->addItem("Major", "major");
    m_profileMinFit = new QSpinBox(filtersPanel);
    m_profileMinFit->setRange(0, 100);
    m_profileMinFit->setSuffix(" fit min");
    m_profilePageSize = new QSpinBox(filtersPanel);
    m_profilePageSize->setRange(25, 500);
    m_profilePageSize->setSingleStep(25);
    m_profilePageSize->setValue(100);
    m_profilePageSize->setSuffix(" rows / page");
    auto* searchProfiles = new QPushButton("Search", filtersPanel);
    searchProfiles->setObjectName("primaryButton");
    auto* clearProfiles = new QPushButton("Clear filters", filtersPanel);
    clearProfiles->setObjectName("secondaryButton");
    auto* refreshProfiles = new QPushButton("Refresh", filtersPanel);
    refreshProfiles->setObjectName("secondaryButton");

    filters->addWidget(new QLabel("Search", filtersPanel), 0, 0);
    filters->addWidget(m_profileSearch, 0, 1, 1, 3);
    filters->addWidget(new QLabel("Role", filtersPanel), 0, 4);
    filters->addWidget(m_profileRoleFilter, 0, 5);
    filters->addWidget(new QLabel("Class", filtersPanel), 1, 0);
    filters->addWidget(m_profileClassFilter, 1, 1);
    filters->addWidget(m_profileMinFit, 1, 2);
    filters->addWidget(new QLabel("Page size", filtersPanel), 1, 3);
    filters->addWidget(m_profilePageSize, 1, 4);
    auto* filterActions = new QHBoxLayout();
    filterActions->setContentsMargins(0, 0, 0, 0);
    filterActions->setSpacing(6);
    filterActions->addWidget(searchProfiles);
    filterActions->addWidget(clearProfiles);
    filterActions->addWidget(refreshProfiles);
    filters->addLayout(filterActions, 1, 5);

    auto* splitter = new QSplitter(Qt::Horizontal, tab);
    splitter->setChildrenCollapsible(false);

    auto* tablePanel = TemplateHelpers::makePanel(splitter);
    auto* tableLayout = new QVBoxLayout(tablePanel);
    tableLayout->setContentsMargins(12, 12, 12, 12);
    tableLayout->setSpacing(8);
    m_profileTable = new QTableWidget(tablePanel);
    m_profileTable->setObjectName("exampleTable");
    m_profileTable->setColumnCount(WorldProfileColumnCount);
    m_profileTable->setHorizontalHeaderLabels(worldProfileHeaders());
    m_profileTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_profileTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_profileTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_profileTable->setAlternatingRowColors(true);
    m_profileTable->verticalHeader()->setVisible(false);
    m_profileTable->horizontalHeader()->setSectionsClickable(true);
    m_profileTable->horizontalHeader()->setSortIndicatorShown(true);
    m_profileTable->horizontalHeader()->setSortIndicator(
        m_profileSortColumn,
        m_profileSortDescending ? Qt::DescendingOrder : Qt::AscendingOrder);
    m_profileTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_profileTable->horizontalHeader()->setSectionResizeMode(ProfileAirportColumn, QHeaderView::Stretch);
    m_profileTable->horizontalHeader()->setSectionResizeMode(ProfileLocationColumn, QHeaderView::Stretch);
    m_profilePageStatus = new QLabel("No world loaded", tablePanel);
    m_profilePageStatus->setObjectName("wizardStatus");
    auto* pageControls = new QHBoxLayout();
    m_previousProfilePage = new QPushButton("‹ Previous", tablePanel);
    m_previousProfilePage->setObjectName("secondaryButton");
    m_nextProfilePage = new QPushButton("Next ›", tablePanel);
    m_nextProfilePage->setObjectName("secondaryButton");
    pageControls->addWidget(m_previousProfilePage);
    pageControls->addWidget(m_profilePageStatus, 1);
    pageControls->addWidget(m_nextProfilePage);
    tableLayout->addWidget(m_profileTable, 1);
    tableLayout->addLayout(pageControls);

    auto* inspectorPanel = TemplateHelpers::makePanel(splitter);
    auto* inspectorLayout = new QVBoxLayout(inspectorPanel);
    inspectorLayout->setContentsMargins(16, 14, 16, 14);
    inspectorLayout->setSpacing(8);
    m_profileDetailTitle = new QLabel("Select an airport profile", inspectorPanel);
    m_profileDetailTitle->setObjectName("sectionTitle");
    m_profileSourceSummary = new QLabel(
        "Load a generated world.db and select a row to inspect its source facts and game-facing profile.",
        inspectorPanel);
    m_profileSourceSummary->setObjectName("mutedText");
    m_profileSourceSummary->setWordWrap(true);
    inspectorLayout->addWidget(m_profileDetailTitle);
    inspectorLayout->addWidget(m_profileSourceSummary);

    auto* inspectorScroll = new QScrollArea(inspectorPanel);
    inspectorScroll->setWidgetResizable(true);
    inspectorScroll->setFrameShape(QFrame::NoFrame);
    auto* inspectorContent = new QWidget(inspectorScroll);
    auto* inspectorForm = new QFormLayout(inspectorContent);
    inspectorForm->setContentsMargins(2, 8, 8, 8);
    inspectorForm->setHorizontalSpacing(12);
    inspectorForm->setVerticalSpacing(8);

    auto makeScore = [inspectorContent](double maximum, double step) {
        auto* spin = new QDoubleSpinBox(inspectorContent);
        spin->setRange(0.0, maximum);
        spin->setDecimals(2);
        spin->setSingleStep(step);
        return spin;
    };
    auto makeChoice = [inspectorContent](const QList<QPair<QString, QString>>& choices) {
        auto* combo = new QComboBox(inspectorContent);
        for (const auto& choice : choices) {
            combo->addItem(choice.first, choice.second);
        }
        return combo;
    };

    m_profileRoleEditor = makeChoice({
        {"Hub", "hub"}, {"Cargo", "cargo"}, {"Regional", "regional"},
        {"General aviation", "general_aviation"}, {"Remote", "remote"},
        {"Military", "military"}, {"Helicopter", "helicopter"}
    });
    m_profileClassEditor = makeChoice({
        {"Small", "small"}, {"Medium", "medium"}, {"Large", "large"}, {"Major", "major"}
    });
    m_profileMarketEditor = makeScore(1.0, 0.05);
    m_profileCargoEditor = makeScore(1.0, 0.05);
    m_profileInfrastructureEditor = makeScore(100.0, 1.0);
    m_profileInstrumentScoreEditor = makeScore(100.0, 1.0);
    m_profileAccessEditor = makeScore(100.0, 1.0);
    m_profileRemoteEditor = makeScore(100.0, 1.0);
    m_profileLogisticsEditor = makeScore(100.0, 1.0);
    m_profileFlightEditor = makeScore(100.0, 1.0);
    m_profileDistinctivenessEditor = makeScore(100.0, 1.0);
    m_profileCompletenessEditor = makeScore(100.0, 1.0);
    m_profileFitEditor = new QSpinBox(inspectorContent);
    m_profileFitEditor->setRange(0, 100);
    m_profileFitEditor->setSuffix(" / 100");
    m_profileHardRunwayEditor = new QCheckBox("Hard runway", inspectorContent);
    m_profileInstrumentEditor = new QCheckBox("Instrument approach", inspectorContent);
    m_profilePrecisionEditor = new QCheckBox("Precision approach", inspectorContent);
    m_profileVerticalGuidanceEditor = new QCheckBox("Vertical guidance", inspectorContent);

    inspectorForm->addRow("Role", m_profileRoleEditor);
    inspectorForm->addRow("Airport class", m_profileClassEditor);
    inspectorForm->addRow("Market size", m_profileMarketEditor);
    inspectorForm->addRow("Cargo score", m_profileCargoEditor);
    inspectorForm->addRow("Game fit", m_profileFitEditor);
    inspectorForm->addRow("Signals", m_profileHardRunwayEditor);
    inspectorForm->addRow(QString(), m_profileInstrumentEditor);
    inspectorForm->addRow(QString(), m_profilePrecisionEditor);
    inspectorForm->addRow(QString(), m_profileVerticalGuidanceEditor);
    inspectorForm->addRow("Infrastructure", m_profileInfrastructureEditor);
    inspectorForm->addRow("Instrument score", m_profileInstrumentScoreEditor);
    inspectorForm->addRow("Access score", m_profileAccessEditor);
    inspectorForm->addRow("Remote score", m_profileRemoteEditor);
    inspectorForm->addRow("Logistics score", m_profileLogisticsEditor);
    inspectorForm->addRow("Flight capability", m_profileFlightEditor);
    inspectorForm->addRow("Distinctiveness", m_profileDistinctivenessEditor);
    inspectorForm->addRow("Data completeness", m_profileCompletenessEditor);
    inspectorScroll->setWidget(inspectorContent);
    inspectorLayout->addWidget(inspectorScroll, 1);

    auto* inspectorActions = new QHBoxLayout();
    m_profileSaveButton = new QPushButton("Save profile", inspectorPanel);
    m_profileSaveButton->setObjectName("primaryButton");
    auto* discardChanges = new QPushButton("Reload current", inspectorPanel);
    discardChanges->setObjectName("secondaryButton");
    inspectorActions->addWidget(m_profileSaveButton);
    inspectorActions->addWidget(discardChanges);
    inspectorLayout->addLayout(inspectorActions);

    splitter->addWidget(tablePanel);
    splitter->addWidget(inspectorPanel);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);

    m_profileStatus = new QLabel("No world loaded.", tab);
    m_profileStatus->setObjectName("wizardStatus");
    m_profileStatus->setWordWrap(true);

    layout->addLayout(heading);
    layout->addWidget(sourcePanel);
    layout->addWidget(filtersPanel);
    layout->addWidget(splitter, 1);
    layout->addWidget(m_profileStatus);

    connect(browseWorld, &QPushButton::clicked,
            this, [this]() {
                const QString path = QFileDialog::getOpenFileName(
                    this, "Open generated world database", m_profileWorldPath->text(),
                    "SQLite databases (*.db *.sqlite);;All files (*.*)");
                if (!path.isEmpty()) {
                    m_profileWorldPath->setText(path);
                    searchWorldProfiles();
                }
            });
    connect(loadWorld, &QPushButton::clicked,
            this, &WorldBuilderPage::searchWorldProfiles);
    connect(m_profileWorldPath, &QLineEdit::returnPressed,
            this, &WorldBuilderPage::searchWorldProfiles);
    connect(searchProfiles, &QPushButton::clicked,
            this, &WorldBuilderPage::searchWorldProfiles);
    connect(clearProfiles, &QPushButton::clicked,
            this, &WorldBuilderPage::clearWorldProfileFilters);
    connect(refreshProfiles, &QPushButton::clicked,
            this, &WorldBuilderPage::refreshWorldProfilePage);
    connect(m_profileTable, &QTableWidget::cellClicked,
            this, [this](int row, int) { showWorldProfile(row); });
    connect(m_profileTable->horizontalHeader(), &QHeaderView::sectionClicked,
            this, [this](int column) {
                const bool descending = column == m_profileSortColumn
                    ? !m_profileSortDescending
                    : false;
                sortWorldProfiles(column, descending);
            });
    connect(m_previousProfilePage, &QPushButton::clicked,
            this, [this]() { loadWorldProfilePage(m_profilePage - 1); });
    connect(m_nextProfilePage, &QPushButton::clicked,
            this, [this]() { loadWorldProfilePage(m_profilePage + 1); });
    connect(m_profileSaveButton, &QPushButton::clicked,
            this, [this]() { saveCurrentWorldProfile(); });
    connect(discardChanges, &QPushButton::clicked,
            this, &WorldBuilderPage::refreshWorldProfilePage);

    m_profileSaveButton->setEnabled(false);
    m_previousProfilePage->setEnabled(false);
    m_nextProfilePage->setEnabled(false);
    return tab;
}

WorldBuilderPage::WorldBuilderPage(QWidget* parent)
    : TemplatePage(
          "10 / world authoring",
          "World database builder",
          "Import a controlled slice of the current Little Navmap database into our separate, canonical world.db format.",
          parent)
{
    m_tabs = new QTabWidget(this);
    m_tabs->setObjectName("worldBuilderTabs");
    m_tabs->addTab(makeSetupTab(), "Setup & build");
    m_tabs->addTab(makeAirportsTab(), "Airports");
    m_tabs->addTab(makeWorldProfilesTab(), "World profiles");
    m_tabs->addTab(makeImportListTab(), "Import list");
    m_tabs->addTab(makeCommoditiesTab(), "Commodities");
    m_tabs->addTab(makeMarketProfilesTab(), "Market profiles");
    m_tabs->addTab(makeRecipesTab(), "Recipes / facilities");
    contentLayout()->addWidget(m_tabs, 1);

    connect(m_onlySelectedAirports, &QCheckBox::toggled,
            this, [this](bool) { searchAirports(); });
    connect(m_sourcePath, &QLineEdit::returnPressed,
            this, &WorldBuilderPage::previewSource);
    connect(m_commodityFilter, &QLineEdit::textChanged,
            this, [this](const QString& text) { filterTable(m_commodityTable, text); });

    resetCommodityTable();
    appendLog("World builder ready. Confirm or load the LNM source to populate the airport table.");
}

void WorldBuilderPage::loadWorldProfilePage(int page)
{
    if (!m_profileWorldPath || !m_profileTable) {
        return;
    }

    const QString worldPath = m_profileWorldPath->text().trimmed();
    if (worldPath.isEmpty()) {
        m_profileStatus->setText("Enter the path to a generated world.db first.");
        return;
    }

    WorldProfileQuery query;
    query.text = m_profileSearch->text().trimmed();
    query.role = m_profileRoleFilter->currentData().toString();
    query.airportClass = m_profileClassFilter->currentData().toString();
    query.minGameFitScore = m_profileMinFit->value();
    query.pageSize = m_profilePageSize->value();
    query.page = qMax(0, page);
    query.sortKey = worldProfileSortKeyForColumn(m_profileSortColumn);
    query.sortDescending = m_profileSortDescending;

    QString error;
    const WorldProfilePage result = m_builder.queryWorldProfiles(worldPath, query, &error);
    if (!error.isEmpty()) {
        m_profileRows.clear();
        m_profileTable->setRowCount(0);
        m_totalProfileCount = 0;
        m_hasCurrentWorldProfile = false;
        m_profileSaveButton->setEnabled(false);
        m_previousProfilePage->setEnabled(false);
        m_nextProfilePage->setEnabled(false);
        m_profilePageStatus->setText("No rows");
        m_profileStatus->setText("WORLD PROFILE ERROR\n" + error);
        return;
    }

    if (result.profiles.isEmpty() && result.totalCount > 0 && query.page > 0) {
        const int lastPage = (result.totalCount - 1) / query.pageSize;
        if (lastPage != query.page) {
            loadWorldProfilePage(lastPage);
            return;
        }
    }

    m_profilePage = query.page;
    m_totalProfileCount = result.totalCount;
    m_profileRows = result.profiles;
    m_profileTable->setRowCount(m_profileRows.size());

    for (int row = 0; row < m_profileRows.size(); ++row) {
        const WorldAirportProfile& profile = m_profileRows.at(row);
        const QString location = QString("%1 · %2")
            .arg(profile.city.trimmed().isEmpty() ? QStringLiteral("—") : profile.city,
                 profile.country.trimmed().isEmpty()
                     ? (profile.region.trimmed().isEmpty() ? QStringLiteral("—") : profile.region)
                     : profile.country);
        const QString fit = QString("%1 · %2")
            .arg(profile.gameFitScore)
            .arg(readableProfileToken(profile.gameFitBand));

        m_profileTable->setItem(row, ProfileAirportColumn,
                                new QTableWidgetItem(profile.name.isEmpty()
                                                         ? QStringLiteral("Unnamed airport")
                                                         : profile.name));
        m_profileTable->setItem(row, ProfileIdentColumn, new QTableWidgetItem(profile.ident));
        m_profileTable->setItem(row, ProfileLocationColumn, new QTableWidgetItem(location));
        m_profileTable->setItem(row, ProfileRoleColumn,
                                new QTableWidgetItem(readableProfileToken(profile.role)));
        m_profileTable->setItem(row, ProfileClassColumn,
                                new QTableWidgetItem(readableProfileToken(profile.airportClass)));
        m_profileTable->setItem(row, ProfileFitColumn, new QTableWidgetItem(fit));
        m_profileTable->setItem(row, ProfileCargoColumn,
                                new QTableWidgetItem(QString::number(profile.cargoScore, 'f', 2)));
        m_profileTable->setItem(row, ProfileRunwaysColumn,
                                new QTableWidgetItem(QString::number(profile.runwayCount)));
        m_profileTable->setItem(row, ProfileApproachesColumn,
                                new QTableWidgetItem(QString::number(profile.approachCount)));
        m_profileTable->setItem(row, ProfileSurfaceColumn,
                                new QTableWidgetItem(surfaceDescription(profile.longestRunwaySurface)));
    }

    if (m_profileRows.isEmpty()) {
        m_hasCurrentWorldProfile = false;
        m_profileSaveButton->setEnabled(false);
        m_profileDetailTitle->setText("No matching profile");
        m_profileSourceSummary->setText(
            "No airport profiles match the current filters. Clear the filters or load another world.db.");
    } else {
        m_hasCurrentWorldProfile = false;
        m_profileTable->selectRow(0);
        showWorldProfile(0);
    }

    const int first = m_totalProfileCount == 0 ? 0 : m_profilePage * query.pageSize + 1;
    const int last = m_totalProfileCount == 0
        ? 0
        : first + m_profileRows.size() - 1;
    const int pageCount = m_totalProfileCount == 0
        ? 0
        : (m_totalProfileCount + query.pageSize - 1) / query.pageSize;
    m_profilePageStatus->setText(
        QString("Showing %1–%2 of %3 · page %4 / %5")
            .arg(first)
            .arg(last)
            .arg(m_totalProfileCount)
            .arg(m_totalProfileCount == 0 ? 0 : m_profilePage + 1)
            .arg(pageCount));
    m_previousProfilePage->setEnabled(m_profilePage > 0);
    m_nextProfilePage->setEnabled(
        m_totalProfileCount > 0 && m_profilePage + 1 < pageCount);
    m_profileStatus->setText(
        QString("Loaded %1 profile row(s) from %2. Click a row to inspect or tune the game-facing values.")
            .arg(m_totalProfileCount)
            .arg(QFileInfo(worldPath).absoluteFilePath()));
}

void WorldBuilderPage::searchWorldProfiles()
{
    m_profilePage = 0;
    loadWorldProfilePage(0);
}

void WorldBuilderPage::clearWorldProfileFilters()
{
    const QSignalBlocker searchBlocker(m_profileSearch);
    const QSignalBlocker roleBlocker(m_profileRoleFilter);
    const QSignalBlocker classBlocker(m_profileClassFilter);
    const QSignalBlocker fitBlocker(m_profileMinFit);
    const QSignalBlocker pageBlocker(m_profilePageSize);
    m_profileSearch->clear();
    m_profileRoleFilter->setCurrentIndex(0);
    m_profileClassFilter->setCurrentIndex(0);
    m_profileMinFit->setValue(0);
    m_profilePageSize->setValue(100);
    searchWorldProfiles();
}

void WorldBuilderPage::refreshWorldProfilePage()
{
    loadWorldProfilePage(m_profilePage);
}

void WorldBuilderPage::sortWorldProfiles(int column, bool descending)
{
    m_profileSortColumn = column;
    m_profileSortDescending = descending;
    m_profileTable->horizontalHeader()->setSortIndicator(
        column, descending ? Qt::DescendingOrder : Qt::AscendingOrder);
    loadWorldProfilePage(m_profilePage);
}

void WorldBuilderPage::showWorldProfile(int row)
{
    if (row < 0 || row >= m_profileRows.size()) {
        m_hasCurrentWorldProfile = false;
        m_profileSaveButton->setEnabled(false);
        return;
    }

    m_currentWorldProfile = m_profileRows.at(row);
    m_hasCurrentWorldProfile = true;
    const WorldAirportProfile& profile = m_currentWorldProfile;
    m_profileDetailTitle->setText(
        QString("%1 · %2")
            .arg(profile.ident,
                 profile.name.isEmpty() ? QStringLiteral("Unnamed airport") : profile.name));
    m_profileSourceSummary->setText(
        QString("SOURCE FACTS\n"
                "Ident %1 · ICAO %2 · IATA %3\n"
                "%4, %5 · region %6 · %7 ft elevation · %8 coordinates\n"
                "Runways %9 total (%10 hard, %11 soft, %12 water) · longest %13 × %14 ft (%15)\n"
                "Runway signals: %16 lights · %17 closed ends · %18 VASI · %19 approach lights\n"
                "Approaches %20 · ILS %21 · parking %22 cargo / %23 gates / %24 jetways · %25 helipads\n"
                "Infrastructure: %26 aprons · %27 taxi paths · %28 starts · %29 communications\n"
                "Services: %30 AVGAS · %31 Jet fuel · %32 tower · %33 ATIS/AWOS/ASOS · %34 UNICOM\n"
                "Status: %35 closed · %36 military · %37 add-on · %38 3D scenery · LNM rating %39/5\n"
                "Profile version %40 · seed %41")
            .arg(profile.ident)
            .arg(profile.icao.isEmpty() ? QStringLiteral("—") : profile.icao)
            .arg(profile.iata.isEmpty() ? QStringLiteral("—") : profile.iata)
            .arg(profile.city.trimmed().isEmpty() ? QStringLiteral("Unknown city") : profile.city)
            .arg(profile.country.trimmed().isEmpty() ? profile.state : profile.country)
            .arg(profile.region.isEmpty() ? QStringLiteral("—") : profile.region)
            .arg(profile.altitudeFt)
            .arg(QString("%1, %2").arg(QString::number(profile.lat, 'f', 5),
                                        QString::number(profile.lon, 'f', 5)))
            .arg(profile.runwayCount)
            .arg(profile.hardRunwayCount)
            .arg(profile.softRunwayCount)
            .arg(profile.waterRunwayCount)
            .arg(profile.longestRunwayLengthFt)
            .arg(profile.longestRunwayWidthFt)
            .arg(surfaceDescription(profile.longestRunwaySurface))
            .arg(profile.runwayLightCount)
            .arg(profile.runwayEndClosedCount)
            .arg(profile.runwayEndVasiCount)
            .arg(profile.runwayEndAlsCount)
            .arg(profile.approachCount)
            .arg(profile.ilsCount)
            .arg(profile.parkingCargoCount)
            .arg(profile.parkingGateCount)
            .arg(profile.jetwayCount)
            .arg(profile.helipadCount)
            .arg(profile.apronCount)
            .arg(profile.taxiPathCount)
            .arg(profile.startCount)
            .arg(profile.communicationCount)
            .arg(profile.hasAvgas ? QStringLiteral("yes") : QStringLiteral("no"))
            .arg(profile.hasJetFuel ? QStringLiteral("yes") : QStringLiteral("no"))
            .arg(profile.hasTowerObject ? QStringLiteral("yes") : QStringLiteral("no"))
            .arg((profile.hasAtis || profile.hasAwos || profile.hasAsos)
                     ? QStringLiteral("yes") : QStringLiteral("no"))
            .arg(profile.hasUnicom ? QStringLiteral("yes") : QStringLiteral("no"))
            .arg(profile.isClosed ? QStringLiteral("closed") : QStringLiteral("open"))
            .arg(profile.isMilitary ? QStringLiteral("yes") : QStringLiteral("no"))
            .arg(profile.isAddon ? QStringLiteral("yes") : QStringLiteral("no"))
            .arg(profile.is3d ? QStringLiteral("yes") : QStringLiteral("no"))
            .arg(profile.lnmRating)
            .arg(profile.gameFitVersion)
            .arg(profile.profileSeed));

    const auto setChoice = [](QComboBox* combo, const QString& value) {
        const int index = combo->findData(value);
        combo->setCurrentIndex(index < 0 ? 0 : index);
    };
    setChoice(m_profileRoleEditor, profile.role);
    setChoice(m_profileClassEditor, profile.airportClass);
    m_profileMarketEditor->setValue(profile.marketSize);
    m_profileCargoEditor->setValue(profile.cargoScore);
    m_profileFitEditor->setValue(profile.gameFitScore);
    m_profileHardRunwayEditor->setChecked(profile.hasHardRunway);
    m_profileInstrumentEditor->setChecked(profile.hasInstrumentApproach);
    m_profilePrecisionEditor->setChecked(profile.hasPrecisionApproach);
    m_profileVerticalGuidanceEditor->setChecked(profile.hasVerticalGuidance);
    m_profileInfrastructureEditor->setValue(profile.infrastructureScore);
    m_profileInstrumentScoreEditor->setValue(profile.instrumentScore);
    m_profileAccessEditor->setValue(profile.accessScore);
    m_profileRemoteEditor->setValue(profile.remoteScore);
    m_profileLogisticsEditor->setValue(profile.logisticsScore);
    m_profileFlightEditor->setValue(profile.flightCapabilityScore);
    m_profileDistinctivenessEditor->setValue(profile.distinctivenessScore);
    m_profileCompletenessEditor->setValue(profile.dataCompletenessScore);
    m_profileSaveButton->setEnabled(true);
}

bool WorldBuilderPage::saveCurrentWorldProfile()
{
    if (!m_hasCurrentWorldProfile) {
        return false;
    }

    WorldAirportProfile profile = m_currentWorldProfile;
    profile.role = m_profileRoleEditor->currentData().toString();
    profile.airportClass = m_profileClassEditor->currentData().toString();
    profile.marketSize = m_profileMarketEditor->value();
    profile.cargoScore = m_profileCargoEditor->value();
    profile.gameFitScore = m_profileFitEditor->value();
    profile.gameFitBand = profileBandForScore(profile.gameFitScore);
    profile.hasHardRunway = m_profileHardRunwayEditor->isChecked();
    profile.hasInstrumentApproach = m_profileInstrumentEditor->isChecked();
    profile.hasPrecisionApproach = m_profilePrecisionEditor->isChecked();
    profile.hasVerticalGuidance = m_profileVerticalGuidanceEditor->isChecked();
    profile.infrastructureScore = m_profileInfrastructureEditor->value();
    profile.instrumentScore = m_profileInstrumentScoreEditor->value();
    profile.accessScore = m_profileAccessEditor->value();
    profile.remoteScore = m_profileRemoteEditor->value();
    profile.logisticsScore = m_profileLogisticsEditor->value();
    profile.flightCapabilityScore = m_profileFlightEditor->value();
    profile.distinctivenessScore = m_profileDistinctivenessEditor->value();
    profile.dataCompletenessScore = m_profileCompletenessEditor->value();

    QString error;
    if (!m_builder.updateWorldProfile(m_profileWorldPath->text().trimmed(), profile, &error)) {
        m_profileStatus->setText("PROFILE SAVE ERROR\n" + error);
        return false;
    }

    m_currentWorldProfile = profile;
    loadWorldProfilePage(m_profilePage);
    m_profileStatus->setText(
        QString("Saved %1. The source LNM facts were left unchanged; only the derived game profile was updated.")
            .arg(profile.ident));
    return true;
}

void WorldBuilderPage::previewSource()
{
    const QString sourcePath = resolvedLnmPath(m_sourcePath->text().trimmed());
    if (sourcePath != m_sourcePath->text()) {
        m_sourcePath->setText(sourcePath);
    }
    m_selectedAirportIds.clear();
    m_airportIdentById.clear();
    if (m_importListEdit) {
        m_importListEdit->clear();
    }
    if (m_importListStatus) {
        m_importListStatus->setText("Source changed. The import list and airport selection were cleared.");
    }
    m_sourceReady = false;
    m_onlySelectedAirports->setChecked(false);
    m_sourceReady = true;
    m_airportPage = 0;
    m_sourceStatus->setText("Opening Little Navmap source...");
    loadAirportLocationValues();
    loadAirportPage(0);
}

void WorldBuilderPage::loadAirportLocationValues()
{
    QString error;
    const QStringList locations = m_builder.queryAirportLocations(
        resolvedLnmPath(m_sourcePath->text().trimmed()), &error);

    const QSignalBlocker blocker(m_countryFilter);
    m_countryFilter->clear();
    m_countryFilter->addItem("All countries / regions");
    m_countryFilter->addItems(locations);
    m_countryFilter->setCurrentIndex(0);

    if (!error.isEmpty()) {
        appendLog("Could not load country/region values: " + error);
    } else {
        appendLog(QString("Loaded %1 country/region values from LNM.").arg(locations.size()));
    }
}

AirportQuery WorldBuilderPage::currentAirportQuery() const
{
    AirportQuery query;
    query.text = m_airportFilter->text().trimmed();
    query.ident = m_identFilter->text().trimmed();
    query.icao = m_icaoFilter->text().trimmed();
    query.city = m_cityFilter->text().trimmed();
    query.country = m_countryFilter->currentText().trimmed() == "All countries / regions"
        ? QString()
        : m_countryFilter->currentText().trimmed();
    query.minRunways = m_minRunways->value();
    query.minLongestRunway = m_minLongestRunway->value();
    query.minApproaches = m_minApproaches->value();
    query.maxResults = m_airportLimit->value();
    query.pageSize = m_airportPageSize->value();
    query.page = m_airportPage;
    query.sortKey = airportSortKeyForColumn(m_sortColumn);
    query.sortDescending = m_sortDescending;
    query.includeTotal = true;
    query.selectedOnly = m_onlySelectedAirports->isChecked();
    query.selectedAirportIds = selectedAirportIds();
    return query;
}

void WorldBuilderPage::loadAirportPage(int page)
{
    if (!m_sourceReady || page < 0) {
        return;
    }

    m_previewButton->setEnabled(false);
    m_sourceStatus->setText(QString("Loading airport page %1...").arg(page + 1));

    AirportQuery query = currentAirportQuery();
    query.page = page;
    QString error;
    const AirportPage airportPage = m_builder.queryAirports(
        resolvedLnmPath(m_sourcePath->text().trimmed()), query, &error);

    m_previewButton->setEnabled(true);
    if (airportPage.airports.isEmpty()) {
        const QString message = error.isEmpty()
            ? QStringLiteral("No airports matched this query.")
            : error;
        if (page == 0) {
            const bool sourceError = !error.isEmpty();
            // An empty result is a valid query result. Keep the source ready
            // so Clear filters/Search can recover without reopening LNM.
            m_sourceReady = !sourceError;
            m_createButton->setEnabled(false);
            m_totalAirportCount = 0;
            m_airportModel->clear();
            m_airportModel->setHorizontalHeaderLabels(airportHeaders());
            updateAirportSelectionStatus();
            m_sourceStatus->setText((sourceError ? "SOURCE ERROR\n" : "NO MATCHES\n") + message);
            m_previewSummary->setText(sourceError
                ? "No airports were loaded from the selected source."
                : "The source is ready, but the current filters matched no airports. Clear the filters or search again.");
        } else {
            m_nextAirportPage->setEnabled(false);
            m_sourceStatus->setText("PAGE END\n" + message);
        }
        appendLog("Airport query failed: " + message);
        return;
    }

    m_airportPage = page;
    m_totalAirportCount = airportPage.totalCount;
    m_createButton->setEnabled(true);
    populateAirportTable(airportPage.airports);
    applyAirportFilters();
    updateAirportSelectionStatus();
    m_sourceStatus->setText(
        QString("SOURCE READY\nShowing page %1 of %2.\n%3")
            .arg(m_airportPage + 1)
            .arg(qMax(1, (m_totalAirportCount + query.pageSize - 1) / query.pageSize))
            .arg(resolvedLnmPath(m_sourcePath->text().trimmed())));
    m_previewSummary->setText(
        QString("LNM is queried on demand. The table holds only %1 airports at a time and currently renders %2 rows; use the page controls to browse the result set.")
            .arg(airportPage.airports.size())
            .arg(m_airportProxy->rowCount()));
    m_tabs->setCurrentIndex(1);
}

void WorldBuilderPage::searchAirports()
{
    if (m_sourceReady) {
        m_airportPage = 0;
        loadAirportPage(0);
    }
}

void WorldBuilderPage::clearAirportFilters()
{
    const QSignalBlocker searchBlocker(m_airportFilter);
    const QSignalBlocker identBlocker(m_identFilter);
    const QSignalBlocker icaoBlocker(m_icaoFilter);
    const QSignalBlocker cityBlocker(m_cityFilter);
    const QSignalBlocker countryBlocker(m_countryFilter);
    const QSignalBlocker runwaysBlocker(m_minRunways);
    const QSignalBlocker longestRunwayBlocker(m_minLongestRunway);
    const QSignalBlocker approachesBlocker(m_minApproaches);
    const QSignalBlocker pageSizeBlocker(m_airportPageSize);
    const QSignalBlocker selectedBlocker(m_onlySelectedAirports);

    m_airportFilter->clear();
    m_identFilter->clear();
    m_icaoFilter->clear();
    m_cityFilter->clear();
    m_countryFilter->setCurrentIndex(0);
    m_minRunways->setValue(0);
    m_minLongestRunway->setValue(0);
    m_minApproaches->setValue(0);
    m_airportPageSize->setValue(250);
    m_onlySelectedAirports->setChecked(false);

    searchAirports();
}

void WorldBuilderPage::refreshAirportPage()
{
    if (m_sourceReady) {
        loadAirportPage(m_airportPage);
    }
}

void WorldBuilderPage::sortAirports(int column, bool descending)
{
    m_sortColumn = column;
    m_sortDescending = descending;
    m_previewTable->horizontalHeader()->setSortIndicator(
        column, descending ? Qt::DescendingOrder : Qt::AscendingOrder);
    searchAirports();
}

void WorldBuilderPage::createWorld()
{
    if (!m_sourceReady || m_totalAirportCount == 0) {
        m_buildStatus->setText("BUILD ERROR\nLoad an LNM source before generating a world file.");
        return;
    }

    QString commodityError;
    const QVector<WorldCommodityDefinition> commodities = commodityDefinitionsFromTable(&commodityError);
    if (commodities.isEmpty()) {
        m_buildStatus->setText("BUILD ERROR\n" + commodityError);
        appendLog("Build failed: " + commodityError);
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Generate world database");
    dialog.setModal(true);
    dialog.resize(560, 360);

    auto* dialogLayout = new QVBoxLayout(&dialog);
    dialogLayout->setContentsMargins(22, 22, 22, 18);
    dialogLayout->setSpacing(12);

    auto* dialogTitle = new QLabel("Confirm world generation", &dialog);
    dialogTitle->setObjectName("sectionTitle");
    auto* dialogSummary = new QLabel(
        QString("SQLite will be queried in pages and written into a new file. Current query: %1 matching airports.")
            .arg(m_totalAirportCount),
        &dialog);
    dialogSummary->setObjectName("mutedText");
    dialogSummary->setWordWrap(true);
    dialogLayout->addWidget(dialogTitle);
    dialogLayout->addWidget(dialogSummary);

    auto* form = new QFormLayout();
    form->setHorizontalSpacing(12);
    form->setVerticalSpacing(10);
    auto* worldName = new QLineEdit(m_worldId->text(), &dialog);
    auto* outputPath = new QLineEdit(m_outputPath->text(), &dialog);
    auto* outputRow = new QWidget(&dialog);
    auto* outputLayout = new QHBoxLayout(outputRow);
    outputLayout->setContentsMargins(0, 0, 0, 0);
    outputLayout->setSpacing(6);
    auto* browseOutput = new QPushButton("...", outputRow);
    browseOutput->setObjectName("secondaryButton");
    outputLayout->addWidget(outputPath, 1);
    outputLayout->addWidget(browseOutput);
    form->addRow("World name", worldName);
    form->addRow("Output file", outputRow);
    dialogLayout->addLayout(form);

    auto* scopeTitle = new QLabel("Airport scope", &dialog);
    scopeTitle->setObjectName("sectionTitle");
    auto* allMatching = new QRadioButton(
        QString("All %1 airports matching the current query").arg(m_totalAirportCount), &dialog);
    auto* selectedOnly = new QRadioButton(
        QString("Only the %1 selected airports").arg(m_selectedAirportIds.size()), &dialog);
    allMatching->setChecked(true);
    selectedOnly->setEnabled(!m_selectedAirportIds.isEmpty());
    dialogLayout->addWidget(scopeTitle);
    dialogLayout->addWidget(allMatching);
    dialogLayout->addWidget(selectedOnly);

    auto* buttons = new QDialogButtonBox(
        QDialogButtonBox::Cancel | QDialogButtonBox::Ok, &dialog);
    buttons->button(QDialogButtonBox::Ok)->setText("Generate world file");
    dialogLayout->addWidget(buttons);

    connect(browseOutput, &QPushButton::clicked,
            &dialog, [this, outputPath]() {
                const QString path = QFileDialog::getSaveFileName(
                    this,
                    "Choose world database output",
                    outputPath->text(),
                    "SQLite databases (*.db);;All files (*.*)");
                if (!path.isEmpty()) {
                    outputPath->setText(path);
                }
            });
    connect(buttons, &QDialogButtonBox::rejected,
            &dialog, &QDialog::reject);
    connect(buttons, &QDialogButtonBox::accepted,
            &dialog, [&dialog, worldName, outputPath]() {
                if (worldName->text().trimmed().isEmpty()
                    || outputPath->text().trimmed().isEmpty()) {
                    QMessageBox::warning(
                        &dialog,
                        "Missing generation details",
                        "Enter a world name and output file before continuing.");
                    return;
                }
                dialog.accept();
            });

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    QString finalOutputPath = outputPath->text().trimmed();
    if (!finalOutputPath.endsWith(".db", Qt::CaseInsensitive)) {
        finalOutputPath += ".db";
    }
    m_worldId->setText(worldName->text().trimmed());
    m_outputPath->setText(finalOutputPath);

    m_createButton->setEnabled(false);
    m_buildStatus->setText("BUILDING\nCreating a new canonical world database...");

    WorldBuildOptions options;
    options.sourcePath = resolvedLnmPath(m_sourcePath->text().trimmed());
    options.outputPath = finalOutputPath;
    options.worldId = worldName->text().trimmed();
    options.contentVersion = m_contentVersion->text().trimmed();
    options.airportLimit = m_airportLimit->value();
    options.airportQuery = currentAirportQuery();
    options.airportQuery.page = 0;
    options.airportQuery.includeTotal = false;
    options.commodities = commodities;
    options.useSelectedAirports = selectedOnly->isChecked();
    options.selectedAirportIds = selectedAirportIds();
    if (options.useSelectedAirports) {
        options.airportQuery.selectedOnly = true;
        options.airportQuery.selectedAirportIds = options.selectedAirportIds;
        options.airportQuery.text.clear();
        options.airportQuery.ident.clear();
        options.airportQuery.icao.clear();
        options.airportQuery.city.clear();
        options.airportQuery.country.clear();
        options.airportQuery.minRunways = 0;
        options.airportQuery.minLongestRunway = 0;
        options.airportQuery.minApproaches = 0;
        options.airportQuery.maxResults = 500000;
    }
    if (options.useSelectedAirports && options.selectedAirportIds.isEmpty()) {
        m_createButton->setEnabled(true);
        m_buildStatus->setText("BUILD ERROR\nSelect at least one airport to import.");
        appendLog("Build failed: no airports selected.");
        return;
    }

    const WorldBuildResult result = m_builder.build(options);
    m_createButton->setEnabled(true);
    if (!result.success) {
        m_buildStatus->setText("BUILD ERROR\n" + result.error);
        appendLog("Build failed: " + result.error);
        return;
    }

    m_buildStatus->setText(QString("WORLD READY\n%1 airports and %2 market profiles created.")
                               .arg(result.airportCount)
                               .arg(result.marketProfileCount));
    for (const QString& message : result.messages) {
        appendLog(message);
    }
}

void WorldBuilderPage::appendLog(const QString& message)
{
    if (m_log) {
        m_log->appendPlainText(message);
    }
}

void WorldBuilderPage::applyAirportFilters()
{
    auto* proxy = static_cast<AirportFilterProxyModel*>(m_airportProxy);
    if (!proxy) {
        return;
    }

    proxy->setSelectedIds(m_selectedAirportIds);
    proxy->setOnlySelected(m_onlySelectedAirports->isChecked());
    updateAirportSelectionStatus();
}

void WorldBuilderPage::updateAirportSelectionStatus()
{
    if (!m_airportSelectionStatus || !m_airportModel || !m_airportProxy) {
        return;
    }

    const int firstResult = m_totalAirportCount == 0
        ? 0
        : m_airportPage * m_airportPageSize->value() + 1;
    const int lastResult = firstResult == 0
        ? 0
        : firstResult + m_airportModel->rowCount() - 1;
    const int pageCount = m_totalAirportCount == 0
        ? 0
        : (m_totalAirportCount + m_airportPageSize->value() - 1)
            / m_airportPageSize->value();

    m_airportSelectionStatus->setText(
        QString("%1 selected · showing %2–%3 of %4")
            .arg(m_selectedAirportIds.size())
            .arg(firstResult)
            .arg(lastResult)
            .arg(m_totalAirportCount));
    m_airportPageStatus->setText(
        QString("Page %1 / %2").arg(m_totalAirportCount == 0 ? 0 : m_airportPage + 1).arg(pageCount));
    m_previousAirportPage->setEnabled(m_sourceReady && m_airportPage > 0);
    m_nextAirportPage->setEnabled(
        m_sourceReady && m_totalAirportCount > 0 && m_airportPage + 1 < pageCount);
}

void WorldBuilderPage::setVisibleAirportSelection(Qt::CheckState state)
{
    if (!m_airportModel || !m_airportProxy) {
        return;
    }

    {
        const QSignalBlocker blocker(m_airportModel);
        for (int row = 0; row < m_airportProxy->rowCount(); ++row) {
            const QModelIndex proxyIndex = m_airportProxy->index(row, 0);
            const QModelIndex sourceIndex = m_airportProxy->mapToSource(proxyIndex);
            if (sourceIndex.isValid()) {
                auto* item = m_airportModel->itemFromIndex(sourceIndex);
                const int airportId = item->data(Qt::UserRole).toInt();
                if (state == Qt::Checked) {
                    m_selectedAirportIds.insert(airportId);
                } else {
                    m_selectedAirportIds.remove(airportId);
                }
                item->setCheckState(state);
            }
        }
    }
    applyAirportFilters();
}

void WorldBuilderPage::populateAirportTable(const QVector<Airport>& airports)
{
    // Do not block the model while replacing the page. The proxy view needs
    // the modelReset/rowsInserted signals to rebuild its visible rows.
    m_airportModel->clear();
    m_airportModel->setHorizontalHeaderLabels(airportHeaders());

    for (const Airport& airport : airports) {
        m_airportIdentById.insert(airport.id, airport.ident);
        auto* include = new QStandardItem();
        include->setCheckable(true);
        include->setCheckState(m_selectedAirportIds.contains(airport.id)
                                   ? Qt::Checked
                                   : Qt::Unchecked);
        include->setData(airport.id, Qt::UserRole);
        include->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);

        const QString fuel = airport.hasAvgas && airport.hasJetFuel
            ? QStringLiteral("AVGAS / Jet")
            : airport.hasAvgas ? QStringLiteral("AVGAS")
            : airport.hasJetFuel ? QStringLiteral("Jet")
            : QStringLiteral("—");

        m_airportModel->appendRow({
            include,
            airportTextItem(airport.ident),
            airportTextItem(airport.icao),
            airportTextItem(airport.iata),
            airportTextItem(airport.name),
            airportTextItem(airport.city),
            airportTextItem(airport.country),
            airportTextItem(airport.region),
            airportNumberItem(airport.altitudeFt),
            airportNumberItem(airport.runwayCount),
            airportNumberItem(airport.hardRunwayCount),
            airportNumberItem(airport.softRunwayCount),
            airportNumberItem(airport.waterRunwayCount),
            airportNumberItem(airport.longestRunwayLengthFt),
            airportTextItem(surfaceDescription(airport.longestRunwaySurface)),
            airportNumberItem(airport.approachCount),
            airportNumberItem(airport.parkingGateCount),
            airportNumberItem(airport.parkingRampCount),
            airportNumberItem(airport.parkingCargoCount),
            airportNumberItem(airport.helipadCount),
            airportNumberItem(airport.jetwayCount),
            airportNumberItem(airport.lnmRating),
            airportTextItem(fuel),
            airportNumberItem(static_cast<int>(airport.lat * 1000000.0)),
            airportNumberItem(static_cast<int>(airport.lon * 1000000.0)),
            airportTextItem(airport.isMilitary ? QStringLiteral("Yes") : QStringLiteral("No")),
            airportTextItem(airport.isAddon ? QStringLiteral("Yes") : QStringLiteral("No")),
            airportTextItem(airport.hasTowerObject ? QStringLiteral("Yes") : QStringLiteral("No"))
        });

        auto* latitude = m_airportModel->item(m_airportModel->rowCount() - 1, LatitudeColumn);
        auto* longitude = m_airportModel->item(m_airportModel->rowCount() - 1, LongitudeColumn);
        latitude->setText(QString::number(airport.lat, 'f', 5));
        longitude->setText(QString::number(airport.lon, 'f', 5));
        latitude->setData(airport.lat, Qt::EditRole);
        longitude->setData(airport.lon, Qt::EditRole);
    }

}

QVector<int> WorldBuilderPage::selectedAirportIds() const
{
    QVector<int> selected;
    selected.reserve(m_selectedAirportIds.size());
    for (const int airportId : m_selectedAirportIds) {
        selected.push_back(airportId);
    }
    std::sort(selected.begin(), selected.end());
    return selected;
}

QStringList WorldBuilderPage::parsedImportIdentifiers() const
{
    QStringList identifiers;
    QSet<QString> seen;
    if (!m_importListEdit) {
        return identifiers;
    }

    const QStringList tokens = m_importListEdit->toPlainText().split(
        ',', Qt::SkipEmptyParts);
    for (const QString& token : tokens) {
        const QString identifier = token.trimmed().toUpper();
        if (!identifier.isEmpty() && !seen.contains(identifier)) {
            seen.insert(identifier);
            identifiers.push_back(identifier);
        }
    }
    return identifiers;
}

void WorldBuilderPage::refreshImportListFromSelection()
{
    if (!m_importListEdit || !m_importListStatus) {
        return;
    }

    QStringList identifiers;
    int unresolved = 0;
    for (const int airportId : selectedAirportIds()) {
        const QString identifier = m_airportIdentById.value(airportId).trimmed().toUpper();
        if (identifier.isEmpty()) {
            ++unresolved;
            continue;
        }
        identifiers.push_back(identifier);
    }

    identifiers.removeDuplicates();
    identifiers.sort(Qt::CaseInsensitive);
    m_importListEdit->setPlainText(identifiers.join(", "));
    m_importListStatus->setText(
        QString("Loaded %1 IDENT codes from the current selection.%2")
            .arg(identifiers.size())
            .arg(unresolved == 0
                     ? QString()
                     : QString(" %1 selected airport(s) are not currently resolved in the table.")
                           .arg(unresolved)));
}

void WorldBuilderPage::applyImportList()
{
    if (!m_importListStatus) {
        return;
    }
    if (!m_sourceReady) {
        m_importListStatus->setText("Load the Little Navmap source before applying an import list.");
        return;
    }

    const QStringList identifiers = parsedImportIdentifiers();
    if (identifiers.isEmpty()) {
        m_importListStatus->setText("The import list is empty. No selection was changed.");
        return;
    }

    QString error;
    const QVector<Airport> matches = m_builder.queryAirportsByIdentifiers(
        resolvedLnmPath(m_sourcePath->text().trimmed()), identifiers, &error);
    if (!error.isEmpty()) {
        m_importListStatus->setText("Could not query the airport list: " + error);
        return;
    }

    QSet<QString> matchedIdentifiers;
    m_selectedAirportIds.clear();
    for (const Airport& airport : matches) {
        m_airportIdentById.insert(airport.id, airport.ident);
        m_selectedAirportIds.insert(airport.id);
        matchedIdentifiers.insert(airport.ident.trimmed().toUpper());
        if (!airport.icao.trimmed().isEmpty()) {
            matchedIdentifiers.insert(airport.icao.trimmed().toUpper());
        }
    }

    QStringList missing;
    for (const QString& identifier : identifiers) {
        if (!matchedIdentifiers.contains(identifier)) {
            missing.push_back(identifier);
        }
    }

    m_importListEdit->setPlainText(identifiers.join(", "));
    m_importListStatus->setText(
        QString("Selected %1 airport row(s) from %2 identifier(s).%3")
            .arg(matches.size())
            .arg(identifiers.size())
            .arg(missing.isEmpty()
                     ? QString()
                     : QString(" Not found: %1.").arg(missing.join(", "))));

    m_airportPage = 0;
    loadAirportPage(0);
}

void WorldBuilderPage::saveImportListToFile()
{
    if (!m_importListStatus) {
        return;
    }

    const QStringList identifiers = parsedImportIdentifiers();
    if (identifiers.isEmpty()) {
        m_importListStatus->setText("There are no IDENT codes to save.");
        return;
    }

    QString path = QFileDialog::getSaveFileName(
        this,
        "Save airport import list",
        "airport-import-list.txt",
        "Import lists (*.txt *.csv);;Text files (*.txt);;All files (*.*)");
    if (path.isEmpty()) {
        return;
    }
    if (!path.endsWith(".txt", Qt::CaseInsensitive)
        && !path.endsWith(".csv", Qt::CaseInsensitive)) {
        path += ".txt";
    }

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        m_importListStatus->setText("Could not save the import list: " + file.errorString());
        return;
    }

    QTextStream stream(&file);
    stream << identifiers.join(", ") << '\n';
    file.close();
    m_importListStatus->setText(
        QString("Saved %1 IDENT codes to %2.").arg(identifiers.size()).arg(path));
}

void WorldBuilderPage::filterTable(QTableWidget* table, const QString& text) const
{
    if (!table) {
        return;
    }

    const QString filter = text.trimmed();
    for (int row = 0; row < table->rowCount(); ++row) {
        bool matches = filter.isEmpty();
        for (int column = 0; !matches && column < table->columnCount(); ++column) {
            const auto* item = table->item(row, column);
            matches = item && item->text().contains(filter, Qt::CaseInsensitive);
        }
        table->setRowHidden(row, !matches);
    }
}

QVector<WorldCommodityDefinition> WorldBuilderPage::commodityDefinitionsFromTable(QString* error) const
{
    QVector<WorldCommodityDefinition> definitions;
    QSet<QString> ids;
    for (int row = 0; row < m_commodityTable->rowCount(); ++row) {
        const QString id = m_commodityTable->item(row, 0)->text().trimmed();
        const QString name = m_commodityTable->item(row, 1)->text().trimmed();
        bool basePriceOk = false;
        bool volatilityOk = false;
        bool targetStockOk = false;
        const double basePrice = m_commodityTable->item(row, 2)->text().toDouble(&basePriceOk);
        const double volatility = m_commodityTable->item(row, 3)->text().toDouble(&volatilityOk);
        const double targetStock = m_commodityTable->item(row, 4)->text().toDouble(&targetStockOk);

        if (id.isEmpty() || name.isEmpty() || ids.contains(id) || !basePriceOk || !volatilityOk || !targetStockOk
            || basePrice <= 0.0 || volatility < 0.0 || targetStock <= 0.0) {
            if (error) {
                *error = QString("Commodity row %1 is invalid or duplicated. Check ID, name, price, volatility, and target stock.")
                              .arg(row + 1);
            }
            return {};
        }
        ids.insert(id);
        definitions.push_back({id, name, basePrice, volatility, targetStock});
    }

    if (definitions.isEmpty() && error) {
        *error = "At least one commodity is required.";
    }
    return definitions;
}

void WorldBuilderPage::resetCommodityTable()
{
    const QSignalBlocker blocker(m_commodityTable);
    const QVector<WorldCommodityDefinition> defaults = defaultWorldCommodities();
    m_commodityTable->setRowCount(0);
    for (int row = 0; row < defaults.size(); ++row) {
        const auto& commodity = defaults.at(row);
        m_commodityTable->insertRow(row);
        m_commodityTable->setItem(row, 0, new QTableWidgetItem(commodity.id));
        m_commodityTable->setItem(row, 1, new QTableWidgetItem(commodity.name));
        m_commodityTable->setItem(row, 2, new QTableWidgetItem(QString::number(commodity.basePrice, 'f', 2)));
        m_commodityTable->setItem(row, 3, new QTableWidgetItem(QString::number(commodity.volatility, 'f', 2)));
        m_commodityTable->setItem(row, 4, new QTableWidgetItem(QString::number(commodity.targetStock, 'f', 0)));
    }
}
