#pragma once

#include <QWidget>
#include <QString>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QFileInfo>
#include <QLineEdit>
#include <QGraphicsDropShadowEffect>
#include "MyKeySequenceEdit.h"
#include "Structures.h"

class AudioButton : public QWidget
{
	Q_OBJECT

public:
	AudioButton(QString filepath, int audioFileID, int catalogue, QWidget *parent = nullptr);
	~AudioButton();

public slots:
	int getAudioFileID();
	int getCatalogue();
	void setKeySequence(QKeySequence sequence);
	void setShortcut(Shortcut shortcut);

signals:
	void Play();
	void Remove();
	void ShortcutChanged(Shortcut shortcut, int audioFileID, int catalogue);
	void keySequenceEditFocusLost();
	void keySequenceEditFocusRecieved();
	void removeShortcut();

protected:
	void mousePressEvent(QMouseEvent * event) override;

private:
	QLabel * audioName;
	QPushButton * removeAudio;
	QPushButton * removeShortcutButton;
	MyKeySequenceEdit * keySequenceEdit;
	int m_audioFileID;
	int m_catalogue;

	QString getFilename(QString filepath);
	QGraphicsDropShadowEffect * getDropShadowEffect();
};

