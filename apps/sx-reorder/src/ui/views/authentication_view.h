#pragma once

#include <QWidget>

class ApplicationState;
class EnvironmentStore;
class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;

class AuthenticationView final : public QWidget {
    Q_OBJECT

public:
    explicit AuthenticationView(ApplicationState* state,
                                EnvironmentStore* environmentStore,
                                QWidget* parent = nullptr);

public slots:
    void reloadEnvironments();

signals:
    void signInRequested(const QString& email,
                         const QString& password,
                         qint64 environmentId);

private:
    void submit();
    void refresh();
    void configureEnvironments();

    ApplicationState* m_state = nullptr;
    EnvironmentStore* m_environmentStore = nullptr;
    QLineEdit* m_email = nullptr;
    QLineEdit* m_password = nullptr;
    QComboBox* m_environment = nullptr;
    QPushButton* m_configureEnvironments = nullptr;
    QPushButton* m_signIn = nullptr;
    QLabel* m_status = nullptr;
};
