#include "company_profile_editor.h"

#include <QComboBox>
#include <QFormLayout>
#include <QLineEdit>

CompanyProfileEditor::CompanyProfileEditor(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QFormLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setHorizontalSpacing(16);
    layout->setVerticalSpacing(10);

    m_name = new QLineEdit(this);
    m_name->setPlaceholderText("e.g. Meridian Freight");
    m_shortName = new QLineEdit(this);
    m_shortName->setPlaceholderText("e.g. MFD");
    m_focus = new QComboBox(this);
    m_focus->addItems({"Regional freight", "Passenger charter", "Express logistics", "Special operations"});
    m_headquarters = new QLineEdit(this);
    m_headquarters->setReadOnly(true);
    m_headquarters->setPlaceholderText("Chosen in the world step");

    layout->addRow("Company name", m_name);
    layout->addRow("Short name", m_shortName);
    layout->addRow("Business focus", m_focus);
    layout->addRow("Headquarters", m_headquarters);
}

CompanyProfile CompanyProfileEditor::profile() const
{
    return {m_name->text().trimmed(), m_shortName->text().trimmed(),
            m_focus->currentText(), m_headquarters->text().trimmed()};
}

void CompanyProfileEditor::setProfile(const CompanyProfile& profile)
{
    m_name->setText(profile.name);
    m_shortName->setText(profile.shortName);
    m_headquarters->setText(profile.headquartersAirport);
    const int index = m_focus->findText(profile.focus);
    if (index >= 0) {
        m_focus->setCurrentIndex(index);
    }
}

void CompanyProfileEditor::setHeadquartersAirport(const AirportOption& airport)
{
    m_headquarters->setText(airport.ident + " · " + airport.name);
}

bool CompanyProfileEditor::isValid() const
{
    return !m_name->text().trimmed().isEmpty()
        && !m_shortName->text().trimmed().isEmpty()
        && !m_headquarters->text().trimmed().isEmpty();
}
