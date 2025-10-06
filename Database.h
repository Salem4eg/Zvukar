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
	void saveAudioFiles(QHash<int, AudioFile>& audioFiles);
	QHash<int, AudioFile> loadAudioFiles();

	void removeAudioFile(int audioFileID);
private:
	sqlite3 * database;
};

