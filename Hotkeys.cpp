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

			if (isRightModifiers(hotkeyID))
				emit Activated(hotkeyID);

			if (result)
				*result = 0;
            return true;
        }
    }\
    return false;
}

void Hotkeys::removeHotkey(int shortcutID)
{
	UnregisterHotKey(hwnd, shortcutID);
	hotkeys.remove(shortcutID);
}

void Hotkeys::setHWND(HWND hw)
{
	hwnd = hw;
}

QList<Shortcut> Hotkeys::getHotkeys()
{
	return hotkeys.values();
}

Shortcut Hotkeys::getShortcut(int shortcutID)
{
	return hotkeys.value(shortcutID);
}

bool Hotkeys::isRightModifiers(int hotkeyID)
{
	auto& shortcut = hotkeys[hotkeyID];

	bool isRightCtrlPressed = false;
	bool isRightShiftPressed = false;
	bool isRightAltPressed = false;

	SHORT keyState;

	keyState = (GetAsyncKeyState(VK_RCONTROL));
	if (keyState & 0x8000)
		isRightCtrlPressed = true;

	keyState = (GetAsyncKeyState(VK_RSHIFT));
	if (keyState & 0x8000)
		isRightShiftPressed = true;

	keyState = (GetAsyncKeyState(VK_RMENU));
	if (keyState & 0x8000)
		isRightAltPressed = true;


	if (isRightCtrlPressed != shortcut.isRightCtrlPressed)
		return false;
	if (isRightShiftPressed != shortcut.isRightShiftPressed)
		return false;
	if (isRightAltPressed != shortcut.isRightAltPressed)
		return false;

	return true;
}

void Hotkeys::unregisterHotKeys()
{
	for (int id : hotkeys.keys())
		UnregisterHotKey(hwnd, id);
}

void Hotkeys::registerHotKey(const Shortcut& shortcut)
{
	// У подальшому перші 2 байти hotkeyID будуть вказувати на категорію, а останні 2 байти на ідентифікатор аудіо файлу
	int hotkeyID = shortcut.shortcutID;

	if (hotkeys.contains(hotkeyID))
	{
		bool result = UnregisterHotKey(hwnd, hotkeyID);
		if (!result)
			auto str = GetLastError();
		hotkeys.remove(hotkeyID);
	}

	bool registered = RegisterHotKey(hwnd, hotkeyID, shortcut.modifiers, shortcut.virtualKey);

	if (registered)
		hotkeys.insert(hotkeyID, shortcut);
	else if (GetLastError() == ERROR_HOTKEY_ALREADY_REGISTERED)
	{
		// Гаряча клавіша вже зареєстрована, може треба якось про це повідомити? :/
	}
	else  
	{
		throw std::runtime_error("Не вдалось зареєструвати гарячу клавішу, код:" + GetLastError());
	}
}