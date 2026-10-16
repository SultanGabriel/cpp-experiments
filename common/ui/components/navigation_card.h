#pragma once

#include <QFrame>
#include <QString>

class NavigationCard : public QFrame {
    Q_OBJECT

public:
    NavigationCard(const QString& eyebrow,
                   const QString& title,
                   const QString& description,
                   const QString& actionText,
                   QWidget* parent = nullptr);

signals:
    void activated();
};
