#include "AudioButton.h"

AudioButton::AudioButton(QString filepath, int audioFileID, int catalogue, QWidget * parent): QWidget(parent)
{
	setAutoFillBackground(true);
	setMinimumWidth(420);
	auto * centralLayout = new QVBoxLayout(this);
	auto * widget = new QWidget(this);
	auto * layout = new QHBoxLayout(widget);

	centralLayout->addWidget(widget);
	widget->setObjectName("AudioButton");
	widget->setStyleSheet("QWidget#AudioButton { border-radius: 15px; background-color: #F5E1CA; padding: 0px 0px; }"
						  "QWidget#AudioButton:hover { background-color: #E4D0B8; }"
						  );
	auto filename = getFilename(filepath);

	audioName = new QLabel(filename);
	removeAudio = new QPushButton(QIcon("Images/delete_alternative.png"), "");
	m_audioFileID = audioFileID;
	m_catalogue = catalogue;
	keySequenceEdit = new MyKeySequenceEdit;
	removeShortcutButton = new QPushButton(QIcon("Images/clear.png"), "");
	keySequenceEdit->setFixedWidth(140);

	// Доки немає гарячої клавіші
	removeShortcutButton->hide();

	layout->addWidget(audioName, 0, Qt::AlignLeft);
	layout->addStretch(1);
	layout->addWidget(removeShortcutButton, 0, Qt::AlignRight);
	layout->addWidget(keySequenceEdit, 0, Qt::AlignRight);
	layout->addWidget(removeAudio, 0, Qt::AlignRight);

	layout->setContentsMargins(26, 8, 16, 8);

	keySequenceEdit->setMinimumWidth(170);

	audioName->setStyleSheet("background-color: none");

	removeAudio->setStyleSheet("QPushButton { border-radius: 15px; background-color: #F9F0E6; padding: 8px 8px; }"
							   "QPushButton:hover { background-color: #FFFAF4; }");
	removeAudio->setGraphicsEffect(getDropShadowEffect());

	keySequenceEdit->setStyleSheet("QWidget { border-radius: 15px; background-color: #F9F0E6; padding: 8px 8px; font-size: 12px; }"
								   "QWidget:hover { background-color: #FFFAF4; }"
								   "QWidget:focus { border: 1px solid black; }");
	keySequenceEdit->setGraphicsEffect(getDropShadowEffect());

	removeShortcutButton->setStyleSheet("QPushButton { border-radius: 15px; background-color: #F9F0E6; padding: 8px 8px; }"
										"QPushButton:hover { background-color: #FFFAF4; }");
	removeShortcutButton->setGraphicsEffect(getDropShadowEffect());


	connect(removeAudio, &QPushButton::pressed, this, &AudioButton::Remove);
	connect(removeShortcutButton, &QPushButton::pressed, this, [=]()
		{
			if (!keySequenceEdit->isEmpty())
				emit removeShortcut();

			keySequenceEdit->clear();
			removeShortcutButton->hide();
		});
	connect(keySequenceEdit, &MyKeySequenceEdit::HotkeyChanged, [=](Shortcut shortcut)
		{
			if (!keySequenceEdit->isEmpty())
				removeShortcutButton->show();
			else 
				removeShortcutButton->hide();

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

	if (!keySequenceEdit->isEmpty())
		removeShortcutButton->show();
	else 
		removeShortcutButton->hide();
}

void AudioButton::setShortcut(Shortcut shortcut)
{
	keySequenceEdit->setKeySequenceText(shortcut.qtKey, shortcut.qtModifiers);

	if (!keySequenceEdit->isEmpty())
		removeShortcutButton->show();
	else 
		removeShortcutButton->hide();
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

QGraphicsDropShadowEffect * AudioButton::getDropShadowEffect()
{
	auto * shadow = new QGraphicsDropShadowEffect;

	shadow->setBlurRadius(4);
	shadow->setOffset(0, 2);

	return shadow;
}
