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
	Shortcut getShortcut(int shortcutID);
signals:
	void Activated(int AudioFileID);


private:
	// Прив'язка гарячої клавіші до ID аудіофайлу
	// int - це ідентифікатор по якій зареєстрована гаряча клавіша
	QHash<int, Shortcut> hotkeys;
	HWND hwnd;


private slots:
	void unregisterHotKeys();
	bool isRightModifiers(int hotkeyID);
};

