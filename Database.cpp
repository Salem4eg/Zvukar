#include "Database.h"

Database::Database(QObject *parent)
	: QObject(parent)
{
	sqlite3_open("database.db", &database);

	const char * openDatabasequery = "CREATE TABLE IF NOT EXISTS AudioFile"
		"(id INTEGER PRIMARY KEY AUTOINCREMENT,"
		"filepath TEXT UNIQUE, "
		"volume INTEGER);";

	char * errorMessage = nullptr;
	int result = SQLITE_OK;

	result = sqlite3_exec(database, openDatabasequery, nullptr, nullptr, &errorMessage);

	if (result != SQLITE_OK)
		throw std::runtime_error(errorMessage);
}

Database::~Database()
{
	sqlite3_close(database);
}

void Database::saveAudioFiles(QList<AudioFile>& audioFiles)
{
	const char * saveAudioFilesQuery = "INSERT OR REPLACE INTO AudioFile (filepath, volume) VALUES (?,?);";
	sqlite3_stmt * statement = nullptr;

	sqlite3_prepare(database, saveAudioFilesQuery, -1, &statement, nullptr);

	for (auto& audioFile : audioFiles)
	{
		sqlite3_bind_text(statement, 1, audioFile.filepath.toStdString().c_str(), -1, SQLITE_TRANSIENT);
		sqlite3_bind_int(statement, 2, audioFile.volume);

		sqlite3_step(statement);
		sqlite3_reset(statement);
		sqlite3_clear_bindings(statement);
	}

	sqlite3_finalize(statement);
}

QList<AudioFile> Database::loadAudioFiles()
{
	QList<AudioFile> audioFiles;

	const char * loadFilesQuery = "SELECT filepath, volume FROM AudioFile;";

	sqlite3_stmt * statement = nullptr;

	sqlite3_prepare(database, loadFilesQuery, -1, &statement, nullptr);

	while (sqlite3_step(statement) == SQLITE_ROW)
	{
		AudioFile file;
		file.filepath = reinterpret_cast<const char *>(sqlite3_column_text(statement, 0));
		file.volume = sqlite3_column_int(statement, 1);

		audioFiles.push_back(file);
	}

	sqlite3_finalize(statement);

	return audioFiles;
}

void Database::removeAudioFile(QString filepath)
{
	const char * removeAudioQuery = "DELETE FROM AudioFile WHERE filepath = ?;";
	sqlite3_stmt * stmt = nullptr;

	if (sqlite3_prepare_v2(database, removeAudioQuery, -1, &stmt, nullptr) != SQLITE_OK)
	{
		throw std::runtime_error("Не вдалося підготувати запит");
	}

	sqlite3_bind_text(stmt, 1, filepath.toUtf8().constData(), -1, SQLITE_TRANSIENT);

	if (sqlite3_step(stmt) != SQLITE_DONE)
	{
		sqlite3_finalize(stmt);
		throw std::runtime_error("Не вдалося видалити запис");
	}

	sqlite3_finalize(stmt);
}