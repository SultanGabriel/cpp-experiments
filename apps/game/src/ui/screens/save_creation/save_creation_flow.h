#pragma once

#include "models/new_save_draft.h"
#include "world/world_database.h"
#include "world/world_repository.h"

#include <memory>
#include <QWidget>

class QLabel;
class QLineEdit;
class QStackedWidget;
class AirportSelector;
class PlayerProfileEditor;
class CompanyProfileEditor;

class SaveCreationFlow final : public QWidget {
    Q_OBJECT

public:
    explicit SaveCreationFlow(QWidget* parent = nullptr);
    ~SaveCreationFlow() override;

    void reset();

signals:
    void cancelled();
    void saveCreated(const QString& savePath);

private:
    void goBack();
    void goNext();
    void showStep(int index);
    bool commitCurrentStep();
    bool createSave();
    void updateReview();

    NewSaveDraft m_draft;
    int m_step = 0;
    QStackedWidget* m_pages = nullptr;
    QLabel* m_stepLabel = nullptr;
    QLabel* m_status = nullptr;
    QLabel* m_review = nullptr;
    QLineEdit* m_saveName = nullptr;
    AirportSelector* m_airportSelector = nullptr;
    PlayerProfileEditor* m_playerEditor = nullptr;
    CompanyProfileEditor* m_companyEditor = nullptr;
    WorldDatabase m_worldDatabase;
    std::unique_ptr<WorldRepository> m_worldRepository;
    WorldMetadata m_worldMetadata;
    QString m_worldError;
    QString m_createdSavePath;
};
