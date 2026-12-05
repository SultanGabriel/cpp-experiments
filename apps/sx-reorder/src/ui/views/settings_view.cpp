#include "settings_view.h"

#include "application/application_state.h"
#include "infrastructure/storage/environment_store.h"
#include "ui/components/mock_page_helpers.h"
#include "ui/dialogs/environment_dialog.h"

#include <QFormLayout>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

SettingsView::SettingsView(ApplicationState* state,
                           EnvironmentStore* environmentStore,
                           QWidget* parent)
    : PageView(QStringLiteral("Application"),
               QStringLiteral("Settings"),
               QStringLiteral("Review the active identity, environment, integration status, and safety defaults."),
               parent)
    , m_state(state)
    , m_environmentStore(environmentStore)
{
    auto* environments = new QPushButton(QStringLiteral("Manage environments"), this);
    environments->setObjectName(QStringLiteral("secondaryButton"));
    auto* signOut = new QPushButton(QStringLiteral("Sign out"), this);
    signOut->setObjectName(QStringLiteral("secondaryButton"));
    actionsLayout()->addWidget(environments);
    actionsLayout()->addWidget(signOut);

    auto* sessionPanel = new QFrame(this);
    sessionPanel->setObjectName(QStringLiteral("reorderSettingsPanel"));
    auto* sessionLayout = new QFormLayout(sessionPanel);
    sessionLayout->setContentsMargins(18, 16, 18, 16);
    sessionLayout->setSpacing(10);
    m_identity = new QLabel(sessionPanel);
    m_environment = new QLabel(sessionPanel);
    auto* backend = new QLabel(QStringLiteral("Logify + Reorder network gateway"), sessionPanel);
    auto* mutations = new QLabel(QStringLiteral("Disabled"), sessionPanel);
    auto* database = new QLabel(
        m_environmentStore && m_environmentStore->isOpen()
            ? m_environmentStore->databasePath()
            : QStringLiteral("Unavailable"),
        sessionPanel);
    database->setWordWrap(true);
    sessionLayout->addRow(QStringLiteral("Identity"), m_identity);
    sessionLayout->addRow(QStringLiteral("Environment"), m_environment);
    sessionLayout->addRow(QStringLiteral("Authentication"), backend);
    sessionLayout->addRow(QStringLiteral("Server mutations"), mutations);
    sessionLayout->addRow(QStringLiteral("Local database"), database);

    contentLayout()->addWidget(sessionPanel);
    contentLayout()->addWidget(MockPageHelpers::makeNotice(
        QStringLiteral("Integration boundary"),
        QStringLiteral("The real authentication and Reorder API clients will replace gateways beneath the application controller; page views will not own credentials or issue requests directly."),
        this));
    contentLayout()->addStretch();

    connect(signOut, &QPushButton::clicked,
            this, &SettingsView::signOutRequested);
    connect(environments, &QPushButton::clicked, this, [this]() {
        EnvironmentDialog dialog(m_environmentStore, this);
        dialog.exec();
    });
    if (m_state) {
        connect(m_state, &ApplicationState::authenticationChanged,
                this, &SettingsView::refreshSession);
        refreshSession();
    }
}

void SettingsView::refreshSession()
{
    if (!m_state || !m_state->isAuthenticated()) {
        m_identity->setText(QStringLiteral("Signed out"));
        m_environment->setText(QStringLiteral("None"));
        return;
    }
    m_identity->setText(
        QStringLiteral("%1 (%2)")
            .arg(m_state->session().displayName, m_state->session().email));
    m_environment->setText(m_state->session().environment);
}
