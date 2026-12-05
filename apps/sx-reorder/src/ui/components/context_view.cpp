#include "context_view.h"

#include "application/application_state.h"

#include <QLabel>
#include <QVBoxLayout>

namespace {

struct PageContext {
    QString title;
    QString text;
};

PageContext contextFor(PageId page)
{
    switch (page) {
    case PageId::Dashboard:
        return {QStringLiteral("Operational overview"),
                QStringLiteral("Review server health, drafts, pending changes, and recent work before starting an operation.")};
    case PageId::ServerCatalog:
        return {QStringLiteral("Server record"),
                QStringLiteral("A selected server product will expose identifiers, supplier ownership, images, and edit history here.")};
    case PageId::ProductDetails:
        return {QStringLiteral("Complete product record"),
                QStringLiteral("This read-only view combines normalized catalog fields with every raw field returned by the API.")};
    case PageId::Imports:
        return {QStringLiteral("Import batch"),
                QStringLiteral("Select a batch to inspect its source file, parser result, validation summary, and ownership.")};
    case PageId::DraftItems:
        return {QStringLiteral("Draft inspector"),
                QStringLiteral("Draft fields, validation messages, and possible server matches belong in this contextual pane.")};
    case PageId::Changes:
        return {QStringLiteral("Change review"),
                QStringLiteral("Review field-level differences and approve creates or updates before anything reaches the server.")};
    case PageId::Suppliers:
        return {QStringLiteral("Supplier details"),
                QStringLiteral("Supplier identity, logistics centers, country coverage, and ownership details will appear here.")};
    case PageId::Activity:
        return {QStringLiteral("Operation details"),
                QStringLiteral("Select an operation to inspect its request summary, progress, warnings, failures, and retry options.")};
    case PageId::Settings:
        return {QStringLiteral("Session & safety"),
                QStringLiteral("Environment, authentication backend, and mutation safeguards are visible here before live integration.")};
    }
    return {};
}

} // namespace

ContextView::ContextView(ApplicationState* state, QWidget* parent)
    : QWidget(parent)
    , m_state(state)
{
    setObjectName(QStringLiteral("reorderContextView"));

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(8);

    auto* eyebrow = new QLabel(QStringLiteral("CONTEXT"), this);
    eyebrow->setObjectName(QStringLiteral("pageEyebrow"));
    m_contextTitle = new QLabel(this);
    m_contextTitle->setObjectName(QStringLiteral("sectionTitle"));
    m_contextText = new QLabel(this);
    m_contextText->setObjectName(QStringLiteral("mutedText"));
    m_contextText->setWordWrap(true);

    auto* sessionEyebrow = new QLabel(QStringLiteral("ACTIVE SESSION"), this);
    sessionEyebrow->setObjectName(QStringLiteral("pageEyebrow"));
    m_environment = new QLabel(this);
    m_environment->setObjectName(QStringLiteral("reorderContextValue"));
    m_environment->setWordWrap(true);

    layout->addWidget(eyebrow);
    layout->addWidget(m_contextTitle);
    layout->addWidget(m_contextText);
    layout->addSpacing(18);
    layout->addWidget(sessionEyebrow);
    layout->addWidget(m_environment);
    layout->addStretch();

    if (m_state) {
        connect(m_state, &ApplicationState::currentPageChanged,
                this, &ContextView::showPageContext);
        connect(m_state, &ApplicationState::authenticationChanged,
                this, &ContextView::refreshSession);
        showPageContext(m_state->currentPage());
        refreshSession();
    }
}

void ContextView::showPageContext(PageId page)
{
    const auto context = contextFor(page);
    m_contextTitle->setText(context.title);
    m_contextText->setText(context.text);
}

void ContextView::refreshSession()
{
    if (!m_state || !m_state->isAuthenticated()) {
        m_environment->setText(QStringLiteral("Signed out"));
        return;
    }

    m_environment->setText(
        QStringLiteral("%1\n%2")
            .arg(m_state->session().environment, m_state->session().email));
}
