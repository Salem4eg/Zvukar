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
    auto * cataloguesWidget = new QWidget;
    cataloguesButtonLayout = new QHBoxLayout(cataloguesWidget);
    catalogues = new QStackedWidget;

    auto * settings = new QPushButton("Налаштування");
    auto * addAudioButton = new QPushButton("Додати аудіо");
    auto * addCatalogueButton = new QPushButton("Додати каталог");

    headerLayout->addStretch(1);
    headerLayout->addWidget(settings);
    headerLayout->addWidget(addAudioButton);
    headerLayout->addWidget(addCatalogueButton);
    headerLayout->addStretch(1);

    auto * scrollArea = new QScrollArea;
    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(catalogues);


    mainLayout->addWidget(header, 1);
    mainLayout->addWidget(cataloguesWidget, 1);
    mainLayout->addWidget(scrollArea, 11);
    mainLayout->addStretch(1);

    connect(addCatalogueButton, &QPushButton::pressed, this, &MainWindow::addCatalogue);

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
                int id = addOrGetAudioFileID(filepath);

                if (id == -1)
                    continue;

                addAudioWidget(id, currentCatalogue);
            }
        });

    
    loadAudioFiles();
    loadShortcuts();
    loadCatalogues();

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
    database.saveCatalogues(audioFilesIDCatalogues);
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

void MainWindow::addAudioWidget(int audioFileID, int catalogue)
{
    auto * audioButton = new AudioButton(audioFiles[audioFileID].filepath, audioFileID, catalogue);
    catalogueLayouts[catalogue]->addWidget(audioButton);
    setAudioButton(audioButton);
}

void MainWindow::setAudioButton(AudioButton * audioButton)
{
    int audioFileID = audioButton->getAudioFileID();
    int catalogue = audioButton->getCatalogue();

    increaseCounter(audioFileID);
    audioButtons[catalogue].insert(audioFileID, audioButton);
    audioFilesIDCatalogues[catalogue].push_back(audioFileID);

    // Підтягує збережену гарячу клавішу для цієї кнопки, якщо така є
    auto shortcut = hotkeys.getShortcut(audioFileID, catalogue);

     if (shortcut.virtualKey != VK_NONAME)
         audioButton->setShortcut(shortcut);

    connect(audioButton, &AudioButton::Remove, this, [=]()
        {
            decreaseCounter(audioFileID);
            audioButtons[catalogue].remove(audioFileID);
            audioFilesIDCatalogues[catalogue].removeOne(audioFileID);
            hotkeys.removeHotKey(audioFileID, catalogue);
            catalogueLayouts[catalogue]->removeWidget(audioButton);
            audioButton->deleteLater();
        });

    connect(audioButton, &AudioButton::removeShortcut, this, [=]()
        {
            hotkeys.removeHotKey(audioFileID, catalogue);
        });

    connect(audioButton, &AudioButton::Play, this, [=]()
        {
            playOrStopAudio(audioFileID);
        });

    connect(audioButton, &AudioButton::ShortcutChanged, this, &MainWindow::registerHotkey);

    connect(audioButton, &AudioButton::keySequenceEditFocusLost, [=]()
        {
            hotkeys.setTemporarilyDisabled(false);
        });

    connect(audioButton, &AudioButton::keySequenceEditFocusRecieved, [=]()
        {
            hotkeys.setTemporarilyDisabled(true);
        });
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

    if (otherAudioFileID == -1 || otherAudioFileID == audioFileID)
        return true;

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

void MainWindow::addCatalogue()
{
    int catalogueIndex = audioButtons.size();
    hotkeys.addCatalogue(catalogueIndex);
    audioButtons.push_back({});
    audioFilesIDCatalogues.push_back({});

    auto * catalogue = new QWidget;
    auto * catalogueLayout = new QVBoxLayout(catalogue);

    catalogueLayouts.push_back(catalogueLayout);
    catalogues->addWidget(catalogue);

    // Треба додати кнопку для переключення на цей каталог
    auto * catalogueButton = new QPushButton(QString::number(catalogues->count()));
    cataloguesButtonLayout->addWidget(catalogueButton);

    currentCatalogue = catalogueIndex;
    catalogues->setCurrentWidget(catalogue);

    connect(catalogueButton, &QPushButton::pressed, [=]()
        {
            catalogues->setCurrentWidget(catalogue);

            int catalogueIndex = catalogues->currentIndex();

            hotkeys.setCatalogue(catalogueIndex);
            currentCatalogue = catalogueIndex;
        });
}

void MainWindow::loadCatalogues()
{
    auto catalogues = database.loadCatalogues();

    for (int catalogueIndex = 0; catalogueIndex < catalogues.size(); catalogueIndex++)
    {
        addCatalogue();
        for (int audioFileID : catalogues[catalogueIndex])
            addAudioWidget(audioFileID, catalogueIndex);
    }

    // Якщо база даних попередньо не була створена, то створюється початковий каталог
    if (catalogues.isEmpty())
        addCatalogue();

    setCatalogue(0);
}

void MainWindow::setCatalogue(int catalogueIndex)
{
    currentCatalogue = 0;
    catalogues->setCurrentIndex(currentCatalogue);
}

void MainWindow::loadShortcuts()
{
    // Це має бути вище за любі дії з класом Hotkeys
    initializeHotkeys();

    hotkeys.loadHotKeys(database.loadShortcuts());
}

void MainWindow::loadAudioFiles()
{
    for (auto & audiofile : database.loadAudioFiles())
    {
        audioFiles.insert(audiofile.id, audiofile);
    }
}

void MainWindow::increaseCounter(int audioFileID)
{
    audioFilesCounter[audioFileID]++;
}

void MainWindow::decreaseCounter(int audioFileID)
{
    audioFilesCounter[audioFileID]--;
    if (audioFilesCounter[audioFileID] == 0)
        removeAudio(audioFileID);
}

int MainWindow::addOrGetAudioFileID(QString filepath)
{
    int audioFileID = database.containsAudioFile(filepath);

    if (audioFileID != -1)
        return audioFileID;

    return addAudioFile(filepath);
}
