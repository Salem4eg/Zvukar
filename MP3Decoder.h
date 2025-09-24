#pragma once

#include <QObject>
#include <QString>
#include <QFile>
#include "minimp3.h"
#include "Structures.h"

class MP3Decoder  : public QObject
{
	Q_OBJECT

public slots:
	// Декодує аудіофайл у зрозумілий формат, дані зберігає у AudioData
	// Може кинути виключення (за умови не правильно обраного файлу)
	void decodeFile(QString filename);
	AudioData getAudioData();

public:
	MP3Decoder(QObject *parent);
	~MP3Decoder();

private:
	mp3dec_t decoder;
	AudioData audioData;
};

