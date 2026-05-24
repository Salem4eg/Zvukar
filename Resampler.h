#pragma once

#include <QObject>
#include <QFuture>
#include <QQueue>
#include <atomic>
#include "samplerate.h"
#include "Structures.h"

class Resampler  : public QObject
{
	Q_OBJECT

public:
	Resampler(QObject *parent);
	~Resampler();

	void resampleAudio(AudioData& data);
	void resampleByParts(const AudioData& data);
	void stopResampling();
	QList<float> takeResampledPart();
signals:
	void partResampled();

private:
	int supportedHz;
	std::atomic<bool> stop = false;
	QFuture<void> resamplingFuture;
	QQueue<QList<float>> resampledParts;
};

