#pragma once

#include "models/new_save_draft.h"
#include "save_types.h"
#include "world/world_types.h"

#include <QSqlDatabase>

class SaveRepository final {
public:
    // The repository borrows the SaveDatabase connection.
    explicit SaveRepository(QSqlDatabase database);

    bool createFromDraft(const NewSaveDraft& draft,
                         const WorldMetadata& world,
                         const QString& gameVersion,
                         QString* error = nullptr);

    // Used after creation and when opening a save to verify that the v0.1.0
    // foundation exists as one complete initial state.
    bool validateInitialState(QString* error = nullptr) const;

    bool loadSummary(SaveSummary& summary, QString* error = nullptr) const;
    bool markLastPlayed(QString* error = nullptr) const;

private:
    QSqlDatabase m_database;
};
