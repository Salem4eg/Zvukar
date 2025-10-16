#include "AudioButton.h"

AudioButton::AudioButton(QString filepath, int fileID, int catalogue, QWidget * parent): QWidget(parent)
{
	setAutoFillBackground(true);
	setStyleSheet("{ border: 1px solid black; }");
	auto * layout = new QHBoxLayout(this);

	auto filename = getFilename(filepath);

	audioName = new QLabel(filename);
	removeAudio = new QPushButton("Видалити");
	audioFileID = fileID;
	m_catalogue = catalogue;
	keySequenceEdit = new MyKeySequenceEdit;

	keySequenceEdit->setFixedWidth(140);


	layout->addWidget(audioName, 0, Qt::AlignLeft);
	layout->addStretch(1);
	layout->addWidget(keySequenceEdit, 0, Qt::AlignRight);
	layout->addWidget(removeAudio, 0, Qt::AlignRight);

	connect(removeAudio, &QPushButton::pressed, this, &AudioButton::Remove);
	connect(keySequenceEdit, &MyKeySequenceEdit::HotkeyChanged, [=](Shortcut shortcut)
		{
			shortcut.shortcutID = getShortcutID();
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

// В ОС треба зареєструвати ідентифікатор гарячої клавіші. Зробивши ідентифікатор зсунувши біти каталогу та ідентифікатора аудіофайлу
// можна буде легко розібрати, який аудіофайл треба програти (адже гарячі клавіші можуть відповідати за кілька аудіофайлів за рахунок каталогів)
int AudioButton::getShortcutID()
{
	int shortcutID = 0;

	shortcutID = (m_catalogue << 16) | (audioFileID & 0xFFFF);

	return shortcutID;
}

int AudioButton::getAudioFileID()
{
	return audioFileID;
}