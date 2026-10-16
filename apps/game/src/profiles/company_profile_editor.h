#pragma once

#include "save_creation/new_save_draft.h"

#include <QWidget>

class QLineEdit;
class QComboBox;

class CompanyProfileEditor final : public QWidget {
    Q_OBJECT

public:
    explicit CompanyProfileEditor(QWidget* parent = nullptr);

    CompanyProfile profile() const;
    void setProfile(const CompanyProfile& profile);
    void setHeadquartersAirport(const AirportOption& airport);
    bool isValid() const;

private:
    QLineEdit* m_name = nullptr;
    QLineEdit* m_shortName = nullptr;
    QComboBox* m_focus = nullptr;
    QLineEdit* m_headquarters = nullptr;
};
