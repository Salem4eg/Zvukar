#include "AudioButton.h"

AudioButton::AudioButton(QString filepath, int fileID, QWidget * parent): QWidget(parent)
{
	setAutoFillBackground(true);
	setStyleSheet("{ border: 1px solid black; }");
	auto * layout = new QHBoxLayout(this);

	auto filename = getFilename(filepath);

	audioName = new QLabel(filename);
	removeAudio = new QPushButton("Видалити");
	audioFileID = fileID;
	keySequenceEdit = new MyKeySequenceEdit;

	keySequenceEdit->setFixedWidth(140);


	layout->addWidget(audioName, 0, Qt::AlignLeft);
	layout->addStretch(1);
	layout->addWidget(keySequenceEdit, 0, Qt::AlignRight);
	layout->addWidget(removeAudio, 0, Qt::AlignRight);

	connect(removeAudio, &QPushButton::pressed, this, &AudioButton::Remove);
	connect(keySequenceEdit, &MyKeySequenceEdit::HotkeyChanged, [=](Shortcut shortcut)
		{
			shortcut.shortcutID = audioFileID;
			emit ShortcutChanged(shortcut);
		});
}

AudioButton::~AudioButton()
{}

void AudioButton::setKeySequence(QKeySequence sequence)
{
	if (sequence.isEmpty())
		keySequenceEdit->clear();
	else
		keySequenceEdit->setKeySequence(sequence);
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
	return audioFileID;
}