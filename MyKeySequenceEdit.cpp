#include "MyKeySequenceEdit.h"

MyKeySequenceEdit::MyKeySequenceEdit(QWidget *parent)
	: QKeySequenceEdit(parent), isRightCtrl(false), isRightShift(false), isRightAlt(false)
{
	setMaximumSequenceLength(1);

	auto lineEdit = findChild<QLineEdit *>();
	lineEdit->setPlaceholderText("Введіть гарячу клавішу");
    lineEdit->setAlignment(Qt::AlignCenter);
}

MyKeySequenceEdit::~MyKeySequenceEdit()
{}

void MyKeySequenceEdit::keyPressEvent(QKeyEvent * event)
{
	UINT virtualKey = event->nativeVirtualKey();
	Qt::KeyboardModifiers modifiers = event->modifiers();

	// Якщо надіслався лише модифікатор, то ігноруємо
    if (isModifier(virtualKey))
        return;

    // Перевіряємо, чи натиснуті якісь модифікатори на правій стороні
    saveRightKeyModifier();

	UINT windowsModifiers = getWindowsModifiers(modifiers);
    Qt::Key key = static_cast<Qt::Key>(event->key());

    Shortcut shortcut;

    shortcut.virtualKey = virtualKey;
    shortcut.modifiers = windowsModifiers;
    shortcut.qtKey = key;
    shortcut.qtModifiers = modifiers;
    shortcut.isRightCtrlPressed = isRightCtrl;
    shortcut.isRightShiftPressed = isRightShift;
    shortcut.isRightAltPressed = isRightAlt;


	// Щоб користувач випадково не міняв гарячі клавіші після їхнього встановлення
	clearFocus();

	// Для відображення обраної гарячої клавіші
	setKeySequenceText(key, modifiers);

    // Очищуємо стани натиснутих клавіш
    clearRightKeyModifiers();    

	emit HotkeyChanged(shortcut);
}

void MyKeySequenceEdit::focusInEvent(QFocusEvent * event)
{
    QKeySequenceEdit::focusInEvent(event);
    restorePlaceholderText();
    emit focusReceived();
}

void MyKeySequenceEdit::focusOutEvent(QFocusEvent * event)
{
    QKeySequenceEdit::focusOutEvent(event);
    restorePlaceholderText();
    emit focusLost();
}

void MyKeySequenceEdit::clear()
{
    QKeySequenceEdit::clear();
    restorePlaceholderText();
}

bool MyKeySequenceEdit::isModifier(UINT virtualKey)
{
    // Модифікатори ігноруємо
    if (virtualKey == VK_CONTROL ||
        virtualKey == VK_LCONTROL ||
        virtualKey == VK_RCONTROL ||
        virtualKey == VK_MENU ||
        virtualKey == VK_LMENU ||
        virtualKey == VK_RMENU ||
        virtualKey == VK_SHIFT ||
        virtualKey == VK_LSHIFT ||
        virtualKey == VK_RSHIFT ||
        virtualKey == VK_LWIN ||
        virtualKey == VK_RWIN)
    {
        return true;
    }

    return false;
}

void MyKeySequenceEdit::saveRightKeyModifier()
{
    SHORT ControlKeyState = GetAsyncKeyState(VK_RCONTROL);
    SHORT ShiftKeyState = GetAsyncKeyState(VK_RSHIFT);
    SHORT AltKeyState = GetAsyncKeyState(VK_RMENU);

    if (ControlKeyState & 0x8000)
    {
        isRightCtrl = true;
    }
    if(ShiftKeyState & 0x8000)
    {
        isRightShift = true;
    }
    if(AltKeyState & 0x8000)
    {
        isRightAlt = true;
    }
}

void MyKeySequenceEdit::clearRightKeyModifiers()
{
    isRightCtrl = false;
    isRightShift = false;
    isRightAlt = false;
}

void MyKeySequenceEdit::setKeySequenceText(Qt::Key key, Qt::KeyboardModifiers modifiers)
{
    QKeySequence keySequence(modifiers | key);
    setKeySequence(keySequence);

    QString text = keySequence.toString(QKeySequence::NativeText);

    if (isRightCtrl)
        text.replace("Ctrl", "R-Ctrl");
    if (isRightShift)
        text.replace("Shift", "R-Shift");
    if (isRightAlt)
        text.replace("Alt", "R-Alt");

    auto lineEdit = findChild<QLineEdit *>();
    lineEdit->setText(text);
    lineEdit->setPlaceholderText("Введіть гарячу клавішу");
}

bool MyKeySequenceEdit::isEmpty()
{
    return keySequence().isEmpty();
}

UINT MyKeySequenceEdit::getWindowsModifiers(Qt::KeyboardModifiers modifiers)
{
    UINT windowsModifiers = 0;

    if (modifiers & Qt::ControlModifier) windowsModifiers |= MOD_CONTROL;
    if (modifiers & Qt::AltModifier)     windowsModifiers |= MOD_ALT;
    if (modifiers & Qt::ShiftModifier)   windowsModifiers |= MOD_SHIFT;
    if (modifiers & Qt::MetaModifier)    windowsModifiers |= MOD_WIN;

    return windowsModifiers;
}

void MyKeySequenceEdit::restorePlaceholderText()
{
    auto lineEdit = findChild<QLineEdit *>();
    lineEdit->setPlaceholderText("Введіть гарячу клавішу");
}
