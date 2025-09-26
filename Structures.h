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
    QString filepath;
    int volume;

    bool operator==(const AudioFile & other) const
    {
        return filepath == other.filepath;
    }
};

class AudioPlayer;

struct StreamContext
{
    AudioPlayer * player;
    int streamId;
};