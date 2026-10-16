#pragma once

#include "save_creation/new_save_draft.h"

#include <QWidget>

class QLineEdit;
class QComboBox;

class PlayerProfileEditor final : public QWidget {
    Q_OBJECT

public:
    explicit PlayerProfileEditor(QWidget* parent = nullptr);

    PlayerProfile profile() const;
    void setProfile(const PlayerProfile& profile);
    bool isValid() const;

private:
    QLineEdit* m_name = nullptr;
    QLineEdit* m_callsign = nullptr;
    QComboBox* m_experience = nullptr;
};
