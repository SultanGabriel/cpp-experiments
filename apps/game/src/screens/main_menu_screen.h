#pragma once

#include <QWidget>

class MainMenuScreen final : public QWidget {
    Q_OBJECT

public:
    explicit MainMenuScreen(QWidget* parent = nullptr);

signals:
    void newGameRequested();
};
