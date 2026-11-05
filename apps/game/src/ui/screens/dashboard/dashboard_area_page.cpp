#include "dashboard_area_page.h"

#include "dashboard_module_page.h"

#include <QButtonGroup>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

#include <utility>

DashboardAreaPage::DashboardAreaPage(QString title,
                                     QString subtitle,
                                     QVector<DashboardSubpage> subpages,
                                     QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(16, 16, 16, 16);
    root->setSpacing(12);

    auto* titleLabel = new QLabel(std::move(title), this);
    titleLabel->setObjectName("pageTitle");
    auto* subtitleLabel = new QLabel(std::move(subtitle), this);
    subtitleLabel->setObjectName("pageSubtitle");
    subtitleLabel->setWordWrap(true);
    root->addWidget(titleLabel);
    root->addWidget(subtitleLabel);

    auto* navigation = new QHBoxLayout();
    navigation->setSpacing(6);
    m_navigation = new QButtonGroup(this);
    m_navigation->setExclusive(true);

    for (int index = 0; index < subpages.size(); ++index) {
        auto* button = new QPushButton(subpages.at(index).title, this);
        button->setObjectName("dashboardSubnavButton");
        button->setCheckable(true);
        m_navigation->addButton(button, index);
        navigation->addWidget(button);
    }
    navigation->addStretch();
    root->addLayout(navigation);

    m_pages = new QStackedWidget(this);
    m_pages->setObjectName("dashboardAreaPages");
    for (const DashboardSubpage& subpage : subpages) {
        QWidget* page = subpage.factory
            ? subpage.factory(m_pages)
            : new DashboardModulePage(subpage.title, subpage.subtitle, m_pages);
        m_pages->addWidget(page);
    }
    root->addWidget(m_pages, 1);

    connect(m_navigation, &QButtonGroup::idClicked,
            m_pages, &QStackedWidget::setCurrentIndex);
    if (!subpages.isEmpty()) {
        m_navigation->button(0)->setChecked(true);
    }
}
