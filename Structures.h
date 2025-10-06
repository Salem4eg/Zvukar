#pragma once
#include <QList>
#include <QKeySequence>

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
    int id;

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

struct Shortcut
{
    QKeySequence sequence;
    bool isKeypadKey;

    bool operator==(const Shortcut & other) const
    {
        return sequence == other.sequence;
    }
};

inline uint qHash(const Shortcut & sc, uint seed = 0) noexcept
{
    auto result = qHash(sc.sequence, seed) ^ qHash(sc.isKeypadKey, seed << 1);
    return static_cast<uint>(result);
}