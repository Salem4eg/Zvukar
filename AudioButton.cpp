#include "AudioButton.h"

AudioButton::AudioButton(QString filepath, int audioFileID, int catalogue, QWidget * parent): QWidget(parent)
{
	setAutoFillBackground(true);
	setStyleSheet("{ border: 1px solid black; }");
	auto * layout = new QHBoxLayout(this);

	auto filename = getFilename(filepath);

	audioName = new QLabel(filename);
	removeAudio = new QPushButton("Видалити");
	m_audioFileID = audioFileID;
	m_catalogue = catalogue;
	keySequenceEdit = new MyKeySequenceEdit;
	auto * removeShortcutButton = new QPushButton("Очистити гарячу клавішу");
	keySequenceEdit->setFixedWidth(140);


	layout->addWidget(audioName, 0, Qt::AlignLeft);
	layout->addStretch(1);
	layout->addWidget(removeShortcutButton, 0, Qt::AlignRight);
	layout->addWidget(keySequenceEdit, 0, Qt::AlignRight);
	layout->addWidget(removeAudio, 0, Qt::AlignRight);

	connect(removeAudio, &QPushButton::pressed, this, &AudioButton::Remove);
	connect(removeShortcutButton, &QPushButton::pressed, this, [=]()
		{
			if (!keySequenceEdit->isEmpty())
				emit removeShortcut();

			keySequenceEdit->clear();
		});
	connect(keySequenceEdit, &MyKeySequenceEdit::HotkeyChanged, [=](Shortcut shortcut)
		{
			emit ShortcutChanged(shortcut, m_audioFileID, m_catalogue);
		});
	connect(keySequenceEdit, &MyKeySequenceEdit::focusReceived, this, &AudioButton::keySequenceEditFocusRecieved);
	connect(keySequenceEdit, &MyKeySequenceEdit::focusLost, this, &AudioButton::keySequenceEditFocusLost);
}

AudioButton::~AudioButton()
{}

int AudioButton::getCatalogue()
{
	return m_catalogue;
}

void AudioButton::setKeySequence(QKeySequence sequence)
{
	QKeyCombination combination = sequence[0];

	keySequenceEdit->setKeySequenceText(combination.key(), combination.keyboardModifiers());
}

void AudioButton::setShortcut(Shortcut shortcut)
{
	keySequenceEdit->setKeySequenceText(shortcut.qtKey, shortcut.qtModifiers);
}

void AudioButton::mousePressEvent(QMouseEvent * event)
{
	emit Play();
	QWidget::mousePressEvent(event);
}

QString AudioButton::getFilename(QString filepath)
{
	QFileInfo fileinfo(filepath);

	return fileinfo.baseName();
}

int AudioButton::getAudioFileID()
{
	return m_audioFileID;
}