#pragma once

#include <QtWidgets/QMainWindow>
#include <QApplication>
#include <QVBoxLayout>
#include <QPushButton>
#include <QScrollArea>
#include <QStackedWidget>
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
    void removeShortcut(int audioFileID);
    void setCatalogue(int catalogueIndex);
private:
    MP3Decoder decoder;
    AudioPlayer audioPlayer;

    bool isPlaying;
    bool isChangingToAnotherAudio;
    int currentAudioPlayingID;
    int currentCatalogue;

    QHash<int, AudioFile> audioFiles;
    // Список каталогів, що зберігають адресу аудіо-кнопки та ідентифікатор аудіо-файлу, який асоціюється з цією кнопкою
    QList<QHash<int, AudioButton*>> audioButtons;
    QList<QList<int>> audioFilesIDCatalogues;
    QHash<int, int> audioFilesCounter;
    QList<QVBoxLayout *> catalogueLayouts;
    QStackedWidget * catalogues;
    QHBoxLayout * cataloguesButtonLayout;

    Database database;
    Resampler resampler;
    Hotkeys hotkeys;

private slots:
    void setAudioButton(AudioButton * audioButton);
    void addAudioWidget(int audioFileID, int catalogue);
    void stopAudio();
    void removeAudio(int audioFileID);
    // Повертає ідентифікатор аудіофайлу. Поверне -1 при невдалому збережені в базу даних
    int addAudioFile(QString filepath);

    void registerHotkey(const Shortcut& shortcut, int audioFileID, int catalogue);

    void showError(QString error);

    void initializeHotkeys();

    QString getFilename(QString filepath);

    bool confirmShortcutReplacement(const Shortcut & shortcut, int audioFileID, int catalogue);

    void addCatalogue();

    void loadCatalogues();
    void loadShortcuts();
    void loadAudioFiles();

    void increaseCounter(int audioFileID);
    void decreaseCounter(int audioFileID);

    int addOrGetAudioFileID(QString filepath);
};

