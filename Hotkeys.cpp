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
            int shortcutID = msg->wParam;

			const auto& shortcut = shortcutsByAudioFileID[currentCatalogue].value(shortcutID);

			if (!catalogues[currentCatalogue].contains(shortcut))
				return false;

			if (isRightModifiers(shortcut))
			{
				int audioFileID = catalogues[currentCatalogue].value(shortcut);

				emit Activated(audioFileID);
			}

			if (result)
				*result = 0;
            return true;
        }
    }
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
	return hotkeysID.keys();
}


void Hotkeys::setCatalogue(int catalogue)
{
	currentCatalogue = catalogue;
}

bool Hotkeys::isCatalogueContainsShortcut(const Shortcut & shortcut)
{
	return catalogues[currentCatalogue].contains(shortcut);
}

bool Hotkeys::isRightModifiers(const Shortcut& shortcut)
{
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

bool Hotkeys::isCurrentCatalogue(int shortcutID)
{
	int shortcutCatalogue = GetCatalogueFromShortcut(shortcutID);

	return currentCatalogue == shortcutCatalogue;
}

int Hotkeys::GetCatalogueFromShortcut(int shortcutID)
{
	int catalogue = shortcutID >> 16;

	return catalogue;
}

int Hotkeys::getAudioFileIDFromShortcut(int shortcutID)
{
	int audioFileID = shortcutID & 0xFFFF;

	return audioFileID;
}

void Hotkeys::removeAudioFileFromHotkey(int audioFileID)
{
	auto shortcut = shortcutsByAudioFileID[currentCatalogue].value(audioFileID);

	catalogues[currentCatalogue].remove(shortcut);
	shortcutsByAudioFileID[currentCatalogue].remove(audioFileID);
	hotkeysCounter[shortcut]--;

	// Більше не залишилось аудіо-файлів, які підв'язані під цю гарячу клавішу
	if (hotkeysCounter.value(shortcut) == 0)
	{
		int shortcutID = hotkeysID.value(shortcut);

		UnregisterHotKey(hwnd, shortcutID);
		hotkeysID.remove(shortcut);
	}
}

void Hotkeys::unregisterHotKeys()
{
	for (int id : hotkeysID.values())
		UnregisterHotKey(hwnd, id);
}

void Hotkeys::registerHotKey(const Shortcut& shortcut)
{
	// Перевіряти, чи аудіо вже зареєстрований на якусь гарячу клавішу
	// Якщо зареєстрована гаряча клавіша, то треба забрати реєстрацію цієї гарячої клавіші на аудіо-файл
	// Також, перевірити, чи гаряча клавіша на щось ще зареєстрована, якщо ні, то отримувати сповіщення про гарячу клавішу цю не треба

	if (shortcutsByAudioFileID.contains(shortcut.audioFileID))
		removeAudioFileFromHotkey(shortcut.audioFileID);

	bool registered;
	// Також, можна перевіряти чи гаряча клавіша взагалі вже була зареєстрована, щоб даром не реєструвати її
	if (hotkeysCounter.value(shortcut) == 0)
	{
		registered = RegisterHotKey(hwnd, newHotkeyID, shortcut.modifiers, shortcut.virtualKey);

		if (!registered)
			throw std::runtime_error("Не вдалось зареєструвати гарячу клавішу, код:" + GetLastError());

		hotkeysID.insert(shortcut, newHotkeyID);
		newHotkeyID++;
	}

	hotkeysCounter[shortcut]++;
	catalogues[currentCatalogue].insert(shortcut, shortcut.audioFileID);
	shortcutsByAudioFileID[currentCatalogue].insert(shortcut.audioFileID, shortcut);









	//if (hotkeys.contains(hotkeyID))
	//{
	//	bool result = UnregisterHotKey(hwnd, hotkeyID);
	//	if (!result)
	//		auto str = GetLastError();
	//	hotkeys.remove(hotkeyID);
	//}


	//bool registered = RegisterHotKey(hwnd, hotkeyID, shortcut.modifiers, shortcut.virtualKey);

	//if (registered)
	//	hotkeys.insert(hotkeyID, shortcut);
	//else if (GetLastError() == ERROR_HOTKEY_ALREADY_REGISTERED)
	//{
	//	// Гаряча клавіша вже зареєстрована, може треба якось про це повідомити? :/
	//}
	//else  
	//{
	//	throw std::runtime_error("Не вдалось зареєструвати гарячу клавішу, код:" + GetLastError());
	//}
}