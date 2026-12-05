#pragma once

#include "application/page_id.h"
#include "domain/auth/auth_session.h"
#include "domain/catalog/product_record.h"

#include <QObject>
#include <QString>

#include <optional>

class ApplicationState final : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool authenticated READ isAuthenticated NOTIFY authenticationChanged)

public:
    enum class AuthenticationStatus {
        SignedOut,
        Authenticating,
        Authenticated,
    };
    Q_ENUM(AuthenticationStatus)

    explicit ApplicationState(QObject* parent = nullptr);

    PageId currentPage() const noexcept;
    AuthenticationStatus authenticationStatus() const noexcept;
    bool isAuthenticated() const noexcept;
    const AuthSession& session() const noexcept;
    const std::optional<ProductRecord>& selectedProduct() const noexcept;
    QString authenticationError() const;

    void beginAuthentication();
    void completeAuthentication(const AuthSession& session);
    void failAuthentication(const QString& message);
    void clearSession();
    void selectProduct(const ProductRecord& product);
    void clearSelectedProduct();

public slots:
    void setCurrentPage(PageId page);

signals:
    void currentPageChanged(PageId page);
    void authenticationChanged();
    void selectedProductChanged();

private:
    PageId m_currentPage = PageId::Dashboard;
    AuthenticationStatus m_authenticationStatus = AuthenticationStatus::SignedOut;
    AuthSession m_session;
    std::optional<ProductRecord> m_selectedProduct;
    QString m_authenticationError;
};
