#pragma once

#include <QObject>
#include <exception>
#include "SQLite/sqlite3.h"
#include "Structures.h"

class Database  : public QObject
{
	Q_OBJECT

public:
	Database(QObject *parent);
	~Database();

public slots:
	void saveAudioFiles(QList<AudioFile>& audioFiles);
	QList<AudioFile> loadAudioFiles();

	void removeAudioFile(QString filename);

private:
	sqlite3 * database;
};

