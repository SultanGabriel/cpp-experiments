#pragma once

#include <QWidget>
#include <QString>

class QLabel;
class QPushButton;
class QVBoxLayout;

class TemplatePage : public QWidget {
    Q_OBJECT

public:
    TemplatePage(const QString& eyebrow,
                 const QString& title,
                 const QString& description,
                 QWidget* parent = nullptr);

    QVBoxLayout* contentLayout() const;
    void setNavigationState(bool hasPrevious,
                            bool hasNext,
                            const QString& pageIndicator);

signals:
    void backRequested();
    void previousRequested();
    void nextRequested();

private:
    QVBoxLayout* m_contentLayout = nullptr;
    QPushButton* m_previousButton = nullptr;
    QPushButton* m_nextButton = nullptr;
    QLabel* m_pageIndicator = nullptr;
};
