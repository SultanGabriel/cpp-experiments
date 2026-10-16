#include "player_profile_editor.h"

#include <QComboBox>
#include <QFormLayout>
#include <QLineEdit>

PlayerProfileEditor::PlayerProfileEditor(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QFormLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setHorizontalSpacing(16);
    layout->setVerticalSpacing(10);

    m_name = new QLineEdit(this);
    m_name->setPlaceholderText("e.g. Sultan Al-Rashid");
    m_callsign = new QLineEdit(this);
    m_callsign->setPlaceholderText("e.g. Sultan");
    m_experience = new QComboBox(this);
    m_experience->addItems({"New pilot", "Experienced pilot", "Veteran operator"});

    layout->addRow("Pilot name", m_name);
    layout->addRow("Callsign", m_callsign);
    layout->addRow("Experience", m_experience);
}

PlayerProfile PlayerProfileEditor::profile() const
{
    return {m_name->text().trimmed(), m_callsign->text().trimmed(), m_experience->currentText()};
}

void PlayerProfileEditor::setProfile(const PlayerProfile& profile)
{
    m_name->setText(profile.name);
    m_callsign->setText(profile.callsign);
    const int index = m_experience->findText(profile.experience);
    if (index >= 0) {
        m_experience->setCurrentIndex(index);
    }
}

bool PlayerProfileEditor::isValid() const
{
    return !m_name->text().trimmed().isEmpty()
        && !m_callsign->text().trimmed().isEmpty();
}
