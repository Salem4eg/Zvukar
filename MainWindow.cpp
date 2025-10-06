#include "MainWindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), decoder(parent), audioPlayer(parent), database(parent), resampler(parent), hotkeys(parent), isPlaying(false)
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
    auto * hotkeysButton = new QPushButton("Заготовлені фрази");
    auto * addAudioButton = new QPushButton("Додати аудіо");

    headerLayout->addStretch(1);
    headerLayout->addWidget(settings);
    headerLayout->addWidget(hotkeysButton);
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
                addAudioWidget(id);
            }
        });


    audioFiles = database.loadAudioFiles();

    for (auto& audioFile : audioFiles)
        addAudioWidget(audioFile);

    connect(&audioPlayer, &AudioPlayer::audioEnded, [=]()
        {
            isPlaying = false;
        });


    setWindowTitle("Бард підвіконний");
    
    auto hwnd = reinterpret_cast<HWND>(winId());
    hotkeys.setHWND(hwnd);
    qApp->installNativeEventFilter(&hotkeys);

    connect(&hotkeys, &Hotkeys::Activated, [=](int audioFileID)
        {
            playOrStopAudio(audioFileID);
        });

}

MainWindow::~MainWindow()
{
    database.saveAudioFiles(audioFiles);
}

void MainWindow::playOrStopAudio(int audioFileID)
{
    QString filepath = audioFiles[audioFileID].filepath;

    if (isPlaying)
    {
        if (currentAudioPlayingID = audioFileID)
        {
            stopAudio();
            isPlaying = false;
        }
        else
        {
            playAudio(filepath);
            isPlaying = true;
            currentAudioPlayingID = audioFileID;
        }
    }
    else
    {
        if (currentAudioPlayingID = audioFileID)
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

void MainWindow::addAudioWidget(AudioFile & audioFile)
{
    // Прямо зараз функція однакова з addAudioWidget(QString), але в подальшому тут буде налаштовуватись гучність, гаряча клавіша для виклику
    // Може я то потім перероблю і в результаті виявиться, що я тут фігнею маюсь, але най буде:)
    auto * audioButton = new AudioButton(audioFile.filepath, audioFile.id);
    setAudioButton(audioButton);

    audioContentLayout->addWidget(audioButton);
}

void MainWindow::addAudioWidget(int audioFileID)
{
    auto * audioButton = new AudioButton(audioFiles[audioFileID].filepath, audioFileID);
    setAudioButton(audioButton);

    audioContentLayout->addWidget(audioButton);
}

void MainWindow::stopAudio()
{
    audioPlayer.stop();
}

void MainWindow::removeAudio(int audioFileID)
{
    database.removeAudioFile(audioFileID);
    
    audioFiles.remove(audioFileID);
}

int MainWindow::addAudioFile(QString filepath)
{
    AudioFile audioFile;
    audioFile.filepath = filepath;
    audioFile.volume = 100;
    if (audioFiles.isEmpty())
        audioFile.id = 0;
    else
        audioFile.id = audioFiles.end().key() + 1; // Можливо, нормально рішення, де нове ID це останнє ID + 1 (якщо кінець гешмапи покаже справді найбільше ID)

    audioFiles.insert(audioFile.id, audioFile);

    return audioFile.id;
}

void MainWindow::showError(QString error)
{
    QMessageBox::critical(this, "Ой-ой, халепа!", error);
}

void MainWindow::setAudioButton(AudioButton * audioButton)
{
    int audioFileID = audioButton->getAudioFileID();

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

    connect(audioButton, &AudioButton::ShortcutChanged, [=](const Shortcut& shortcut)
        {
            try
            {
                hotkeys.registerHotKey(shortcut, audioFileID);
            }
            catch (std::runtime_error error)
            {
                showError(error.what());
                return;
            }
        });
}


void MainWindow::playAudio(QString filepath)
{
    decoder.decodeFile(filepath);
    auto audioData = decoder.getAudioData();

    resampler.resampleAudio(audioData);

    audioPlayer.setAudio(audioData);

    audioPlayer.play();
}
