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

    void stopAudio();
    // Для нових аудіо, які потрібно декодувати
    void addAudioFileByFilepath(QString filepath);
    // Для аудіо, які вже були додані й декодовані
    void addAudioFileByFilename(QString filename);
    void removeAudioFile(QString filename);
    // Доданий аудіофайл зберігається у сирому варіанті, щоб при програванні не потрібно було витрачати час на декодування
    void saveRawAudio(AudioData& data, QString filename);
    QList<float> loadRawAudio(QString filename);

    AudioFile getAudioFile(QString filename);
};

