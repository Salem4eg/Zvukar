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
	AudioButton(QString filepath, QWidget *parent = nullptr);
	~AudioButton();

public slots:
	QString getFilepath();

signals:
	void Play();
	void Remove();
	void ShortcutChanged(const QKeySequence& shortcut);

protected:
	void mousePressEvent(QMouseEvent * event) override;

private:
	QLabel * audioName;
	QPushButton * removeAudio;
	QKeySequenceEdit * keySequenceEdit;
	QString m_filepath;

	QString getFilename(QString filepath);
};

