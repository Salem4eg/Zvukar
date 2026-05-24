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

	void clearAudio();
	void addPartOfAudio(const QList<float>& new_samples);
	void setAudio(const AudioData & audioData);
	void setAudioParameters(const AudioData& audioData);
	void replay();
	void play();
	void stop();

	void setVolume(int value);

	void setCurrentFilename(std::string & filename);
	std::string getCurrentFilename();

	void muteMicrophone(bool mute);
	void muteHeadphones(bool mute);

	bool isMicrophoneMuted();
	bool isHeadphonesMuted();

	bool isValidChosenDevices();

signals:
	void audioEnded();
	void streamStopped();

private:
	PaStream * microphoneStream;
	PaStream * headphonesStream;

	PaDeviceIndex microphoneIndex;
	PaDeviceIndex headphonesIndex;

	AudioData microphoneAudioData;
	AudioData headphonesAudioData;

	std::string currentFilename;
	double supportedHz;

	float volume;

	StreamContext microphoneContext;
	StreamContext headphonesContext;


	bool microphoneMuteState;
	bool headphonesMuteState;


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

	static void onStoppedStream(void * streamContext);
	void prepareStreams();
};

