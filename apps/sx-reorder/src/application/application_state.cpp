#include "application_state.h"

ApplicationState::ApplicationState(QObject* parent)
    : QObject(parent)
{
}

PageId ApplicationState::currentPage() const noexcept
{
    return m_currentPage;
}

ApplicationState::AuthenticationStatus ApplicationState::authenticationStatus() const noexcept
{
    return m_authenticationStatus;
}

bool ApplicationState::isAuthenticated() const noexcept
{
    return m_authenticationStatus == AuthenticationStatus::Authenticated;
}

const AuthSession& ApplicationState::session() const noexcept
{
    return m_session;
}

const std::optional<ProductRecord>& ApplicationState::selectedProduct() const noexcept
{
    return m_selectedProduct;
}

QString ApplicationState::authenticationError() const
{
    return m_authenticationError;
}

void ApplicationState::beginAuthentication()
{
    m_authenticationStatus = AuthenticationStatus::Authenticating;
    m_authenticationError.clear();
    emit authenticationChanged();
}

void ApplicationState::completeAuthentication(const AuthSession& session)
{
    m_session = session;
    m_authenticationStatus = AuthenticationStatus::Authenticated;
    m_authenticationError.clear();
    emit authenticationChanged();
}

void ApplicationState::failAuthentication(const QString& message)
{
    m_session = {};
    m_authenticationStatus = AuthenticationStatus::SignedOut;
    m_authenticationError = message;
    emit authenticationChanged();
}

void ApplicationState::clearSession()
{
    m_session = {};
    m_authenticationStatus = AuthenticationStatus::SignedOut;
    m_authenticationError.clear();
    clearSelectedProduct();
    setCurrentPage(PageId::Dashboard);
    emit authenticationChanged();
}

void ApplicationState::selectProduct(const ProductRecord& product)
{
    m_selectedProduct = product;
    emit selectedProductChanged();
}

void ApplicationState::clearSelectedProduct()
{
    if (!m_selectedProduct.has_value()) {
        return;
    }
    m_selectedProduct.reset();
    emit selectedProductChanged();
}

void ApplicationState::setCurrentPage(PageId page)
{
    if (m_currentPage == page) {
        return;
    }

    m_currentPage = page;
    emit currentPageChanged(m_currentPage);
}
