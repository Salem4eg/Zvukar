#include "MyKeySequenceEdit.h"

MyKeySequenceEdit::MyKeySequenceEdit(QWidget *parent)
	: QKeySequenceEdit(parent), isKeypadModifierActive(false)
{
	setMaximumSequenceLength(1);

	auto lineEdit = findChild<QLineEdit *>();
	lineEdit->setPlaceholderText("Введіть гарячу клавішу");

	connect(this, &MyKeySequenceEdit::keySequenceChanged, [=](const QKeySequence& keySequence)
		{
			if (!keySequence.isEmpty())
			{
				clearFocus();
			}

			emit HotkeyChanged({ keySequence, isKeypadModifierActive });
		});
}

MyKeySequenceEdit::~MyKeySequenceEdit()
{}

void MyKeySequenceEdit::keyPressEvent(QKeyEvent * event)
{
	event->nativeScanCode();
	// Коли приходить подія з нумпаду, то насправді приходить дві події, одна правильна (до прикладу, нумпад5), а інша без вказання, що це нумпад(до прикладу, 5)
	// Тому потрібен прапорець для того, щоб ігнорувати другу подію
	if (isKeypadModifierActive)
	{
		isKeypadModifierActive = false;
		return;
	}

	if (event->modifiers().testFlag(Qt::KeypadModifier))
		isKeypadModifierActive = true;

	QKeySequenceEdit::keyPressEvent(event);
}


