#pragma once
#include <QList>

struct AudioData
{
    QList<float> samples;
    int channels;
    int hz;
    size_t position = 0;
};

struct AudioFile
{
    QString filename;
    int channels;
    int hz;
    int volume;

    bool operator==(const AudioFile & other) const
    {
        return filename == other.filename;
    }
};

class AudioPlayer;

struct StreamContext
{
    AudioPlayer * player;
    int streamId;
};