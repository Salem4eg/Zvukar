#include "Database.h"

Database::Database(QObject *parent)
	: QObject(parent)
{
	sqlite3_open("database.db", &database);

	createAudioFilesTable();
	createShortcutsTable();
	createCataloguesTable();
}

Database::~Database()
{
	sqlite3_close(database);
}

void Database::saveAudioFiles(const QList<AudioFile>& audioFiles)
{
	const char * saveAudioFilesQuery = "INSERT OR REPLACE INTO AudioFile (id, filepath, volume) VALUES (?,?,?);";
	sqlite3_stmt * statement = nullptr;

	sqlite3_prepare(database, saveAudioFilesQuery, -1, &statement, nullptr);

	for (auto& audioFile : audioFiles)
	{
		sqlite3_bind_int(statement, 1, audioFile.id);
		sqlite3_bind_text(statement, 2, audioFile.filepath.toStdString().c_str(), -1, SQLITE_TRANSIENT);
		sqlite3_bind_int(statement, 3, audioFile.volume);

		sqlite3_step(statement);
		sqlite3_reset(statement);
		sqlite3_clear_bindings(statement);
	}

	sqlite3_finalize(statement);
}

QList<AudioFile> Database::loadAudioFiles()
{
	QList<AudioFile> audioFiles;

	const char * loadFilesQuery = "SELECT id, filepath, volume FROM AudioFile;";

	sqlite3_stmt * statement = nullptr;

	sqlite3_prepare_v2(database, loadFilesQuery, -1, &statement, nullptr);

	while (sqlite3_step(statement) == SQLITE_ROW)
	{
		int id = sqlite3_column_int(statement, 0);
		auto filepath = reinterpret_cast<const char *>(sqlite3_column_text(statement, 1));
		int volume = sqlite3_column_int(statement, 2);

		audioFiles.emplace_back(id, filepath, volume);
	}

	sqlite3_finalize(statement);

	return audioFiles;
}

int Database::containsAudioFile(QString filepath)
{
	sqlite3_stmt * statement = nullptr;

	const char * checkQuery = "SELECT id FROM AudioFile WHERE filepath = ?;";

	int result = sqlite3_prepare_v2(database, checkQuery, -1, &statement, nullptr);

	if (result != SQLITE_OK)
		throw std::runtime_error(sqlite3_errmsg(database));

	sqlite3_bind_text(statement, 1, filepath.toStdString().c_str(), -1, SQLITE_TRANSIENT);

	result = sqlite3_step(statement);

	int audioFileID = -1;

	if (result == SQLITE_ROW)
		audioFileID = sqlite3_column_int(statement, 0);

	sqlite3_finalize(statement);

	return audioFileID;
}

void Database::saveCatalogues(const QList<QList<int>> & catalogues)
{
	clearCatalogues();

	sqlite3_exec(database, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr);

	const char * saveCataloguesQuery = "INSERT INTO Catalogues (id, audioIDs) VALUES (?,?);";
	sqlite3_stmt * statement = nullptr;

	int result = sqlite3_prepare(database, saveCataloguesQuery, -1, &statement, nullptr);

	if (result != SQLITE_OK)
		throw std::runtime_error(sqlite3_errmsg(database));

	for (int catalogueIndex = 0; catalogueIndex < catalogues.size(); catalogueIndex++)
	{
		QJsonArray audioFiles;
		
		for (int audioFileID : catalogues[catalogueIndex])
			audioFiles.push_back(audioFileID);

		if (audioFiles.isEmpty())
			continue;

		QString json = QJsonDocument(audioFiles).toJson(QJsonDocument::Compact);

		sqlite3_bind_int(statement, 1, catalogueIndex);
		sqlite3_bind_text(statement, 2, json.toStdString().c_str(), -1, SQLITE_TRANSIENT);

		int stepResult = sqlite3_step(statement);

		if (stepResult != SQLITE_DONE)
			throw std::runtime_error(sqlite3_errmsg(database));

		sqlite3_reset(statement);
		sqlite3_clear_bindings(statement);
	}

	sqlite3_finalize(statement);

	sqlite3_exec(database, "COMMIT;", nullptr, nullptr, nullptr);
}

QList<QList<int>> Database::loadCatalogues()
{
	QList<QList<int>> result;

	const char * queryText = "SELECT audioIDs FROM Catalogues ORDER BY id;";
	sqlite3_stmt * statement = nullptr;

	if (sqlite3_prepare(database, queryText, -1, &statement, nullptr) != SQLITE_OK)
		throw std::runtime_error(sqlite3_errmsg(database));

	while (sqlite3_step(statement) == SQLITE_ROW)
	{
		QString json = reinterpret_cast<const char *>(sqlite3_column_text(statement, 0));
		QJsonDocument doc = QJsonDocument::fromJson(json.toUtf8());
		QJsonArray array = doc.array();

		QList<int> catalogue;
		for (auto value : array)
			catalogue.append(value.toInt());

		result.append(catalogue);
	}

	sqlite3_finalize(statement);
	return result;
}

void Database::saveShortcuts(const QList<QHash<Shortcut, int>>& shortcuts)
{
	clearShortcuts();

	const char * saveShortcutsQuery = 
		"INSERT INTO Shortcut "
		"(catalogue, audioFileID, virtualKey, modifiers, qtKey, qtModifiers, isRightCtrlPressed, isRightShiftPressed, isRightAltPressed)"
		"VALUES(?, ?, ?, ?, ?, ?, ?, ?, ?); ";
	sqlite3_stmt * statement = nullptr;

	sqlite3_prepare_v2(database, saveShortcutsQuery, -1, &statement, nullptr);

	int catalogueIndex = 0;

	for (const auto & catalogue : shortcuts)
	{
		for (const auto & shortcut : catalogue.keys())
		{
			int audioFileID = catalogue[shortcut];

			sqlite3_bind_int(statement, 1, catalogueIndex);
			sqlite3_bind_int(statement, 2, audioFileID);
			sqlite3_bind_int(statement, 3, shortcut.virtualKey);
			sqlite3_bind_int(statement, 4, shortcut.modifiers);
			sqlite3_bind_int(statement, 5, shortcut.qtKey);
			sqlite3_bind_int(statement, 6, shortcut.qtModifiers);
			sqlite3_bind_int(statement, 7, shortcut.isRightCtrlPressed);
			sqlite3_bind_int(statement, 8, shortcut.isRightShiftPressed);
			sqlite3_bind_int(statement, 9, shortcut.isRightAltPressed);

			sqlite3_step(statement);
			sqlite3_reset(statement);
			sqlite3_clear_bindings(statement);
		}
		catalogueIndex++;
	}

	sqlite3_finalize(statement);
}

QList<QHash<Shortcut, int>> Database::loadShortcuts()
{
	QList<QHash<Shortcut, int>> catalogues;

	const char * loadShortcutsQuery = "SELECT * FROM Shortcut ORDER BY catalogue ASC;";

	sqlite3_stmt * statement = nullptr;

	sqlite3_prepare(database, loadShortcutsQuery, -1, &statement, nullptr);

	while (sqlite3_step(statement) == SQLITE_ROW)
	{
		Shortcut shortcut;

		int catalogueIndex = sqlite3_column_int(statement, 0);
		int audioFileID = sqlite3_column_int(statement, 1);
		shortcut.virtualKey = sqlite3_column_int(statement, 2);
		shortcut.modifiers = sqlite3_column_int(statement, 3);
		shortcut.qtKey = static_cast<Qt::Key>(sqlite3_column_int(statement, 4));
		shortcut.qtModifiers = static_cast<Qt::KeyboardModifiers>(sqlite3_column_int(statement, 5));
		shortcut.isRightCtrlPressed = sqlite3_column_int(statement, 6) != 0;
		shortcut.isRightShiftPressed = sqlite3_column_int(statement, 7) != 0;
		shortcut.isRightAltPressed = sqlite3_column_int(statement, 8) != 0;

		// Якщо каталог уже створено
		if (catalogues.size() > catalogueIndex)
		{
			catalogues[catalogueIndex].insert(shortcut, audioFileID);
		}
		else
		{
			QHash<Shortcut, int> catalogue;

			catalogue.insert(shortcut, audioFileID);

			catalogues.push_back(catalogue);
		}
	}

	sqlite3_finalize(statement);

	return catalogues;
}


int Database::saveAudioFile(const AudioFile & audiofile)
{
	const char * saveAudioFileQuery = "INSERT INTO AudioFile (filepath, volume) VALUES (?,?);";
	sqlite3_stmt * statement = nullptr;
	int result = SQLITE_OK;

	result = sqlite3_prepare(database, saveAudioFileQuery, -1, &statement, nullptr);

	if (result != SQLITE_OK)
		throw std::runtime_error(sqlite3_errmsg(database));

	sqlite3_bind_text(statement, 1, audiofile.filepath.toStdString().c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(statement, 2, audiofile.volume);

	result = sqlite3_step(statement);

	if (result != SQLITE_DONE)
		throw std::runtime_error(sqlite3_errmsg(database));

	sqlite3_finalize(statement);

	int newID = sqlite3_last_insert_rowid(database);

	return newID;
}

void Database::removeAudioFile(int audioFileID)
{
	const char * removeAudioQuery = "DELETE FROM AudioFile WHERE id = ?;";
	sqlite3_stmt * stmt = nullptr;

	if (sqlite3_prepare_v2(database, removeAudioQuery, -1, &stmt, nullptr) != SQLITE_OK)
	{
		throw std::runtime_error("Не вдалося підготувати запит");
	}

	sqlite3_bind_int(stmt, 1, audioFileID);

	if (sqlite3_step(stmt) != SQLITE_DONE)
	{
		sqlite3_finalize(stmt);
		throw std::runtime_error("Не вдалося видалити запис");
	}

	sqlite3_finalize(stmt);
}

void Database::clearShortcuts()
{
	const char * clearShortcutsQuery = "DELETE FROM Shortcut;";

	sqlite3_exec(database, clearShortcutsQuery, nullptr, nullptr, nullptr);
}

void Database::clearCatalogues()
{
	const char * clearCataloguesQuery = "DELETE FROM Catalogues;";

	sqlite3_exec(database, clearCataloguesQuery, nullptr, nullptr, nullptr);
}

void Database::createAudioFilesTable()
{
	const char * openDatabasequery = "CREATE TABLE IF NOT EXISTS AudioFile"
		"(id INTEGER PRIMARY KEY AUTOINCREMENT,"
		"filepath TEXT UNIQUE, "
		"volume INTEGER);";

	char * errorMessage = nullptr;
	int result = sqlite3_exec(database, openDatabasequery, nullptr, nullptr, &errorMessage);

	if (result != SQLITE_OK)
		throw std::runtime_error(errorMessage);
}

void Database::createShortcutsTable()
{
	const char * createShortcutTable = "CREATE TABLE IF NOT EXISTS Shortcut"
		"(catalogue INTEGER,"
		"audioFileID INTEGER,"
		"virtualKey INTEGER,"
		"modifiers INTEGER,"
		"qtKey INTEGER,"
		"qtModifiers INTEGER,"
		"isRightCtrlPressed BOOLEAN,"
		"isRightShiftPressed BOOLEAN,"
		"isRightAltPressed BOOLEAN);";

	char * errorMessage = nullptr;
	int result = sqlite3_exec(database, createShortcutTable, nullptr, nullptr, &errorMessage);

	if (result != SQLITE_OK)
		throw std::runtime_error(errorMessage);
}

void Database::createCataloguesTable()
{
	const char * createCataloguesTable = "CREATE TABLE IF NOT EXISTS Catalogues"
		"(id INTEGER,"
		"audioIDs TEXT); ";

	char * errorMessage = nullptr;
	int result = sqlite3_exec(database, createCataloguesTable, nullptr, nullptr, &errorMessage);

	if (result != SQLITE_OK)
		throw std::runtime_error(errorMessage);
}
