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
	void registerHotKey(const Shortcut& shortcut);
	void removeHotkey(int shortcutID);
	void setHWND(HWND hw);
	QList<Shortcut> getHotkeys();
	void setCatalogue(int catalogue);
	// Перевірка, чи каталог ще немає такої гарячої клавіші
	bool isCatalogueContainsShortcut(const Shortcut& shortcut);
signals:
	void Activated(int AudioFileID);


private:
	// Для реєстрації унікальних ідентифікаторів під час реєстрації гарячої клавіші
	int newHotkeyID;
	// Ідентифікатори гарячих клавіш
	QHash<Shortcut, int> hotkeysID;
	// Скільки аудіо-файлів зареєстровано під цю гарячу клавішу
	// Потрібне для того, щоб знімати реєстрацію уже не потрібних гарячих клавіш
	QHash<Shortcut, int> hotkeysCounter;
	// Список каталогів, які зберігають гарячі клавіші, що зареєстровані в цьому каталозі, 
	// та ідентифікатори аудіо-файлів на які зареєстровані гарячі клавіші
	QList<QHash<Shortcut, int>> catalogues;
	QList<QHash<int, Shortcut>> shortcutsByAudioFileID;

	int currentCatalogue;

	HWND hwnd;

private slots:
	void unregisterHotKeys();
	bool isRightModifiers(const Shortcut & shortcut);
	bool isCurrentCatalogue(int shortcutID);
	int GetCatalogueFromShortcut(int shortcutID);
	int getAudioFileIDFromShortcut(int shortcutID);
	void removeAudioFileFromHotkey(int audioFileID);
};

