#pragma once

#include <QObject>
#include "portaudio.h"
#include <QString>
#include "Structures.h"
#include <QDebug>

class AudioPlayer  : public QObject
{
	Q_OBJECT

public:
	AudioPlayer(QObject *parent);
	~AudioPlayer();

public slots:
	// Віртуальний мікрофон, який буде програвати аудіофайл
	void setMicrophoneDevice(PaDeviceIndex index);
	// Звідки чутимуть аудіофайл
	void setHeadphonesDevice(PaDeviceIndex index);

	void setAudio(AudioData & audioData);
	void replay();
	void play();
	void stop();

	void setCurrentFilename(std::string & filename);
	std::string getCurrentFilename();

signals:
	void audioEnded();

private:
	PaStream * microphoneStream;
	PaStream * headphonesStream;

	PaDeviceIndex microphoneIndex;
	PaDeviceIndex headphonesIndex;

	AudioData microphoneAudioData;
	AudioData headphonesAudioData;

	std::string currentFilename;
	double supportedHz;

	StreamContext microphoneContext;
	StreamContext headphonesContext;

	bool isValidDevice(PaDeviceIndex deviceIndex);

	PaStreamParameters setMicrophoneStreamParameters();
	PaStreamParameters setHeadphonesStreamParameters();

	void setMicrophoneStream(PaStreamParameters parameters);
	void setHeadphonesStream(PaStreamParameters parameters);

	static int paCallback(const void * inputBuffer, void * outputBuffer,
		unsigned long framesPerBuffer,
		const PaStreamCallbackTimeInfo * timeInfo,
		PaStreamCallbackFlags statusFlags,
		void * userData);

	static void onFinishedAudio(void * streamContext);
	void prepareStreams();
};

