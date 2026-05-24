#pragma once

#include <QtWidgets/QMainWindow>
#include <QApplication>
#include <QVBoxLayout>
#include <QPushButton>
#include <QScrollArea>
#include <QStackedWidget>
#include <QFileDialog>
#include <QFrame>
#include <QLabel>
#include <QSlider>
#include <QInputDialog>
#include <QMessageBox>
#include <QGraphicsDropShadowEffect>
#include "MP3Decoder.h"
#include "AudioPlayer.h"
#include "AudioButton.h"
#include "Database.h"
#include "Resampler.h"
#include "Hotkeys.h"
#include "Settings.h"
#include <QFontDatabase>

// Debugging
#include <QElapsedTimer>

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
    //void setCurrentAudioPlaying(int audioFileID);

private:
    MP3Decoder decoder;
    AudioPlayer audioPlayer;

    bool isPlaying;
    bool isChangingToAnotherAudio;
    bool isAudioEnded;
    int currentAudioPlayingID;
    int currentCatalogue;
    bool isMicrophoneMuted;
    bool isHeadphonesMuted;

    bool asyncAudioPlaying = false;

    int reservedForWidgetHeight;
    int maxHeightForCataloguesWidget;

    QHash<int, AudioFile> audioFiles;
    // Список каталогів, що зберігають адресу аудіо-кнопки та ідентифікатор аудіо-файлу, який асоціюється з цією кнопкою
    QList<QHash<int, AudioButton*>> audioButtons;
    QList<Catalogue> audioFilesIDCatalogues;
    QHash<int, int> audioFilesCounter;
    QList<QWidget *> catalogueWidgets;
    QList<QVBoxLayout *> catalogueLayouts;
    QVBoxLayout * cataloguesLayout;
    QScrollArea * catalogueAudios;
    QScrollArea * catalogueButtonsArea;
    QList<QPushButton*> catalogueButtons;
    QWidget * cataloguesWidget;
    QWidget * leftWidget;
    QStackedWidget * catalogues;
    QPushButton * toggleAudio;
    Settings * settingsWidget;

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

	void onPartResampled();

    void getAudioFromFileDialog();

    void registerHotkey(const Shortcut& shortcut, int audioFileID, int catalogue);

    void showError(QString error);

    void initializeHotkeys();

    QString getFilename(QString filepath);

    bool confirmShortcutReplacement(const Shortcut & shortcut, int audioFileID, int catalogue);

    void addCatalogue(QString catalogueName = "");
    void deleteCatalogue();
    bool renameCatalogue();

    void loadCatalogues();
    void loadShortcuts();
    void loadAudioFiles();
    void loadChosenDevices();

    void increaseCounter(int audioFileID);
    void decreaseCounter(int audioFileID);

    int addOrGetAudioFileID(QString filepath);

    // Прибрає розтягування у кінці макета, щоб додати новий каталог
    void removeCataloguesLayoutStretch();

    void invalidChosenDevices();

    QGraphicsDropShadowEffect * getDropShadowEffect();

    // DEBUG
private:
    QElapsedTimer timer;
    void startDebugTimer();
    void stopDebugTimer();
};

