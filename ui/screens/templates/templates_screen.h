#pragma once

#include <QVector>
#include <QWidget>

class QStackedWidget;
class TemplatePage;

class TemplatesScreen : public QWidget {
    Q_OBJECT

public:
    explicit TemplatesScreen(QWidget* parent = nullptr);

signals:
    void menuRequested();

private:
    QWidget* makeGalleryPage();
    void openPage(int index);
    void showGallery();
    void updatePageNavigation();

private:
    QStackedWidget* m_templateStack = nullptr;
    QVector<TemplatePage*> m_pages;
    int m_currentPageIndex = -1;
};
