#include "Hotkeys.h"

Hotkeys::Hotkeys(QObject *parent)
	: QObject(parent), currentCatalogue(0), newHotkeyID(0), isTemporarilyDisabled(false)
{
}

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

			const auto& shortcut = hotkeysByID.value(shortcutID);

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
		addCatalogue(catalogues.size());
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
		int shortcutID = IDbyHotkeys.value(shortcut);

		UnregisterHotKey(hwnd, shortcutID);
		IDbyHotkeys.remove(shortcut);
		hotkeysByID.remove(shortcutID);
	}
}


void Hotkeys::setCatalogue(int catalogue)
{
	if (catalogues.size() <= catalogue)
		throw std::runtime_error("Спроба поставити індекс каталогу, що вищий за розмір масиву");

	currentCatalogue = catalogue;
}

bool Hotkeys::isCatalogueContainsShortcut(const Shortcut & shortcut, int catalogue)
{
	if (catalogues.size() <= catalogue)
		return false;

	return catalogues[catalogue].contains(shortcut);
}

Shortcut Hotkeys::getShortcut(int audioFileID, int catalogue)
{
	return shortcutsByAudioFileID.value(catalogue).value(audioFileID);
}

int Hotkeys::getAudioFileID(const Shortcut &shortcut, int catalogue)
{
	if (catalogues.size() <= catalogue)
		return -1;

	return catalogues[catalogue].value(shortcut);
}

void Hotkeys::registerAllHotkeys()
{
	for (int id : IDbyHotkeys.values())
	{
		const auto& shortcut = hotkeysByID.value(id);
		RegisterHotKey(hwnd, id, shortcut.modifiers, shortcut.virtualKey);
	}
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
	for (int id : IDbyHotkeys.values())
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

		IDbyHotkeys.insert(shortcut, newHotkeyID);
		hotkeysByID.insert(newHotkeyID, shortcut);
		newHotkeyID++;
	}

	hotkeysCounter[shortcut]++;
	catalogues[catalogue].insert(shortcut, audioFileID);
	shortcutsByAudioFileID[catalogue].insert(audioFileID, shortcut);
}


void Hotkeys::addCatalogue(int catalogueIndex)
{
	if (catalogues.size() > catalogueIndex)
		return;

	catalogues.push_back({});
	shortcutsByAudioFileID.push_back({});
}

void Hotkeys::removeCatalogue(int catalogue)
{
	if (catalogues.size() <= catalogue || shortcutsByAudioFileID.size() <= catalogue)
		throw std::runtime_error("Видалення індексу каталогу, що більший за розмір масиву");

	catalogues.removeAt(catalogue);
	shortcutsByAudioFileID.removeAt(catalogue);
}

void Hotkeys::setTemporarilyDisabled(bool disabled)
{
	isTemporarilyDisabled = disabled;

	if (isTemporarilyDisabled)
		unregisterHotKeys();
	else
		registerAllHotkeys();
}
