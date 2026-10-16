#pragma once

#include <QString>
#include <QWidget>

class QLabel;
class QPlainTextEdit;

class WorldBuilderImportListPanel final : public QWidget {
    Q_OBJECT

public:
    explicit WorldBuilderImportListPanel(QWidget* parent = nullptr);

    QString text() const;
    void setText(const QString& text);
    void clearText();
    void setStatusText(const QString& text);

signals:
    void fromSelectionRequested();
    void applyListRequested();
    void saveListRequested();
    void clearTextRequested();

private:
    QPlainTextEdit* m_editor = nullptr;
    QLabel* m_status = nullptr;
};
