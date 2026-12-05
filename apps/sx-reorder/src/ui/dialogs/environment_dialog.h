#pragma once

#include <QDialog>

class EnvironmentStore;
class QLineEdit;
class QListWidget;
class QPushButton;

class EnvironmentDialog final : public QDialog {
    Q_OBJECT

public:
    explicit EnvironmentDialog(EnvironmentStore* store,
                               QWidget* parent = nullptr);

signals:
    void environmentsChanged();

private:
    void reload(qint64 selectedId = 0);
    void showEnvironment(qint64 id);
    void beginNewEnvironment();
    void saveEnvironment();
    void removeEnvironment();
    void showStoreError(const QString& fallback);

    EnvironmentStore* m_store = nullptr;
    QListWidget* m_environments = nullptr;
    QLineEdit* m_name = nullptr;
    QLineEdit* m_reorderUrl = nullptr;
    QLineEdit* m_logifyUrl = nullptr;
    QLineEdit* m_countryCode = nullptr;
    QPushButton* m_remove = nullptr;
    qint64 m_currentId = 0;
};
