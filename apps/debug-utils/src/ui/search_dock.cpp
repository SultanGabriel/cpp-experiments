#include "search_dock.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QCheckBox>
#include <QGroupBox>
#include <QLabel>
#include <QVariant>

SearchDock::SearchDock(QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(8, 8, 8, 8);
    root->setSpacing(8);

    auto* title = new QLabel("Search");
    title->setStyleSheet("font-weight: 700; font-size: 14px;");

    auto* searchRow = new QHBoxLayout();

    m_searchInput = new QLineEdit();
    m_searchInput->setPlaceholderText("Search airport, waypoint, VOR, NDB...");

    m_searchButton = new QPushButton("Search");

    searchRow->addWidget(m_searchInput, 1);
    searchRow->addWidget(m_searchButton);

    auto* filterBox = new QGroupBox("Filters");
    auto* filterLayout = new QVBoxLayout(filterBox);

    m_airportsBox = new QCheckBox("Airports");
    m_waypointsBox = new QCheckBox("Waypoints");
    m_vorsBox = new QCheckBox("VORs");
    m_ndbsBox = new QCheckBox("NDBs");

    m_airportsBox->setChecked(true);
    m_waypointsBox->setChecked(true);
    m_vorsBox->setChecked(true);
    m_ndbsBox->setChecked(true);

    filterLayout->addWidget(m_airportsBox);
    filterLayout->addWidget(m_waypointsBox);
    filterLayout->addWidget(m_vorsBox);
    filterLayout->addWidget(m_ndbsBox);

    m_resultsList = new QListWidget();

    m_statusLabel = new QLabel("Ready.");
    m_statusLabel->setWordWrap(true);

    root->addWidget(title);
    root->addLayout(searchRow);
    root->addWidget(filterBox);
    root->addWidget(new QLabel("Results"));
    root->addWidget(m_resultsList, 1);
    root->addWidget(m_statusLabel);

    connect(m_searchButton, &QPushButton::clicked,
            this, &SearchDock::emitSearch);

    connect(m_searchInput, &QLineEdit::returnPressed,
            this, &SearchDock::emitSearch);

    connect(m_resultsList, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        if (!item) {
            return;
        }

        emit resultSelected(item->data(Qt::UserRole));
    });
}

void SearchDock::emitSearch()
{
    emit searchRequested(
        m_searchInput->text().trimmed(),
        m_airportsBox->isChecked(),
        m_waypointsBox->isChecked(),
        m_vorsBox->isChecked(),
        m_ndbsBox->isChecked()
    );
}

void SearchDock::clearResults()
{
    m_resultsList->clear();
}

void SearchDock::addResult(const QString& displayText, const QVariant& payload)
{
    auto* item = new QListWidgetItem(displayText);
    item->setData(Qt::UserRole, payload);
    m_resultsList->addItem(item);
}

void SearchDock::setStatusText(const QString& text)
{
    m_statusLabel->setText(text);
}
