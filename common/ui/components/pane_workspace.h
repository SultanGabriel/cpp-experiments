#pragma once

#include <QByteArray>
#include <QHash>
#include <QMainWindow>
#include <QString>

class QDockWidget;
class QLabel;
class QMenu;
class QShowEvent;

// A scoped layout-laboratory workspace. The feature remains inside a
// top-level tab, while its internal panels can be moved, floated, tabified,
// closed, and restored without affecting the surrounding application.
class PaneWorkspace final : public QMainWindow {
    Q_OBJECT

public:
    explicit PaneWorkspace(QWidget* parent = nullptr);

    void setWorkspaceTitle(const QString& title, const QString& description = {});
    QWidget* addPane(const QString& id,
                     const QString& title,
                     QWidget* content,
                     Qt::DockWidgetArea area,
                     bool central = false,
                     bool canHide = true,
                     int minimumSize = 160,
                     int preferredSize = 0);
    void setPaneVisible(const QString& id, bool visible);
    bool isPaneVisible(const QString& id) const;
    void captureDefaultLayout();
    void resetLayout();

private:
    struct PaneEntry {
        QDockWidget* dock = nullptr;
        QWidget* content = nullptr;
        Qt::DockWidgetArea area = Qt::LeftDockWidgetArea;
        bool central = false;
        int minimumSize = 160;
        int preferredSize = 0;
    };

    void applyPreferredSizes();
    void syncViewActions();
    void showEvent(QShowEvent* event) override;

    QLabel* m_titleLabel = nullptr;
    QLabel* m_descriptionLabel = nullptr;
    QMenu* m_viewsMenu = nullptr;
    QWidget* m_centralPane = nullptr;
    QHash<QString, PaneEntry> m_panes;
    QByteArray m_defaultLayout;
    bool m_initialSizingApplied = false;
};
