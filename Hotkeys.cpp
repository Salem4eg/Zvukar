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

void Hotkeys::setHWND(HWND hw)
{
	hwnd = hw;
}

QList<QHash<Shortcut, int>> Hotkeys::getHotkeys()
{
	return catalogues;
}

void Hotkeys::loadHotKeys(const QList<QHash<Shortcut, int>> & hotkeys)
{
	int catalogueIndex = 0;

	for (const auto & catalogue : hotkeys)
	{
		for (const auto & shortcut : catalogue.keys())
		{
			int audioFileID = catalogue[shortcut];
			registerHotKey(shortcut, audioFileID, catalogueIndex);
		}
		catalogueIndex++;
	}
}

void Hotkeys::removeHotKey(int audioFileID, int catalogue)
{
	auto shortcut = shortcutsByAudioFileID[catalogue].value(audioFileID);

	catalogues[catalogue].remove(shortcut);
	shortcutsByAudioFileID[catalogue].remove(audioFileID);
	hotkeysCounter[shortcut]--;

	// Більше не залишилось аудіо-файлів, які підв'язані під цю гарячу клавішу
	if (hotkeysCounter.value(shortcut) == 0)
	{
		int shortcutID = hotkeysID.value(shortcut);

		UnregisterHotKey(hwnd, shortcutID);
		hotkeysID.remove(shortcut);
	}
}


void Hotkeys::setCatalogue(int catalogue)
{
	currentCatalogue = catalogue;
}

bool Hotkeys::isCatalogueContainsShortcut(const Shortcut & shortcut, int catalogue)
{
	return catalogues[catalogue].contains(shortcut);
}

Shortcut Hotkeys::getShortcut(int audioFileID, int catalogue)
{
	return shortcutsByAudioFileID[catalogue].value(audioFileID);
}

int Hotkeys::getAudioFileID(const Shortcut &shortcut, int catalogue)
{
	return catalogues[catalogue].value(shortcut);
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

void Hotkeys::unregisterHotKeys()
{
	for (int id : hotkeysID.values())
		UnregisterHotKey(hwnd, id);
}

void Hotkeys::registerHotKey(const Shortcut& shortcut, int audioFileID, int catalogue)
{
	if (shortcutsByAudioFileID[catalogue].contains(audioFileID))
		removeHotKey(audioFileID, catalogue);

	bool registered;
	// Перевірка чи гаряча клавіша взагалі вже була зареєстрована в ОС, щоб даром не пробувати реєструвати її
	if (hotkeysCounter.value(shortcut) == 0)
	{
		registered = RegisterHotKey(hwnd, newHotkeyID, shortcut.modifiers, shortcut.virtualKey);

		if (!registered)
			throw std::runtime_error("Не вдалось зареєструвати гарячу клавішу, код:" + GetLastError());

		hotkeysID.insert(shortcut, newHotkeyID);
		newHotkeyID++;
	}

	hotkeysCounter[shortcut]++;
	catalogues[catalogue].insert(shortcut, audioFileID);
	shortcutsByAudioFileID[catalogue].insert(audioFileID, shortcut);
}