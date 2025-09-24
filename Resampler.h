#pragma once

#include <QObject>
#include "samplerate.h"
#include "Structures.h"

class Resampler  : public QObject
{
	Q_OBJECT

public:
	Resampler(QObject *parent);
	~Resampler();

	void resampleAudio(AudioData& data);

private:
	int supportedHz;
};

