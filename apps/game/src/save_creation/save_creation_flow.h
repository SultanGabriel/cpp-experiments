#pragma once

#include "new_save_draft.h"

#include <QWidget>

class QLabel;
class QStackedWidget;
class AirportSelector;
class PlayerProfileEditor;
class CompanyProfileEditor;

class SaveCreationFlow final : public QWidget {
    Q_OBJECT

public:
    explicit SaveCreationFlow(QWidget* parent = nullptr);

    void reset();

signals:
    void cancelled();
    void saveCreated();

private:
    void goBack();
    void goNext();
    void showStep(int index);
    bool commitCurrentStep();
    void updateReview();

    NewSaveDraft m_draft;
    int m_step = 0;
    QStackedWidget* m_pages = nullptr;
    QLabel* m_stepLabel = nullptr;
    QLabel* m_status = nullptr;
    QLabel* m_review = nullptr;
    AirportSelector* m_airportSelector = nullptr;
    PlayerProfileEditor* m_playerEditor = nullptr;
    CompanyProfileEditor* m_companyEditor = nullptr;
};
