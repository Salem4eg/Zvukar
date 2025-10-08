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


	layout->addWidget(audioName, 0, Qt::AlignLeft);
	layout->addStretch(1);
	layout->addWidget(keySequenceEdit, 0, Qt::AlignRight);
	layout->addWidget(removeAudio, 0, Qt::AlignRight);

	connect(removeAudio, &QPushButton::pressed, this, &AudioButton::Remove);
	connect(keySequenceEdit, &MyKeySequenceEdit::HotkeyChanged, [=](const Shortcut& shortcut)
		{
			emit ShortcutChanged(shortcut, audioFileID);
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