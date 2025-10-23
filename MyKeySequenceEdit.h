#pragma once

#include <QKeySequenceEdit>
#include <QEvent>
#include <QKeyEvent>
#include <QLineEdit>
#include "Structures.h"
#include <Windows.h>

class MyKeySequenceEdit : public QKeySequenceEdit
{
	Q_OBJECT

public:
	MyKeySequenceEdit(QWidget *parent = nullptr);
	~MyKeySequenceEdit();

protected:
	void keyPressEvent(QKeyEvent * event) override;
	void focusInEvent(QFocusEvent * event) override;
	void focusOutEvent(QFocusEvent * event) override;

public slots:
	void setKeySequenceText(Qt::Key key, Qt::KeyboardModifiers modifiers);
	bool isEmpty();
	void clear();

signals:
	void HotkeyChanged(Shortcut shortcut);
	void focusReceived();
	void focusLost();

private:
	bool isRightCtrl;
	bool isRightShift;
	bool isRightAlt;

private slots:
	bool isModifier(UINT virtualKey);

	//Зберігає інформацію, чи модифікатор, що був переданий, як основна клавіша, є правою клавішою
	void saveRightKeyModifier();
	void clearRightKeyModifiers();
	UINT getWindowsModifiers(Qt::KeyboardModifiers modifiers);
	void restorePlaceholderText();
};

