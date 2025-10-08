#pragma once
#include <QList>
#include <QKeySequence>
#include <Windows.h>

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
    UINT virtualKey;
    UINT modifiers;
    bool isRightCtrlPressed;
    bool isRightShiftPressed;
    bool isRightAltPressed;

    Shortcut(): virtualKey(0), modifiers(0), isRightCtrlPressed(false), isRightShiftPressed(false), isRightAltPressed(false)
    {

    }

    Shortcut(UINT vk, UINT mods, bool isRightCtrl, bool isRightShift, bool isRightAlt)
    {
        virtualKey = vk;
        modifiers = mods;

        isRightCtrlPressed = isRightCtrl;
        isRightShiftPressed = isRightShift;
        isRightAltPressed = isRightAlt;
    }

    bool operator==(const Shortcut & other) const
    {
        return virtualKey == other.virtualKey && modifiers == other.modifiers;
    }
};

inline uint qHash(const Shortcut & sc, uint seed = 0) noexcept
{
    auto h1 = qHash(sc.virtualKey, seed);
    auto h2 = qHash(sc.modifiers, seed);

    auto result = h1 ^ ((h2 << 1) | (h2 >> 31));

    return static_cast<uint>(result);
}