#include "AudioPlayer.h"

AudioPlayer::AudioPlayer(QObject *parent)
	: QObject(parent), supportedHz(48000), volume(1)
{
	Pa_Initialize();
	// microphoneIndex та headphonesIndex треба обирати на першому запуску програми, а також має бути можливість обирати в налаштуваннях програми

	int deviceCount = Pa_GetDeviceCount();
	
	for (int i = 0; i < deviceCount; i++)
	{
		auto deviceInfo = Pa_GetDeviceInfo(i);
		auto hostIndex = deviceInfo->hostApi;
		auto host = Pa_GetHostApiInfo(hostIndex);

		qDebug() << i << " " << deviceInfo->name << " " << host->name << " " << deviceInfo->maxOutputChannels << " " << deviceInfo->maxInputChannels;
	}

	microphoneIndex = -1;
	headphonesIndex = -1;

	microphoneContext.player = this;
	microphoneContext.streamId = 0;
	headphonesContext.player = this;
	headphonesContext.streamId = 1;
}

AudioPlayer::~AudioPlayer()
{
	Pa_Terminate();
}

void AudioPlayer::setMicrophoneDevice(PaDeviceIndex index)
{
	if (isValidDevice(index))
		microphoneIndex = index;
}

void AudioPlayer::setHeadphonesDevice(PaDeviceIndex index)
{
	if (isValidDevice(index))
		headphonesIndex = index;
}

void AudioPlayer::setAudio(AudioData & audioData)
{
	stop();

	microphoneAudioData = audioData;
	headphonesAudioData = audioData;

	prepareStreams();
}

void AudioPlayer::replay()
{
	prepareStreams();

	microphoneAudioData.position = 0;
	headphonesAudioData.position = 0;

	play();
}

void AudioPlayer::play()
{
	Pa_StartStream(microphoneStream);
	Pa_StartStream(headphonesStream);
}

void AudioPlayer::stop()
{
	if (microphoneStream)
	{
		Pa_StopStream(microphoneStream);
		while (Pa_IsStreamActive(microphoneStream))
			Pa_Sleep(5);

		Pa_SetStreamFinishedCallback(microphoneStream, nullptr);
	}

	if (headphonesStream)
	{
		Pa_StopStream(headphonesStream);
		while (Pa_IsStreamActive(headphonesStream))
			Pa_Sleep(5);
	}
}

void AudioPlayer::setVolume(int value)
{
	volume = value / 100.f;
}

void AudioPlayer::setCurrentFilename(std::string & filename)
{
	currentFilename = filename;
}

std::string AudioPlayer::getCurrentFilename()
{
	return currentFilename;
}

void AudioPlayer::muteMicrophone(bool mute)
{
	microphoneMuteState = mute;
}

void AudioPlayer::muteHeadphones(bool mute)
{
	headphonesMuteState = mute;
}

bool AudioPlayer::isMicrophoneMuted()
{
	return microphoneMuteState;
}

bool AudioPlayer::isHeadphonesMuted()
{
	return headphonesMuteState;
}

bool AudioPlayer::isValidChosenDevices()
{
	return microphoneIndex != -1 && headphonesIndex != -1;
}

bool AudioPlayer::isValidDevice(PaDeviceIndex deviceIndex)
{
	if (deviceIndex < 0 || deviceIndex > Pa_GetDeviceCount())
	{
		throw std::exception("Не правильно обраний пристрій\n");
	}

	auto info = Pa_GetDeviceInfo(deviceIndex);
	if (info->maxOutputChannels < 0)
		throw std::exception("Обрано пристрій, що не підходить для відтворення звуку\n");

	return true;
}

PaStreamParameters AudioPlayer::setMicrophoneStreamParameters()
{
	PaStreamParameters parameters;
	parameters.device = microphoneIndex;
	parameters.channelCount = microphoneAudioData.channels;
	parameters.sampleFormat = paFloat32;
	parameters.suggestedLatency =
		Pa_GetDeviceInfo(parameters.device)->defaultLowOutputLatency;
	parameters.hostApiSpecificStreamInfo = NULL;

	PaError err = Pa_IsFormatSupported(
		nullptr,  // input
		&parameters,       // output
		microphoneAudioData.hz
	);

	if (err != PaErrorCode::paNoError)
		throw std::exception(Pa_GetErrorText(err) + '\n');

	return parameters;
}

PaStreamParameters AudioPlayer::setHeadphonesStreamParameters()
{
	PaStreamParameters parameters;
	parameters.device = headphonesIndex;
	parameters.channelCount = headphonesAudioData.channels;
	parameters.sampleFormat = paFloat32;
	parameters.suggestedLatency =
		Pa_GetDeviceInfo(parameters.device)->defaultLowOutputLatency;
	parameters.hostApiSpecificStreamInfo = NULL;

	PaError err = Pa_IsFormatSupported(
		nullptr,       // input
		&parameters,  // output
		headphonesAudioData.hz
	);

	if (err != PaErrorCode::paNoError)
		throw std::exception(Pa_GetErrorText(err) + '\n');

	return parameters;
}

void AudioPlayer::setMicrophoneStream(PaStreamParameters parameters)
{
	PaError err = Pa_OpenStream(&microphoneStream,
		NULL,
		&parameters,
		microphoneAudioData.hz,
		256,
		paClipOff,
		paCallback,
		&microphoneContext);

	if (err != paNoError)
	{
		std::string error_str = "Не вийшло відкрити потік для віртуального мікрофона" + std::to_string(err) + "\n";
		throw std::exception(error_str.c_str());
	}
}

void AudioPlayer::setHeadphonesStream(PaStreamParameters parameters)
{
	PaError err = Pa_OpenStream(&headphonesStream,
		NULL,
		&parameters,
		headphonesAudioData.hz,
		256,
		paClipOff,
		paCallback,
		&headphonesContext);

	if (err != paNoError)
	{
		std::string error_str = "Не вийшло відкрити потік для навушників" + std::to_string(err) + "\n";
		throw std::exception(error_str.c_str());
	}
}

int AudioPlayer::paCallback(const void * inputBuffer, void * outputBuffer,
	unsigned long framesPerBuffer,
	const PaStreamCallbackTimeInfo * timeInfo,
	PaStreamCallbackFlags statusFlags,
	void * userData)
{
	auto streamContext = static_cast<StreamContext *>(userData);
	
	auto player = streamContext->player;
	AudioData * data;

	if (streamContext->streamId == 0) // microphoneStream
		data = &player->microphoneAudioData;
	else // headphonesStream
		data = &player->headphonesAudioData;


	auto out = static_cast<float *>(outputBuffer);

	for (unsigned long i = 0; i < framesPerBuffer; i++)
	{
		for (int c = 0; c < data->channels; c++)
		{
			if (data->position < data->samples.size())
			{
				if (streamContext->streamId == 0 && player->isMicrophoneMuted()
					|| streamContext->streamId == 1 && player->isHeadphonesMuted())
				{
					*out++ = 0.0f;
					data->position++;
				}
				else
					*out++ = data->samples[data->position++] * player->volume * 0.2;
			}
			else
				*out++ = 0.0f;
		}
	}

	if (data->position >= data->samples.size())
	{
		emit player->audioEnded();
		return paComplete;
	}

	return paContinue;
}

void AudioPlayer::onStoppedStream(void * streamContext)
{
	auto * context = static_cast<StreamContext *>(streamContext);

	QMetaObject::invokeMethod(context->player, [context]()
		{
			emit context->player->streamStopped();
		}, Qt::QueuedConnection);
}

void AudioPlayer::prepareStreams()
{
	if (microphoneStream)
	{
		Pa_CloseStream(microphoneStream);
	}

	if (headphonesStream)
	{
		Pa_CloseStream(headphonesStream);
	}

	auto microphoneParameters = setMicrophoneStreamParameters();
	auto headphonesParameters = setHeadphonesStreamParameters();

	setMicrophoneStream(microphoneParameters);
	setHeadphonesStream(headphonesParameters);

	Pa_SetStreamFinishedCallback(microphoneStream, AudioPlayer::onStoppedStream);
}
