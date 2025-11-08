#pragma once

#include <QObject>
#include <exception>
#include <QHash>
#include "SQLite/sqlite3.h"
#include "Structures.h"
#include <QJsonArray>
#include <QJsonDocument>

class Database  : public QObject
{
	Q_OBJECT

public:
	Database(QObject *parent);
	~Database();

public slots:
	void saveAudioFiles(const QList<AudioFile>& audioFiles);
	QList<AudioFile> loadAudioFiles();
	int containsAudioFile(QString filepath);
	void saveCatalogues(const QList<Catalogue>& catalogues);
	QList<Catalogue> loadCatalogues();
	void saveShortcuts(const QList<QHash<Shortcut, int>>& shortcuts);
	QList<QHash<Shortcut, int>> loadShortcuts();
	void saveChosenDevices(int microphoneIndex, int headphoneIndex);
	QPair<int,int> loadChosenDevices();

	// Повертає ідентифікатор при успішному результаті, або виняток при провалі
	int saveAudioFile(const AudioFile& audiofile);

	void removeAudioFile(int audioFileID);
private:
	sqlite3 * database;

private:
	void clearShortcuts();
	void clearCatalogues();
	void clearChosenDevices();

	void createAudioFilesTable();
	void createShortcutsTable();
	void createCataloguesTable();
	void createChosenDevicesTable();
};

