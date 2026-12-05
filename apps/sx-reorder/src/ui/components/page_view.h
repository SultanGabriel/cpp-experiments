#pragma once

#include <QString>
#include <QWidget>

class QHBoxLayout;
class QVBoxLayout;

class PageView : public QWidget {
public:
    explicit PageView(const QString& eyebrow,
                      const QString& title,
                      const QString& description,
                      QWidget* parent = nullptr);

    QVBoxLayout* contentLayout() const noexcept;
    QHBoxLayout* actionsLayout() const noexcept;

private:
    QVBoxLayout* m_contentLayout = nullptr;
    QHBoxLayout* m_actionsLayout = nullptr;
};
