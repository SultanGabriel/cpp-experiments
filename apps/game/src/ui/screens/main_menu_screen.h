#pragma once

#include <QString>
#include <QWidget>

class QLabel;
class QButtonGroup;
class QGridLayout;
class QPushButton;
class QScrollArea;
class QWidget;

class MainMenuScreen final : public QWidget {
    Q_OBJECT

public:
    explicit MainMenuScreen(QWidget* parent = nullptr);

    void refreshSaves();

signals:
    void newGameRequested();
    void loadSaveRequested(const QString& savePath);

private:
    void clearSaveGrid();
    void addNewGameCard();
    void addSaveCard(const QString& filePath,
                     const QString& title,
                     const QString& details,
                     const QString& tooltip,
                     bool available);
    void loadSelectedSave();

    QScrollArea* m_saveScrollArea = nullptr;
    QWidget* m_saveGridHost = nullptr;
    QGridLayout* m_saveGrid = nullptr;
    QButtonGroup* m_saveGroup = nullptr;
    QPushButton* m_loadButton = nullptr;
    QLabel* m_saveStatus = nullptr;
    QString m_selectedSavePath;
};
