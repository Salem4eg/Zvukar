#include "MainWindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), decoder(parent), audioPlayer(parent), database(parent), resampler(parent), hotkeys(parent), isPlaying(false), currentAudioPlayingID(-1),
    isChangingToAnotherAudio(false)
{
    resize(800,600);

    auto * widget = new QWidget(this);
    setCentralWidget(widget);
    auto * mainLayout = new QVBoxLayout(widget);

    auto * header = new QWidget;
    auto * headerLayout = new QHBoxLayout(header);
    auto * audioContent = new QWidget;
    audioContentLayout = new QVBoxLayout(audioContent);

    auto * settings = new QPushButton("Налаштування");
    auto * addAudioButton = new QPushButton("Додати аудіо");

    headerLayout->addStretch(1);
    headerLayout->addWidget(settings);
    headerLayout->addWidget(addAudioButton);
    headerLayout->addStretch(1);

    auto * scrollArea = new QScrollArea;
    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(audioContent);


    mainLayout->addWidget(header, 1);
    mainLayout->addWidget(scrollArea, 12);
    mainLayout->addStretch(1);

    connect(addAudioButton, &QPushButton::pressed, [=]()
        {
            QStringList filepaths = QFileDialog::getOpenFileNames(
                this,
                "Оберіть аудіофайл(и)",
                "/home",
                "Аудіофайли (*.mp3);;Усі файли(*.*)"
                );

            if (filepaths.isEmpty())
                return;

            for (auto filepath: filepaths)
            {
                int id = addAudioFile(filepath);
                
                if (id == -1)
                    continue;

                addAudioWidget(id);
            }
        });

    // Це має бути вище за любі дії з класом Hotkeys
    initializeHotkeys();

    hotkeys.loadHotKeys(database.loadShortcuts());
    

    for (auto& audiofile : database.loadAudioFiles())
    {
        audioFiles.insert(audiofile.id, audiofile);
        addAudioWidget(audiofile.id);
    }

    connect(&audioPlayer, &AudioPlayer::audioEnded, [=]()
        {
            // Якщо аудіо завершилось, щоб одразу перейти на наступне аудіо, то прапорець знімати не можна, бо аудіо гратиме
            if (!isChangingToAnotherAudio)
                isPlaying = false;
        });


    connect(&hotkeys, &Hotkeys::Activated, [=](int audioFileID)
        {
            playOrStopAudio(audioFileID);
        });

}

MainWindow::~MainWindow()
{
    database.saveAudioFiles(audioFiles.values());
    database.saveShortcuts(hotkeys.getHotkeys());
}

void MainWindow::playOrStopAudio(int audioFileID)
{
    QString filepath = audioFiles[audioFileID].filepath;
    isChangingToAnotherAudio = false;

    if (isPlaying)
    {
        if (currentAudioPlayingID == audioFileID)
        {
            stopAudio();
            isPlaying = false;
        }
        else // Перемикання на інше аудіо, поки минуле ще грало
        {
            playAudio(filepath);
            isChangingToAnotherAudio = true;
            currentAudioPlayingID = audioFileID;
        }
    }
    else
    {
        if (currentAudioPlayingID == audioFileID)
        {
            replayAudio();
            isPlaying = true;
        }
        else
        {
            playAudio(filepath);
            isPlaying = true;
            currentAudioPlayingID = audioFileID;
        }
    }
}

void MainWindow::resumeAudio()
{
    audioPlayer.play();
}

void MainWindow::replayAudio()
{
    audioPlayer.replay();
}

void MainWindow::removeShortcut(int audioFileID)
{
    hotkeys.removeHotKey(audioFileID, currentCatalogue);
}

void MainWindow::addAudioWidget(int audioFileID)
{
    auto * audioButton = new AudioButton(audioFiles[audioFileID].filepath, audioFileID, currentCatalogue);
    setAudioButton(audioButton);

    audioButtons[currentCatalogue].insert(audioFileID, audioButton);
    audioContentLayout->addWidget(audioButton);
}

void MainWindow::stopAudio()
{
    audioPlayer.stop();
}

void MainWindow::removeAudio(int audioFileID)
{
    database.removeAudioFile(audioFileID);
    removeShortcut(audioFileID);
    audioFiles.remove(audioFileID);
}

int MainWindow::addAudioFile(QString filepath)
{
    AudioFile audioFile;
    audioFile.filepath = filepath;
    audioFile.volume = 100;

    try
    {
        audioFile.id = database.saveAudioFile(audioFile);
    }
    catch (const std::exception & error)
    {
        showError(error.what());
        return -1;
    }

    audioFiles.insert(audioFile.id, audioFile);

    return audioFile.id;
}

void MainWindow::registerHotkey(const Shortcut& shortcut, int audioFileID, int catalogue)
{
    try
    {
        // Важливо перевіряти, чи цей каталог ще немає цієї гарячої клавіші!
        if (hotkeys.isCatalogueContainsShortcut(shortcut, catalogue))
            if (!confirmShortcutReplacement(shortcut, audioFileID, catalogue))
                return;

        hotkeys.registerHotKey(shortcut, audioFileID, catalogue);
    }
    catch (std::runtime_error error)
    {
        showError(error.what());
        return;
    }
}

void MainWindow::showError(QString error)
{
    QMessageBox::critical(this, "Ой-ой, халепа!", error);
}

void MainWindow::initializeHotkeys()
{
    auto hwnd = reinterpret_cast<HWND>(winId());
    hotkeys.setHWND(hwnd);
    qApp->installNativeEventFilter(&hotkeys);
}

void MainWindow::setAudioButton(AudioButton * audioButton)
{
    int audioFileID = audioButton->getAudioFileID();
    int catalogue = audioButton->getCatalogue();

    connect(audioButton, &AudioButton::Remove, [=]()
        {
            removeAudio(audioFileID);
            audioContentLayout->removeWidget(audioButton);
            audioButton->deleteLater();
        });

    connect(audioButton, &AudioButton::Play, [=]()
        {
            playOrStopAudio(audioFileID);
        });

    connect(audioButton, &AudioButton::ShortcutChanged, this, &MainWindow::registerHotkey);


    // Підтягує збережену гарячу клавішу для цієї кнопки
    auto shortcut = hotkeys.getShortcut(audioFileID, catalogue);

     if (shortcut.virtualKey != VK_NONAME)
         audioButton->setShortcut(shortcut);
}


void MainWindow::playAudio(QString filepath)
{
    decoder.decodeFile(filepath);
    auto audioData = decoder.getAudioData();

    resampler.resampleAudio(audioData);

    audioPlayer.setAudio(audioData);

    audioPlayer.play();
}

QString MainWindow::getFilename(QString filepath)
{
    QFileInfo fileinfo(filepath);

    return fileinfo.baseName();
}

bool MainWindow::confirmShortcutReplacement(const Shortcut & shortcut, int audioFileID, int catalogue)
{
    int otherAudioFileID = hotkeys.getAudioFileID(shortcut, catalogue);
    QString filename = getFilename(audioFiles.value(otherAudioFileID).filepath);

    QString text = QString("Ця гаряча клавіша вже використовується у %1.\n"
        "Чи бажаєте ви переписати гарячу клавішу на це аудіо?").arg(filename);

    QMessageBox msgBox;

    msgBox.setInformativeText("Гаряча клавіша вже використовується");
    msgBox.setText(text);

    msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);

    int result = msgBox.exec();

    // Користувач відмовився переписувати гарячу клавішу на цю
    // Очищуємо поле гарячої клавіші кнопки на яку мали поставити гарячу клавішу
    if (result == QMessageBox::No)
    {
        auto button = audioButtons[catalogue].value(audioFileID);
        button->setKeySequence({});
        return false;
    }

    // Користувач погодився переписати клавішу ☺
    // Очищуємо поле гарячої клавіші кнопки, яка раніше мала цю гарячу клавішу
    auto button = audioButtons[catalogue].value(otherAudioFileID);
    button->setKeySequence({});
    hotkeys.removeHotKey(otherAudioFileID, catalogue);

    return true;
}
