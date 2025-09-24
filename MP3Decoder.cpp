#include "MP3Decoder.h"

#define MINIMP3_IMPLEMENTATION
#include "minimp3_ex.h"

MP3Decoder::MP3Decoder(QObject *parent)
	: QObject(parent)
{}

MP3Decoder::~MP3Decoder()
{}

void MP3Decoder::decodeFile(QString filename)
{
    QFile file(filename);

    if (!file.open(QIODevice::ReadOnly))
    {
        throw std::runtime_error("Не можливо відкрити цей файл, можливо його не існує..\n");
    }

    QByteArray data = file.readAll();

    mp3dec_file_info_t info;
    if (mp3dec_load_buf(&decoder,
        reinterpret_cast<const uint8_t *>(data.constData()),
        data.size(),
        &info, NULL, NULL))
    {
        throw std::runtime_error("Не вдалося декодувати аудіофайл");
    }

    audioData.position = 0;
    audioData.channels = info.channels;
    audioData.samples.resize(info.samples);
    audioData.hz = info.hz;

    for (size_t i = 0; i < info.samples; i++)
        audioData.samples[i] = info.buffer[i] / 32768.0f; // int16 -> float

    delete(info.buffer);
}

AudioData MP3Decoder::getAudioData()
{
    return audioData;
}
