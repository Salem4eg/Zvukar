#include "MainWindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), decoder(parent), audioPlayer(parent), database(parent), resampler(parent), isPlaying(false)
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
    auto * hotkeys = new QPushButton("Заготовлені фрази");
    auto * addAudioButton = new QPushButton("Додати аудіо");

    headerLayout->addStretch(1);
    headerLayout->addWidget(settings);
    headerLayout->addWidget(hotkeys);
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
                addAudioWidget(filepath);
                addAudioFile(filepath);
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
}

MainWindow::~MainWindow()
{
    database.saveAudioFiles(audioFiles);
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
    auto * audioButton = new AudioButton(audioFile.filepath);
    setAudioButton(audioButton);

    audioContentLayout->addWidget(audioButton);
}

void MainWindow::addAudioWidget(QString filepath)
{
    auto * audioButton = new AudioButton(filepath);
    setAudioButton(audioButton);

    audioContentLayout->addWidget(audioButton);
}

void MainWindow::stopAudio()
{
    audioPlayer.stop();
}

void MainWindow::removeAudio(QString filepath)
{
    database.removeAudioFile(filepath);
    
    for (auto& audioFile : audioFiles)
        if (audioFile.filepath == filepath)
            audioFiles.removeOne(audioFile);
}

void MainWindow::addAudioFile(QString filepath)
{
    AudioFile audioFile;
    audioFile.filepath = filepath;
    audioFile.volume = 100;

    audioFiles.push_back(audioFile);
}

void MainWindow::setAudioButton(AudioButton * audioButton)
{
    QString filepath = audioButton->getFilepath();

    connect(audioButton, &AudioButton::Remove, [=]()
        {
            removeAudio(filepath);
            audioContentLayout->removeWidget(audioButton);
            audioButton->deleteLater();
        });

    connect(audioButton, &AudioButton::Play, [=]()
        {
            if (isPlaying)
            {
                if (currentAudioPlaying == filepath)
                {
                    stopAudio();
                    isPlaying = false;
                }
                else
                {
                    playAudio(filepath);
                    isPlaying = true;
                    currentAudioPlaying = filepath;
                }
            }
            else
            {
                if(currentAudioPlaying == filepath)
                {
                    replayAudio();
                    isPlaying = true;
                }
                else
                {
                    playAudio(filepath);
                    isPlaying = true;
                    currentAudioPlaying = filepath;
                }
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
