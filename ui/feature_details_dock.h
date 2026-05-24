#pragma once

#include <QWidget>

class QLabel;
class QTextEdit;

class FeatureDetailsDock : public QWidget {
    Q_OBJECT

public:
    explicit FeatureDetailsDock(QWidget* parent = nullptr);

    void setTitleText(const QString& title);
    void setDetailsText(const QString& details);
    void clear();

private:
    QLabel* m_titleLabel = nullptr;
    QTextEdit* m_detailsText = nullptr;
};
