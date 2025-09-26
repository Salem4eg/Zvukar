#pragma once

#include <QtWidgets/QMainWindow>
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

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void playAudio(QString filepath);
    void resumeAudio();
    void replayAudio();

private:
    MP3Decoder decoder;
    AudioPlayer audioPlayer;

    QVBoxLayout * audioContentLayout;

    bool isPlaying;
    QString currentAudioPlaying;

    QList<AudioFile> audioFiles;

    Database database;
    Resampler resampler;

private slots:
    void setAudioButton(AudioButton * audioButton);
    void addAudioWidget(AudioFile& audioFile); // Для аудіо, що підтягуються з бази даних
    void addAudioWidget(QString filepath); // Для нових аудіо
    void stopAudio();
    void removeAudio(QString filepath);
    void addAudioFile(QString filepath);
};

