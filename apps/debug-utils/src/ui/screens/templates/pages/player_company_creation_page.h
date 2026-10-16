#pragma once

#include "../template_page.h"

class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QStackedWidget;

class PlayerCompanyCreationPage : public TemplatePage {
    Q_OBJECT

public:
    explicit PlayerCompanyCreationPage(QWidget* parent = nullptr);

private:
    QWidget* makeWizardRail();
    QWidget* makePilotStep();
    QWidget* makeCompanyStep();
    QWidget* makeReviewStep();
    void showStep(int index);
    void updateWizardState();
    void updatePreview();

    QStackedWidget* m_stepStack = nullptr;
    QPushButton* m_previousButton = nullptr;
    QPushButton* m_nextButton = nullptr;
    QPushButton* m_companyLaterButton = nullptr;
    QPushButton* m_createMockSaveButton = nullptr;

    QLineEdit* m_firstName = nullptr;
    QLineEdit* m_lastName = nullptr;
    QLineEdit* m_callsign = nullptr;
    QComboBox* m_homeAirport = nullptr;
    QComboBox* m_experience = nullptr;

    QLineEdit* m_companyName = nullptr;
    QComboBox* m_companyType = nullptr;
    QComboBox* m_companyAirport = nullptr;
    QLineEdit* m_companySlogan = nullptr;

    QLabel* m_pilotPreview = nullptr;
    QLabel* m_reviewPilotPreview = nullptr;
    QLabel* m_companyPreview = nullptr;
    QLabel* m_companyState = nullptr;
    QLabel* m_mockSaveState = nullptr;
    QLabel* m_stepHint = nullptr;

    bool m_companyDeferred = false;
    int m_currentStep = 0;
};
