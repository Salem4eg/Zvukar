#pragma once

#include <QWidget>
#include <QString>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QFileInfo>
#include <QKeySequenceEdit>
#include <QLineEdit>

class AudioButton : public QWidget
{
	Q_OBJECT

public:
	AudioButton(QString filename, QWidget *parent = nullptr);
	~AudioButton();

public slots:
	QString getFilename();

signals:
	void Play();
	void Remove();

protected:
	void mousePressEvent(QMouseEvent * event) override;

private:
	QLabel * audioName;
	QPushButton * removeAudio;
	//QKeySequenceEdit * keySequenceEdit;
	QString name;
};

