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

private:
    QSqlDatabase m_database;
};
