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
                addAudioFileByFilepath(filepath);
        });

    audioFiles = database.loadAudioFiles();

    for (auto& audioFile : audioFiles)
        addAudioFileByFilename(audioFile.filename);

    connect(&audioPlayer, &AudioPlayer::audioEnded, [=]()
        {
            isPlaying = false;
        });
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

void MainWindow::stopAudio()
{
    audioPlayer.stop();
}

void MainWindow::addAudioFileByFilepath(QString filepath)
{
    QFileInfo file(filepath);

    QString filename = file.baseName();

    auto * audioButton = new AudioButton(filename);

    setAudioButton(audioButton);

    decoder.decodeFile(filepath);

    auto audioData = decoder.getAudioData();
    resampler.resampleAudio(audioData);

    audioFiles.push_back({ filename, audioData.channels, audioData.hz, 100 });

    saveRawAudio(audioData, filename);

    audioContentLayout->addWidget(audioButton, 0, Qt::AlignTop);
}

void MainWindow::setAudioButton(AudioButton * audioButton)
{
    QString filename = audioButton->getFilename();

    connect(audioButton, &AudioButton::Remove, [=]()
        {
            removeAudioFile(filename);
            audioContentLayout->removeWidget(audioButton);
            audioButton->deleteLater();
        });

    connect(audioButton, &AudioButton::Play, [=]()
        {
            if (isPlaying)
            {
                if (currentAudioPlaying == filename)
                {
                    stopAudio();
                    isPlaying = false;
                }
                else
                {
                    playAudio(filename);
                    isPlaying = true;
                    currentAudioPlaying = filename;
                }
            }
            else
            {
                if(currentAudioPlaying == filename)
                {
                    replayAudio();
                    isPlaying = true;
                }
                else
                {
                    playAudio(filename);
                    isPlaying = true;
                    currentAudioPlaying = filename;
                }
            }
        });
}

void MainWindow::addAudioFileByFilename(QString filename)
{
    auto * audioButton = new AudioButton(filename);

    setAudioButton(audioButton);

    audioContentLayout->addWidget(audioButton, 0, Qt::AlignTop);
}

void MainWindow::removeAudioFile(QString filename)
{
    database.removeAudioFile(filename);

    for (auto& audioFile : audioFiles)
    {
        if (audioFile.filename == filename)
            audioFiles.removeOne(audioFile);
    }
}

// АААААААААААААА ЦЕ ЖАХ, АУДІОФАЙЛ 80 МЕГАБАЙТ ВАЖИТЬ

void MainWindow::saveRawAudio(AudioData& data, QString filename)
{
    QString filepath = "Raw Audio/" + filename + ".raw";
    QFile file(filepath);
    file.open(QIODevice::WriteOnly);

    file.write(reinterpret_cast<const char *>(data.samples.constData()), data.samples.size() * sizeof(float));
    
    file.close();
}

QList<float> MainWindow::loadRawAudio(QString filename)
{
    QString filepath = "Raw Audio/" + filename + ".raw";
    QFile file(filepath);
    file.open(QIODevice::ReadOnly);

    auto data = file.readAll();
    const float* temp = reinterpret_cast<const float*>(data.constData());
    int count = data.size() / sizeof(float);

    QList<float> list;
    list.reserve(count);
    for (int i = 0; i < count; i++)
        list.append(temp[i]);

    return list;
}

AudioFile MainWindow::getAudioFile(QString filename)
{
    for (auto& audioFile : audioFiles)
        if (audioFile.filename == filename)
            return audioFile;

    return {};
}

void MainWindow::playAudio(QString filename)
{
    auto audioFile = getAudioFile(filename);

    AudioData audioData;
    audioData.samples = loadRawAudio(filename);
    audioData.channels = audioFile.channels;
    audioData.hz = audioFile.hz;
    audioData.position = 0;

    audioPlayer.setAudio(audioData);

    audioPlayer.play();
}
