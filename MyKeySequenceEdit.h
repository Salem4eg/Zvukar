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

public slots:

signals:
	void HotkeyChanged(Shortcut shortcut);

private:
	bool isRightCtrl;
	bool isRightShift;
	bool isRightAlt;

private slots:
	//Qt::Key nativeToQtKey(UINT vk);
	bool isModifier(UINT virtualKey);

	//Зберігає інформацію, чи модифікатор, що був переданий, як основна клавіша, є правою клавішою
	void saveRightKeyModifier();
	void clearRightKeyModifiers();
	void setKeySequenceText(Qt::Key key, Qt::KeyboardModifiers modifiers);
	UINT getWindowsModifiers(Qt::KeyboardModifiers modifiers);
};

