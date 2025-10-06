#pragma once

#include <QKeySequenceEdit>
#include <QEvent>
#include <QKeyEvent>
#include <QLineEdit>
#include "Structures.h"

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
	bool isKeypadModifierActive;
};

