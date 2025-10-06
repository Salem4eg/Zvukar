#pragma once

#include <QObject>
#include <Windows.h>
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
	void registerHotKey(const Shortcut& shortcut, int AudioFileID);
	void setHWND(HWND hw);
signals:
	void Activated(int AudioFileID);


private:
	// Прив'язка гарячої клавіші до ID
	QHash<int, Shortcut> hotkeys;
	HWND hwnd;


private slots:
	quint32 getWindowsKey(Qt::Key key, bool isKeypadKeys);
	qint32 getWindowsModifiers(Qt::KeyboardModifiers modifiers);
	void unregisterHotKeys();
};

