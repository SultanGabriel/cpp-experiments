#pragma once

#include <QString>

class QSqlDatabase;
class SqliteDatabase;

class SaveDatabase final {
public:
    SaveDatabase();
    ~SaveDatabase();

    SaveDatabase(const SaveDatabase&) = delete;
    SaveDatabase& operator=(const SaveDatabase&) = delete;

    // Creates a new save file and refuses to overwrite an existing file.
    bool create(const QString& path, QString* error = nullptr);

    // Opens an existing save or creates a missing file, then runs migrations.
    bool open(const QString& path, QString* error = nullptr);

    // Opens only an existing save. Loading must never create a new file when
    // the selected path is wrong or has been removed.
    bool openExisting(const QString& path, QString* error = nullptr);
    void close();

    bool isOpen() const;
    QSqlDatabase database() const;
    QString path() const;
    int schemaVersion(QString* error = nullptr) const;
    bool validate(QString* error = nullptr) const;
    bool validateWorldBinding(const QString& worldId,
                             const QString& worldContentVersion,
                             QString* error = nullptr) const;

    static QString defaultSaveDirectory();

private:
    bool ensureSchema(QString* error);
    bool migrateFromEmpty(QString* error);
    bool validateSchema(QString* error) const;

    SqliteDatabase* m_database = nullptr;
    QString m_path;
};
