#include "MyKeySequenceEdit.h"

MyKeySequenceEdit::MyKeySequenceEdit(QWidget *parent)
	: QKeySequenceEdit(parent), isKeypadModifierActive(false)
{
	setMaximumSequenceLength(1);

	auto lineEdit = findChild<QLineEdit *>();
	lineEdit->setPlaceholderText("Введіть гарячу клавішу");
}

MyKeySequenceEdit::~MyKeySequenceEdit()
{}

void MyKeySequenceEdit::keyPressEvent(QKeyEvent * event)
{
	// Можливо треба буде ігнорувати другу подію під час натискання нумпаду
	//if (isKeypadModifierActive)
	//{
	//	isKeypadModifierActive = false;
	//	return;
	//}

	UINT virtualKey = event->nativeVirtualKey();
	Qt::KeyboardModifiers modifiers = event->modifiers();

    // Як надсилається гаряча клавіша, до прикладу lshift + d
    // Спершу приходить, що натиснута клавіша lshift (у віртуальній клавіші це записується)
    // Далі приходить d з модифікатором шифт  (без розрізнення на сторони)
    // Тому, треба зберігати, а не ігнорувати), коли віртуальна клавіша є клавішою для розрізнення сторін
    // Отже, якщо віртуальна клавіша - це, до прикладу, лівий шифт, то зберігаємо це
    // Далі, коли приходить наступна подія, то перевіряємо чи модифікатор (шифт) збігається з минулою віртуальною клавішою (лівий шифт)
    // Якщо так, то зберігаємо в Shortcut, чи було натиснуто правий шифт, якщо ні, то або лівий, або ні той, ні той
    // Але нам це підходить, бо перевіряємо ми лише різницю натискань, бо ми й так знаємо, що в загальному, шифт і так натиснутий
    
	// Якщо надіслався лише модифікатор, то ігноруємо (Якщо права сторона модифікаторів, то зберігаємо)
    if (isModifier(virtualKey))
        return;

	UINT fsModifiers = 0;

	if (modifiers & Qt::ControlModifier) fsModifiers |= MOD_CONTROL;
	if (modifiers & Qt::AltModifier)     fsModifiers |= MOD_ALT;
	if (modifiers & Qt::ShiftModifier)   fsModifiers |= MOD_SHIFT;
	if (modifiers & Qt::MetaModifier)    fsModifiers |= MOD_WIN;

	emit HotkeyChanged({ virtualKey, fsModifiers, isRightCtrl, isRightShift, isRightAlt });

    isRightCtrl = false;
    isRightShift = false;
    isRightAlt = false;

	// Щоб користувач випадково не міняв гарячі клавіші після їхнього встановлення
	clearFocus();

	// Для відображення обраної гарячої клавіші
    Qt::Key key = nativeToQtKey(virtualKey);
	QKeySequence keySequence(modifiers | key);
	setKeySequence(keySequence);
}

bool MyKeySequenceEdit::isModifier(UINT virtualKey)
{
    // Звичайні модифікатори ігноруємо
    if (virtualKey == VK_CONTROL ||
        virtualKey == VK_LCONTROL ||
        virtualKey == VK_MENU ||
        virtualKey == VK_LMENU ||
        virtualKey == VK_SHIFT ||
        virtualKey == VK_LSHIFT ||
        virtualKey == VK_LWIN ||
        virtualKey == VK_RWIN)
    {
        return true;
    }
    // Модифікатори правої сторони зберігаємо
    if (saveVirtualKeyIfModifier(virtualKey))
        return true;

    return false;
}

bool MyKeySequenceEdit::saveVirtualKeyIfModifier(UINT virtualKey)
{
    if (virtualKey == VK_RCONTROL)
    {
        isRightCtrl = true;
        return true;
    }
    else if(virtualKey == VK_RSHIFT)
    {
        isRightShift = true;
        return true;
    }
    else if(virtualKey == VK_RMENU)
    {
        isRightAlt = true;
        return true;
    }

    return false;
}


Qt::Key MyKeySequenceEdit::nativeToQtKey(UINT vk)
{
    switch (vk)
    {
    case VK_BACK: return Qt::Key_Backspace;
    case VK_TAB: return Qt::Key_Tab;
    case VK_RETURN: return Qt::Key_Return;
    case VK_SHIFT: return Qt::Key_Shift;
    case VK_CONTROL: return Qt::Key_Control;
    case VK_MENU: return Qt::Key_Alt;
    case VK_PAUSE: return Qt::Key_Pause;
    case VK_CAPITAL: return Qt::Key_CapsLock;
    case VK_ESCAPE: return Qt::Key_Escape;
    case VK_SPACE: return Qt::Key_Space;
    case VK_PRIOR: return Qt::Key_PageUp;
    case VK_NEXT: return Qt::Key_PageDown;
    case VK_END: return Qt::Key_End;
    case VK_HOME: return Qt::Key_Home;
    case VK_LEFT: return Qt::Key_Left;
    case VK_UP: return Qt::Key_Up;
    case VK_RIGHT: return Qt::Key_Right;
    case VK_DOWN: return Qt::Key_Down;
    case VK_INSERT: return Qt::Key_Insert;
    case VK_DELETE: return Qt::Key_Delete;
    case VK_CLEAR:      return Qt::Key_Clear;


    case VK_NUMPAD0:    return Qt::Key_0;
    case VK_NUMPAD1:    return Qt::Key_1;
    case VK_NUMPAD2:    return Qt::Key_2;
    case VK_NUMPAD3:    return Qt::Key_3;
    case VK_NUMPAD4:    return Qt::Key_4;
    case VK_NUMPAD5:    return Qt::Key_5;
    case VK_NUMPAD6:    return Qt::Key_6;
    case VK_NUMPAD7:    return Qt::Key_7;
    case VK_NUMPAD8:    return Qt::Key_8;
    case VK_NUMPAD9:    return Qt::Key_9;

    case VK_MULTIPLY: return Qt::Key_Asterisk;
    case VK_ADD: return Qt::Key_Plus;
    case VK_SEPARATOR: return Qt::Key_Comma;
    case VK_SUBTRACT: return Qt::Key_Minus;
    case VK_DECIMAL: return Qt::Key_Period;
    case VK_DIVIDE: return Qt::Key_Slash;

    case VK_OEM_1: return Qt::Key_Semicolon;
    case VK_OEM_2: return Qt::Key_Slash;
    case VK_OEM_3: return Qt::Key_QuoteLeft;
    case VK_OEM_4: return Qt::Key_BracketLeft;
    case VK_OEM_5: return Qt::Key_Backslash;
    case VK_OEM_6: return Qt::Key_BracketRight;
    case VK_OEM_7: return Qt::Key_Apostrophe;
    case VK_OEM_102: return Qt::Key_Backslash;
    case VK_OEM_COMMA: return Qt::Key_Comma;
    case VK_OEM_PERIOD: return Qt::Key_Period;
    case VK_OEM_MINUS: return Qt::Key_Minus;
    case VK_OEM_PLUS: return Qt::Key_Equal;
    


    default:
        if (vk >= 'A' && vk <= 'Z') return static_cast<Qt::Key>(vk);
        if (vk >= '0' && vk <= '9') return static_cast<Qt::Key>(vk);
        if (vk >= VK_F1 && vk <= VK_F12) return static_cast<Qt::Key>(vk - VK_F1 + Qt::Key_F1);
        return Qt::Key_unknown;
    }
}