#include "environment_dialog.h"

#include "infrastructure/storage/environment_store.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPushButton>
#include <QSplitter>
#include <QUrl>
#include <QVBoxLayout>

EnvironmentDialog::EnvironmentDialog(EnvironmentStore* store, QWidget* parent)
    : QDialog(parent)
    , m_store(store)
{
    setObjectName(QStringLiteral("environmentDialog"));
    setWindowTitle(QStringLiteral("API environments"));
    resize(760, 430);

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(18, 18, 18, 18);
    rootLayout->setSpacing(12);

    auto* description = new QLabel(
        QStringLiteral("Environment configuration is stored locally in SQLite. Credentials and access tokens are never stored here."),
        this);
    description->setObjectName(QStringLiteral("pageSubtitle"));
    description->setWordWrap(true);
    rootLayout->addWidget(description);

    auto* splitter = new QSplitter(Qt::Horizontal, this);
    m_environments = new QListWidget(splitter);
    m_environments->setObjectName(QStringLiteral("environmentList"));
    m_environments->setMinimumWidth(210);

    auto* editor = new QWidget(splitter);
    auto* editorLayout = new QVBoxLayout(editor);
    editorLayout->setContentsMargins(16, 8, 8, 8);
    editorLayout->setSpacing(12);
    auto* form = new QFormLayout();
    form->setSpacing(10);
    m_name = new QLineEdit(editor);
    m_name->setPlaceholderText(QStringLiteral("Development"));
    m_reorderUrl = new QLineEdit(editor);
    m_reorderUrl->setPlaceholderText(QStringLiteral("https://reorder.example.com"));
    m_logifyUrl = new QLineEdit(editor);
    m_logifyUrl->setPlaceholderText(QStringLiteral("https://logify.example.com"));
    m_countryCode = new QLineEdit(editor);
    m_countryCode->setPlaceholderText(QStringLiteral("DEU"));
    m_countryCode->setMaxLength(3);
    form->addRow(QStringLiteral("Name"), m_name);
    form->addRow(QStringLiteral("Reorder base URL"), m_reorderUrl);
    form->addRow(QStringLiteral("Logify base URL"), m_logifyUrl);
    form->addRow(QStringLiteral("Country code"), m_countryCode);
    editorLayout->addLayout(form);

    auto* hint = new QLabel(
        QStringLiteral("Enter service roots without endpoint paths. SX Reorder adds /login and /api automatically."),
        editor);
    hint->setObjectName(QStringLiteral("mutedText"));
    hint->setWordWrap(true);
    editorLayout->addWidget(hint);

    auto* editorActions = new QHBoxLayout();
    auto* save = new QPushButton(QStringLiteral("Save environment"), editor);
    save->setObjectName(QStringLiteral("primaryButton"));
    m_remove = new QPushButton(QStringLiteral("Remove"), editor);
    m_remove->setObjectName(QStringLiteral("secondaryButton"));
    editorActions->addWidget(save);
    editorActions->addWidget(m_remove);
    editorActions->addStretch();
    editorLayout->addLayout(editorActions);
    editorLayout->addStretch();

    splitter->addWidget(m_environments);
    splitter->addWidget(editor);
    splitter->setStretchFactor(1, 1);
    rootLayout->addWidget(splitter, 1);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, this);
    auto* addEnvironment = new QPushButton(QStringLiteral("New environment"), buttons);
    addEnvironment->setObjectName(QStringLiteral("secondaryButton"));
    buttons->addButton(addEnvironment, QDialogButtonBox::ActionRole);
    rootLayout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::rejected,
            this, &QDialog::reject);
    connect(addEnvironment, &QPushButton::clicked,
            this, &EnvironmentDialog::beginNewEnvironment);
    connect(save, &QPushButton::clicked,
            this, &EnvironmentDialog::saveEnvironment);
    connect(m_remove, &QPushButton::clicked,
            this, &EnvironmentDialog::removeEnvironment);
    connect(m_environments, &QListWidget::currentItemChanged,
            this, [this](QListWidgetItem* current) {
        showEnvironment(current ? current->data(Qt::UserRole).toLongLong() : 0);
    });

    reload(m_store ? m_store->selectedEnvironmentId() : 0);
}

void EnvironmentDialog::reload(qint64 selectedId)
{
    m_environments->clear();
    if (!m_store || !m_store->isOpen()) {
        showStoreError(QStringLiteral("The environment database is unavailable."));
        return;
    }

    for (const auto& environment : m_store->environments()) {
        auto* item = new QListWidgetItem(environment.name, m_environments);
        item->setData(Qt::UserRole, environment.id);
        item->setToolTip(environment.reorderBaseUrl.toString());
        if (environment.id == selectedId) {
            m_environments->setCurrentItem(item);
        }
    }

    if (!m_environments->currentItem() && m_environments->count() > 0) {
        m_environments->setCurrentRow(0);
    } else if (m_environments->count() == 0) {
        beginNewEnvironment();
    }
}

void EnvironmentDialog::showEnvironment(qint64 id)
{
    m_currentId = id;
    const auto environment = m_store ? m_store->environment(id) : std::nullopt;
    if (!environment.has_value()) {
        beginNewEnvironment();
        return;
    }
    m_name->setText(environment->name);
    m_reorderUrl->setText(environment->reorderBaseUrl.toString(QUrl::RemovePath));
    m_logifyUrl->setText(environment->logifyBaseUrl.toString(QUrl::RemovePath));
    m_countryCode->setText(environment->countryCode);
    m_remove->setEnabled(true);
}

void EnvironmentDialog::beginNewEnvironment()
{
    m_currentId = 0;
    m_environments->setCurrentRow(-1);
    m_name->clear();
    m_reorderUrl->clear();
    m_logifyUrl->clear();
    m_countryCode->clear();
    m_remove->setEnabled(false);
    m_name->setFocus();
}

void EnvironmentDialog::saveEnvironment()
{
    const QUrl reorderUrl = QUrl::fromUserInput(m_reorderUrl->text().trimmed());
    const QUrl logifyUrl = QUrl::fromUserInput(m_logifyUrl->text().trimmed());
    const auto validHttpUrl = [](const QUrl& url) {
        return url.isValid() && !url.host().isEmpty()
            && (url.scheme() == QStringLiteral("http")
                || url.scheme() == QStringLiteral("https"));
    };
    if (m_name->text().trimmed().isEmpty()
        || !validHttpUrl(reorderUrl)
        || !validHttpUrl(logifyUrl)) {
        QMessageBox::warning(
            this, QStringLiteral("Incomplete environment"),
            QStringLiteral("Provide a name and valid HTTP or HTTPS roots for both services."));
        return;
    }
    const auto secureForCredentials = [](const QUrl& url) {
        const QString host = url.host().toLower();
        const bool localHost = host == QStringLiteral("localhost")
            || host == QStringLiteral("127.0.0.1")
            || host == QStringLiteral("::1");
        return url.scheme() == QStringLiteral("https") || localHost;
    };
    if (!secureForCredentials(logifyUrl) || !secureForCredentials(reorderUrl)) {
        QMessageBox::warning(
            this, QStringLiteral("Secure connection required"),
            QStringLiteral("Remote environments must use HTTPS. Plain HTTP is allowed only for localhost development services."));
        return;
    }

    ApiEnvironment environment;
    environment.id = m_currentId;
    environment.name = m_name->text().trimmed();
    environment.reorderBaseUrl = reorderUrl;
    environment.logifyBaseUrl = logifyUrl;
    environment.countryCode = m_countryCode->text().trimmed().toUpper();
    if (!m_store->saveEnvironment(&environment)
        || !m_store->setSelectedEnvironmentId(environment.id)) {
        showStoreError(QStringLiteral("The environment could not be saved."));
        return;
    }

    reload(environment.id);
    emit environmentsChanged();
}

void EnvironmentDialog::removeEnvironment()
{
    if (!m_store || m_currentId <= 0) {
        return;
    }
    if (QMessageBox::question(
            this, QStringLiteral("Remove environment"),
            QStringLiteral("Remove this local environment configuration?"))
        != QMessageBox::Yes) {
        return;
    }
    if (!m_store->removeEnvironment(m_currentId)) {
        showStoreError(QStringLiteral("The environment could not be removed."));
        return;
    }
    reload();
    emit environmentsChanged();
}

void EnvironmentDialog::showStoreError(const QString& fallback)
{
    const QString detail = m_store ? m_store->lastError() : QString();
    QMessageBox::critical(this, QStringLiteral("Environment storage"),
                          detail.isEmpty() ? fallback : detail);
}
