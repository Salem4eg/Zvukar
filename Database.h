#pragma once

#include <QObject>
#include <exception>
#include <QHash>
#include "SQLite/sqlite3.h"
#include "Structures.h"

class Database  : public QObject
{
	Q_OBJECT

public:
	Database(QObject *parent);
	~Database();

public slots:
	void saveAudioFiles(const QList<AudioFile>& audioFiles);
	QList<AudioFile> loadAudioFiles();
	void saveShortcuts(const QList<QHash<Shortcut, int>>& shortcuts);
	QList<QHash<Shortcut, int>> loadShortcuts();

	// Повертає ідентифікатор при успішному результаті, або виняток при провалі
	int saveAudioFile(const AudioFile& audiofile);

	void removeAudioFile(int audioFileID);
private:
	sqlite3 * database;

private:
	void clearShortcuts();
};

