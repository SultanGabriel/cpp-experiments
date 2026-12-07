#pragma once

#include <QWidget>
#include <QVector>
#include <QString>

struct FeatureDetailRow { QString label; QString value; QString source; };
struct FeatureDetailSection { QString title; QVector<FeatureDetailRow> rows; };

class QLabel;
class QTextEdit;
class QCheckBox;

class FeatureDetailsDock : public QWidget {
    Q_OBJECT

public:
    explicit FeatureDetailsDock(QWidget* parent = nullptr);

    void setTitleText(const QString& title);
    void setDetailsText(const QString& details);
    void clear();
    void setSections(const QVector<FeatureDetailSection>& sections);
signals:
    void followAircraftContextChanged(bool enabled);

private:
    QLabel* m_titleLabel = nullptr;
    QTextEdit* m_detailsText = nullptr;
    QCheckBox* m_followContext = nullptr;
};
