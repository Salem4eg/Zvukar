#pragma once

#include <QObject>
#include <QKeySequence>
#include <QHash>
#include <QAbstractNativeEventFilter>
#include <stdexcept>
#include "Structures.h"

class Hotkeys  : public QObject, public QAbstractNativeEventFilter
{
	Q_OBJECT
		
public:
	Hotkeys(QObject *parent);
	~Hotkeys();

	bool nativeEventFilter(const QByteArray& eventType, void * message, qintptr * result) override;

public slots:
	void registerHotKey(const Shortcut& shortcut, int audioFileID, int catalogue);
	void removeHotKey(int audioFileID, int catalogue);
	
	void setCatalogue(int catalogue);
	bool isCatalogueContainsShortcut(const Shortcut& shortcut, int catalogue);
	// Якщо гаряча клавіша відсутня, то поверне структуру, створену стандартним конструктором
	Shortcut getShortcut(int audioFileID, int catalogue);
	int getAudioFileID(const Shortcut &shortcut, int catalogue);

	QList<QHash<Shortcut, int>> getHotkeys();
	void loadHotKeys(const QList<QHash<Shortcut, int>>& hotkeys);
	void setHWND(HWND hw);

	void addCatalogue(int catalogueIndex);
	void removeCatalogue(int catalogue);

	void setTemporarilyDisabled(bool disabled);
signals:
	void Activated(int AudioFileID);


private:
	// Для реєстрації унікальних ідентифікаторів під час реєстрації гарячої клавіші
	int newHotkeyID;
	// Ідентифікатори гарячих клавіш
	QHash<Shortcut, int> IDbyHotkeys;
	QHash<int, Shortcut> hotkeysByID;
	// Скільки аудіо-файлів зареєстровано під цю гарячу клавішу
	// Потрібне для того, щоб знімати реєстрацію уже не потрібних гарячих клавіш
	QHash<Shortcut, int> hotkeysCounter;
	// Список каталогів, які зберігають гарячі клавіші, що зареєстровані в цьому каталозі, 
	// та ідентифікатори аудіо-файлів на які зареєстровані гарячі клавіші
	QList<QHash<Shortcut, int>> catalogues;
	QList<QHash<int, Shortcut>> shortcutsByAudioFileID;

	int currentCatalogue;

	HWND hwnd;

	bool isTemporarilyDisabled;

private slots:
	void unregisterHotKeys();
	void registerAllHotkeys();
	bool isRightModifiers(const Shortcut & shortcut);
};

