#include "authentication_view.h"

#include "application/application_state.h"
#include "infrastructure/storage/environment_store.h"
#include "ui/dialogs/environment_dialog.h"

#include <QComboBox>
#include <QFormLayout>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

AuthenticationView::AuthenticationView(ApplicationState* state,
                                       EnvironmentStore* environmentStore,
                                       QWidget* parent)
    : QWidget(parent)
    , m_state(state)
    , m_environmentStore(environmentStore)
{
    setObjectName(QStringLiteral("authenticationView"));

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(24, 24, 24, 24);
    rootLayout->addStretch();

    auto* panel = new QFrame(this);
    panel->setObjectName(QStringLiteral("authenticationPanel"));
    panel->setMaximumWidth(480);
    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setContentsMargins(32, 30, 32, 30);
    panelLayout->setSpacing(14);

    auto* eyebrow = new QLabel(QStringLiteral("SX REORDER"), panel);
    eyebrow->setObjectName(QStringLiteral("pageEyebrow"));
    auto* title = new QLabel(QStringLiteral("Sign in to your workspace"), panel);
    title->setObjectName(QStringLiteral("pageTitle"));
    auto* description = new QLabel(
        QStringLiteral("Sign in through the configured Logify and Reorder services. Environment settings stay local to this device."),
        panel);
    description->setObjectName(QStringLiteral("pageSubtitle"));
    description->setWordWrap(true);

    auto* form = new QFormLayout();
    form->setContentsMargins(0, 8, 0, 0);
    form->setSpacing(10);
    m_email = new QLineEdit(panel);
    m_email->setPlaceholderText(QStringLiteral("name@company.example"));
    m_email->setClearButtonEnabled(true);
    m_password = new QLineEdit(panel);
    m_password->setEchoMode(QLineEdit::Password);
    m_password->setPlaceholderText(QStringLiteral("Password"));
    m_environment = new QComboBox(panel);
    auto* environmentRow = new QHBoxLayout();
    m_configureEnvironments = new QPushButton(QStringLiteral("Manage…"), panel);
    m_configureEnvironments->setObjectName(QStringLiteral("secondaryButton"));
    environmentRow->addWidget(m_environment, 1);
    environmentRow->addWidget(m_configureEnvironments);
    form->addRow(QStringLiteral("Email"), m_email);
    form->addRow(QStringLiteral("Password"), m_password);
    form->addRow(QStringLiteral("Environment"), environmentRow);

    m_status = new QLabel(panel);
    m_status->setObjectName(QStringLiteral("authenticationStatus"));
    m_status->setWordWrap(true);
    m_signIn = new QPushButton(QStringLiteral("Continue"), panel);
    m_signIn->setObjectName(QStringLiteral("primaryButton"));

    panelLayout->addWidget(eyebrow);
    panelLayout->addWidget(title);
    panelLayout->addWidget(description);
    panelLayout->addLayout(form);
    panelLayout->addWidget(m_status);
    panelLayout->addWidget(m_signIn);

    rootLayout->addWidget(panel, 0, Qt::AlignHCenter);
    rootLayout->addStretch();

    connect(m_signIn, &QPushButton::clicked,
            this, &AuthenticationView::submit);
    connect(m_password, &QLineEdit::returnPressed,
            this, &AuthenticationView::submit);
    connect(m_configureEnvironments, &QPushButton::clicked,
            this, &AuthenticationView::configureEnvironments);
    connect(m_environment, &QComboBox::currentIndexChanged,
            this, [this](int index) {
        if (m_environmentStore && index >= 0) {
            m_environmentStore->setSelectedEnvironmentId(
                m_environment->itemData(index).toLongLong());
        }
    });
    if (m_state) {
        connect(m_state, &ApplicationState::authenticationChanged,
                this, &AuthenticationView::refresh);
    }
    reloadEnvironments();
    refresh();
}

void AuthenticationView::submit()
{
    if (m_email->text().trimmed().isEmpty() || m_password->text().isEmpty()
        || m_environment->currentIndex() < 0) {
        m_status->setText(
            QStringLiteral("Email, password, and a configured environment are required."));
        return;
    }

    emit signInRequested(m_email->text(),
                         m_password->text(),
                         m_environment->currentData().toLongLong());
}

void AuthenticationView::refresh()
{
    const bool authenticating = m_state
        && m_state->authenticationStatus()
            == ApplicationState::AuthenticationStatus::Authenticating;
    m_email->setEnabled(!authenticating);
    m_password->setEnabled(!authenticating);
    m_environment->setEnabled(!authenticating && m_environment->count() > 0);
    m_configureEnvironments->setEnabled(!authenticating);
    m_signIn->setEnabled(!authenticating && m_environment->count() > 0);
    m_signIn->setText(authenticating
                          ? QStringLiteral("Signing in…")
                          : QStringLiteral("Continue"));

    if (authenticating) {
        m_status->setText(QStringLiteral("Authenticating with Logify and Reorder…"));
    } else if (m_state && !m_state->authenticationError().isEmpty()) {
        m_status->setText(m_state->authenticationError());
        m_password->clear();
    } else if (!m_environmentStore || !m_environmentStore->isOpen()) {
        m_status->setText(QStringLiteral("The local environment database is unavailable."));
    } else if (m_environment->count() == 0) {
        m_status->setText(
            QStringLiteral("Configure at least one API environment to continue."));
    } else {
        m_status->setText(
            QStringLiteral("Credentials are sent directly to the configured Logify service and are never persisted."));
    }

    if (m_state && m_state->isAuthenticated()) {
        m_password->clear();
    }
}

void AuthenticationView::reloadEnvironments()
{
    const qint64 selectedId = m_environmentStore
        ? m_environmentStore->selectedEnvironmentId()
        : 0;
    m_environment->clear();
    if (!m_environmentStore || !m_environmentStore->isOpen()) {
        return;
    }
    int selectedIndex = -1;
    for (const auto& environment : m_environmentStore->environments()) {
        m_environment->addItem(environment.name, environment.id);
        const int index = m_environment->count() - 1;
        m_environment->setItemData(
            index,
            QStringLiteral("Reorder: %1\nLogify: %2")
                .arg(environment.reorderBaseUrl.toString(),
                     environment.logifyBaseUrl.toString()),
            Qt::ToolTipRole);
        if (environment.id == selectedId) {
            selectedIndex = index;
        }
    }
    if (selectedIndex >= 0) {
        m_environment->setCurrentIndex(selectedIndex);
    } else if (m_environment->count() > 0) {
        m_environment->setCurrentIndex(0);
    }
}

void AuthenticationView::configureEnvironments()
{
    EnvironmentDialog dialog(m_environmentStore, this);
    connect(&dialog, &EnvironmentDialog::environmentsChanged,
            this, &AuthenticationView::reloadEnvironments);
    dialog.exec();
    reloadEnvironments();
    refresh();
}
