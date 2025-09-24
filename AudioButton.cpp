#include "AudioButton.h"

AudioButton::AudioButton(QString filename, QWidget * parent): QWidget(parent)
{
	setAutoFillBackground(true);
	setStyleSheet("{ border: 1px solid black; }");
	auto * layout = new QHBoxLayout(this);

	audioName = new QLabel(filename);
	removeAudio = new QPushButton("Видалити");
	name = filename;
	//keySequenceEdit = new QKeySequenceEdit;

	//auto lineEdit = keySequenceEdit->findChild<QLineEdit*>();
	//lineEdit->setPlaceholderText("Введіть гарячу клавішу");


	layout->addWidget(audioName, 0, Qt::AlignLeft);
	layout->addStretch(1);
	//layout->addWidget(keySequenceEdit, 0, Qt::AlignRight);
	layout->addWidget(removeAudio, 0, Qt::AlignRight);

	connect(removeAudio, &QPushButton::pressed, this, &AudioButton::Remove);
}

AudioButton::~AudioButton()
{}

void AudioButton::mousePressEvent(QMouseEvent * event)
{
	emit Play();
	QWidget::mousePressEvent(event);
}

QString AudioButton::getFilename()
{
	return name;
}