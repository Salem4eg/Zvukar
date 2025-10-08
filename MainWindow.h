#pragma once

#include <QtWidgets/QMainWindow>
#include <QApplication>
#include <QVBoxLayout>
#include <QPushButton>
#include <QScrollArea>
#include <QFileDialog>
#include <QLabel>
#include "MP3Decoder.h"
#include "AudioPlayer.h"
#include "AudioButton.h"
#include "Database.h"
#include "Resampler.h"
#include "Hotkeys.h"
#include <QMessageBox>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void playOrStopAudio(int audioFileID);

    void playAudio(QString filepath);
    void resumeAudio();
    void replayAudio();

private:
    MP3Decoder decoder;
    AudioPlayer audioPlayer;

    QVBoxLayout * audioContentLayout;

    bool isPlaying;
    int currentAudioPlayingID;

    QHash<int, AudioFile> audioFiles;

    Database database;
    Resampler resampler;
    Hotkeys hotkeys;

private slots:
    void setAudioButton(AudioButton * audioButton);
    void addAudioWidget(AudioFile& audioFile); // Для аудіо, що підтягуються з бази даних
    void addAudioWidget(int audioFileID); // Для нових аудіо
    void stopAudio();
    void removeAudio(int audioFileID);
    int addAudioFile(QString filepath);

    void registerHotkey(const Shortcut& shortcut, int audioFileID);

    void showError(QString error);
};

