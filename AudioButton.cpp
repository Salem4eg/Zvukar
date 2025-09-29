#include "AudioButton.h"

AudioButton::AudioButton(QString filepath, QWidget * parent): QWidget(parent)
{
	setAutoFillBackground(true);
	setStyleSheet("{ border: 1px solid black; }");
	auto * layout = new QHBoxLayout(this);

	auto filename = getFilename(filepath);

	audioName = new QLabel(filename);
	removeAudio = new QPushButton("Видалити");
	m_filepath = filepath;
	keySequenceEdit = new QKeySequenceEdit;

	auto lineEdit = keySequenceEdit->findChild<QLineEdit*>();
	lineEdit->setPlaceholderText("Введіть гарячу клавішу");


	layout->addWidget(audioName, 0, Qt::AlignLeft);
	layout->addStretch(1);
	layout->addWidget(keySequenceEdit, 0, Qt::AlignRight);
	layout->addWidget(removeAudio, 0, Qt::AlignRight);

	connect(removeAudio, &QPushButton::pressed, this, &AudioButton::Remove);
	connect(keySequenceEdit, &QKeySequenceEdit::keySequenceChanged, this, &AudioButton::ShortcutChanged);
}

AudioButton::~AudioButton()
{}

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

QString AudioButton::getFilepath()
{
	return m_filepath;
}