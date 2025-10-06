#include "Hotkeys.h"

Hotkeys::Hotkeys(QObject *parent)
	: QObject(parent)
{}

Hotkeys::~Hotkeys()
{
	unregisterHotKeys();
}

bool Hotkeys::nativeEventFilter(const QByteArray & eventType, void * message, qintptr * result)
{
    if (eventType == "windows_generic_MSG" || eventType == "windows_dispatcher_MSG")
    {
        MSG * msg = static_cast<MSG *>(message);
        if (msg->message == WM_HOTKEY)
        {
            int hotkeyID = msg->wParam;
            emit Activated(hotkeyID);

			if (result)
				*result = 0;
            return true;
        }
    }
    return false;
}

void Hotkeys::setHWND(HWND hw)
{
	hwnd = hw;
}

quint32 Hotkeys::getWindowsKey(Qt::Key key, bool isKeypadKeys)
{
    quint32 windowsKey = -1;

    if (key >= Qt::Key_A || key <= Qt::Key_Z)
        windowsKey = key - Qt::Key_A + 'A';

    if (key >= Qt::Key_F1 || key <= Qt::Key_F24)
        windowsKey = key - Qt::Key_F1 + VK_F1;
	
    if (key >= Qt::Key_0 || key <= Qt::Key_9)
    {
        if (isKeypadKeys)
            windowsKey = key - Qt::Key_0 + VK_NUMPAD0;
        else
            windowsKey = key - Qt::Key_0 + '0';
    }

	switch (key)
	{
	case Qt::Key_Escape:
		return VK_ESCAPE;
	case Qt::Key_Tab:
	case Qt::Key_Backtab:
		return VK_TAB;
	case Qt::Key_Backspace:
		return VK_BACK;
	case Qt::Key_Return:
	case Qt::Key_Enter:
		return VK_RETURN;
	case Qt::Key_Insert:
		return VK_INSERT;
	case Qt::Key_Delete:
		return VK_DELETE;
	case Qt::Key_Pause:
		return VK_PAUSE;
	case Qt::Key_Print:
		return VK_PRINT;
	case Qt::Key_Clear:
		return VK_CLEAR;
	case Qt::Key_Home:
		return VK_HOME;
	case Qt::Key_End:
		return VK_END;
	case Qt::Key_Left:
		return VK_LEFT;
	case Qt::Key_Up:
		return VK_UP;
	case Qt::Key_Right:
		return VK_RIGHT;
	case Qt::Key_Down:
		return VK_DOWN;
	case Qt::Key_PageUp:
		return VK_PRIOR;
	case Qt::Key_PageDown:
		return VK_NEXT;
	case Qt::Key_CapsLock:
		return VK_CAPITAL;
	case Qt::Key_NumLock:
		return VK_NUMLOCK;
	case Qt::Key_ScrollLock:
		return VK_SCROLL;
	}

	return windowsKey;
}

qint32 Hotkeys::getWindowsModifiers(Qt::KeyboardModifiers modifiers)
{
    quint32 windowsModifiers = 0;

    if (modifiers.testFlag(Qt::ShiftModifier))   windowsModifiers |= MOD_SHIFT;
    if (modifiers.testFlag(Qt::ControlModifier)) windowsModifiers |= MOD_CONTROL;
    if (modifiers.testFlag(Qt::AltModifier))     windowsModifiers |= MOD_ALT;
    if (modifiers.testFlag(Qt::MetaModifier))    windowsModifiers |= MOD_WIN;

    return windowsModifiers;
}

void Hotkeys::unregisterHotKeys()
{
	for (int id : hotkeys.keys())
		UnregisterHotKey(hwnd, id);
}

void Hotkeys::registerHotKey(const Shortcut& shortcut, int AudioFileID)
{
	if (hotkeys[AudioFileID] == shortcut)
	{
		UnregisterHotKey(hwnd, AudioFileID);
		hotkeys.remove(AudioFileID);
	}

	const QKeySequence& hotkey = shortcut.sequence;
	bool isKeypadKeys = shortcut.isKeypadKey;

	QKeyCombination keyCombination = hotkey[0];

    Qt::Key key = keyCombination.key();
    Qt::KeyboardModifiers modifiers = keyCombination.keyboardModifiers();

	auto windowsKey = getWindowsKey(key, isKeypadKeys);
	auto windowsModifiers = getWindowsModifiers(modifiers);

	if (windowsKey == -1)
	{
		throw std::runtime_error("Не вдалось розпізнати клавішу, клавіша:" + key);
		return;
	}

	bool registered = RegisterHotKey(hwnd, AudioFileID, windowsModifiers, windowsKey);

	if (registered)
		hotkeys.insert(AudioFileID, shortcut);
	else if (GetLastError() == ERROR_HOTKEY_ALREADY_REGISTERED)
	{
		// Гаряча клавіша вже зареєстрована, може треба якось про це повідомити? :/
	}
	else  
	{
		throw std::runtime_error("Не вдалось зареєструвати гарячу клавішу, код:" + GetLastError());
	}
}