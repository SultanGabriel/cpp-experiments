#include "flight_plan_dock.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QLabel>
#include <QGroupBox>

FlightPlanDock::FlightPlanDock(QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(8, 8, 8, 8);
    root->setSpacing(8);

    auto* title = new QLabel("Flight Plan");
    title->setStyleSheet("font-weight: 700; font-size: 14px;");

    auto* routeBox = new QGroupBox("Route String");
    auto* routeLayout = new QVBoxLayout(routeBox);

    m_routeInput = new QLineEdit();
    m_routeInput->setPlaceholderText("Example: EDDF DCT SOBRA UL603 BOMBI DCT LOWW");

    m_parseButton = new QPushButton("Parse Route");

    routeLayout->addWidget(m_routeInput);
    routeLayout->addWidget(m_parseButton);

    m_legList = new QListWidget();
    m_legList->addItem("No route loaded yet.");

    m_statusLabel = new QLabel("Ready.");
    m_statusLabel->setWordWrap(true);

    root->addWidget(title);
    root->addWidget(routeBox);
    root->addWidget(new QLabel("Legs"));
    root->addWidget(m_legList, 1);
    root->addWidget(m_statusLabel);

    connect(m_parseButton, &QPushButton::clicked, this, [this]() {
        emit routeTextSubmitted(m_routeInput->text().trimmed());
    });

    connect(m_routeInput, &QLineEdit::returnPressed, this, [this]() {
        emit routeTextSubmitted(m_routeInput->text().trimmed());
    });
}
