#include "MainWindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), decoder(parent), audioPlayer(parent), database(parent), resampler(parent), hotkeys(parent), isPlaying(false), currentAudioPlayingID(-1),
    isChangingToAnotherAudio(false), isAudioEnded(false), isMicrophoneMuted(false), isHeadphonesMuted(false)
{
    setWindowIcon(QIcon("Images/icon.png"));
    QFontDatabase::addApplicationFont("Fonts/Roboto-Regular.ttf");
    int robotoID = QFontDatabase::addApplicationFont("Fonts/Roboto-SemiBold.ttf");

    if (robotoID == -1)
        throw std::runtime_error("Не вдалось зареєструвати шрифт");
    
    resize(650,600);
    setStyleSheet("QWidget { background-color: #FFEDD9; color: black; font-family: 'Roboto'; font-size: 14pt; }"
                  "QPushButton { border-radius: 15px; background-color: #F5E1CA; padding: 8px 16px; }"
                  "QPushButton:hover { background-color: #E4D0B8; }"
                  "QScrollBar:vertical {"
                    "border: none;"
                    "background: #202020;"
                    "width: 7px;"
                    "margin: 0px;"
                    "}"

                    "QScrollBar::handle:vertical {"
                    "background: #F5E1CA;"
                    "min-height: 20px;"
                    "border-radius: 6px;"
                    "margin: 2px;"
                    "border: none;"
                    "}"

                    "QScrollBar::groove:vertical {"
                    "background: transparent;"
                    "}"

                    "QScrollBar::add-line: vertical,"
                    "QScrollBar::sub-line: vertical {"
                    "height: 0;"
                    "background: none;"
                    "}");


    auto * centralWidget = new QWidget(this);
    auto * centralLayout = new QHBoxLayout(centralWidget);

    setCentralWidget(centralWidget);

    leftWidget = new QWidget;
    auto * rightWidget = new QWidget;

    centralLayout->addWidget(leftWidget, 1);
    centralLayout->addWidget(rightWidget, 3);

    leftWidget->setObjectName("leftWidget");
    leftWidget->setStyleSheet("QWidget#leftWidget { border-right: 2px solid black; } ");

    auto * leftLayout = new QVBoxLayout(leftWidget);
    auto * rightLayout = new QVBoxLayout(rightWidget);

    // --- Верхній блок ---
    auto * aboveCataloguesWidget = new QWidget;
    auto * aboveCataloguesLayout = new QVBoxLayout(aboveCataloguesWidget);

    auto * settingsButton = new QPushButton("Налаштування");
    settingsButton->setIcon(QIcon("Images/settings.png"));
    settingsButton->setIconSize({ 24, 24 });
    settingsButton->setStyleSheet("font-family: 'Roboto SemiBold'; font-size: 16pt;");
    settingsButton->setGraphicsEffect(getDropShadowEffect());

    auto * cataloguesTextAndIcon = new QWidget;
    auto * cataloguesTextAndIconLayout = new QHBoxLayout(cataloguesTextAndIcon);

    auto * cataloguesLabel = new QLabel;
    cataloguesLabel->setText("Каталоги");
    cataloguesLabel->setStyleSheet("font-family: 'Roboto SemiBold'; font-size: 14pt;");
    QIcon catalogueIcon("Images/catalogue.png");
    QPixmap pixmap = catalogueIcon.pixmap(24,24);
    auto * cataloguesLabelIcon = new QLabel();
    cataloguesLabelIcon->setPixmap(pixmap);

    cataloguesTextAndIconLayout->addWidget(cataloguesLabelIcon, 0, Qt::AlignRight);
    cataloguesTextAndIconLayout->addWidget(cataloguesLabel, 0, Qt::AlignLeft);

    auto * frame = new QFrame;
    frame->setFrameStyle(QFrame::HLine | QFrame::Plain);
    frame->setLineWidth(2);
    frame->setFixedWidth(200);

    aboveCataloguesLayout->addWidget(settingsButton);
    aboveCataloguesLayout->addSpacing(10);
    aboveCataloguesLayout->addWidget(frame, 0, Qt::AlignCenter);
    aboveCataloguesLayout->addWidget(cataloguesTextAndIcon, 0, Qt::AlignHCenter);


    // --- Середній блок ---
    auto * addCatalogueButton = new QPushButton("Додати каталог");
    addCatalogueButton->setIcon(QIcon("Images/add_plus.png"));
    addCatalogueButton->setIconSize({ 24, 24 });
    addCatalogueButton->setGraphicsEffect(getDropShadowEffect());


    // --- Нижній блок ---
    catalogueButtonsArea = new QScrollArea;
    cataloguesWidget = new QWidget;
    cataloguesLayout = new QVBoxLayout(cataloguesWidget);

    catalogueButtonsArea->setWidget(cataloguesWidget);
    catalogueButtonsArea->setWidgetResizable(true);

    catalogueButtonsArea->setFrameShape(QFrame::NoFrame);

    // --- Розміщення ---
    leftLayout->addWidget(aboveCataloguesWidget);
    leftLayout->addWidget(addCatalogueButton);
    leftLayout->addWidget(catalogueButtonsArea, 1);



    auto * catalogueControls = new QWidget;
    catalogueAudios = new QScrollArea;
    auto * audioControls = new QWidget;

    audioControls->setMaximumWidth(600);
    audioControls->setObjectName("audioControls");
    audioControls->setStyleSheet("QWidget#audioControls { border-top: 2px solid black; }");

    catalogueControls->setObjectName("catalogueControls");
    catalogueControls->setStyleSheet("QWidget#catalogueControls { border-bottom: 2px solid black; }");

    catalogueAudios->setFrameShape(QFrame::NoFrame);

    rightLayout->addWidget(catalogueControls);
    rightLayout->addWidget(catalogueAudios);
    rightLayout->addWidget(audioControls, 0, Qt::AlignHCenter);

    auto * catalogueControlsLayout = new QHBoxLayout(catalogueControls);

    auto * renameCatalogueButton =  new QPushButton("Переназвати");
    renameCatalogueButton->setIcon(QIcon("Images/rename.png"));
    renameCatalogueButton->setIconSize({24,24});
    renameCatalogueButton->setStyleSheet("font-family: 'Roboto SemiBold'; font-size: 14pt;");
    renameCatalogueButton->setGraphicsEffect(getDropShadowEffect());

    auto * addAudioButton =  new QPushButton("Додати аудіо");
    addAudioButton->setIcon(QIcon("Images/add.png"));
    addAudioButton->setIconSize({ 24,24 });
    addAudioButton->setStyleSheet("font-family: 'Roboto SemiBold'; font-size: 14pt;");
    addAudioButton->setGraphicsEffect(getDropShadowEffect());

    auto * deleteCatalogueButton =  new QPushButton("Видалити");
    deleteCatalogueButton->setIcon(QIcon("Images/delete.png"));
    deleteCatalogueButton->setIconSize({ 24,24 });
    deleteCatalogueButton->setStyleSheet("font-family: 'Roboto SemiBold'; font-size: 14pt;");
    deleteCatalogueButton->setGraphicsEffect(getDropShadowEffect());

    catalogueControlsLayout->addWidget(renameCatalogueButton, 1, Qt::AlignLeft);
    catalogueControlsLayout->addWidget(addAudioButton);
    catalogueControlsLayout->addWidget(deleteCatalogueButton, 1, Qt::AlignRight);

    catalogueControlsLayout->setContentsMargins(5,5,5, 20);

    catalogues = new QStackedWidget;

    catalogueAudios->setWidget(catalogues);
    catalogueAudios->setWidgetResizable(true);


    auto * audioControlsLayout = new QHBoxLayout(audioControls);

    auto * toggleMicrophoneButton = new QPushButton(QIcon("Images/microphone_on.png"), "");
    auto * toggleHeadphonesButton = new QPushButton(QIcon("Images/headphones_on.png"), "");
    toggleAudio = new QPushButton(QIcon("Images/play.png"), "");
    auto * volumeWidget = new QWidget;

    auto * volumeLayout = new QHBoxLayout(volumeWidget);

    auto * volumeSlider = new QSlider(Qt::Horizontal);
    auto * volumeLabel = new QLabel("100%");

    volumeLayout->addWidget(volumeSlider);
    volumeLayout->addWidget(volumeLabel);

    volumeWidget->setStyleSheet("QWidget { background-color: #F5E1CA; border-radius: 15px; }");
    volumeSlider->setStyleSheet("QSlider::groove:horizontal { background: #F9F0E6; height: 6px; border-radius: 3px; }"
                                "QSlider::handle:horizontal { background: #F9F0E6; width: 30px; height: 20px; border-radius: 7px;"
                                "border: 1px solid #E4D0B8; margin: -7px 0px; }");

    volumeWidget->setGraphicsEffect(getDropShadowEffect());
    toggleMicrophoneButton->setGraphicsEffect(getDropShadowEffect());
    toggleHeadphonesButton->setGraphicsEffect(getDropShadowEffect());
    toggleAudio->setGraphicsEffect(getDropShadowEffect());

    volumeSlider->setValue(100);
    volumeSlider->setMinimum(0);
    volumeSlider->setMaximum(100);
    volumeSlider->setFixedWidth(200);
    volumeLabel->setMinimumWidth(48);

    audioControlsLayout->addWidget(toggleMicrophoneButton, 0, Qt::AlignLeft);
    audioControlsLayout->addWidget(toggleHeadphonesButton, 0, Qt::AlignLeft);
    audioControlsLayout->addSpacing(60);
    audioControlsLayout->addWidget(toggleAudio, 0, Qt::AlignRight);
    audioControlsLayout->addWidget(volumeWidget, 0, Qt::AlignRight);

    audioControlsLayout->setContentsMargins(5,20,5,5);

    connect(renameCatalogueButton, &QPushButton::pressed, this, &MainWindow::renameCatalogue);

    connect(deleteCatalogueButton, &QPushButton::pressed, this, &MainWindow::deleteCatalogue);

    connect(volumeSlider, &QSlider::valueChanged, [=](int value)
        {
            volumeLabel->setText(QString::number(value) + "%");
        });

    connect(volumeSlider, &QSlider::valueChanged, &audioPlayer, &AudioPlayer::setVolume);

    connect(toggleAudio, &QPushButton::pressed, [=]()
        {
            if (isPlaying)
            {
                stopAudio();
            }
            else if (isAudioEnded)
            {
                replayAudio();
            }
            else if (currentAudioPlayingID != -1)
            {
                resumeAudio();
            }
        });

    connect(toggleMicrophoneButton, &QPushButton::pressed, [=]()
        {
            if (isMicrophoneMuted)
            {
                toggleMicrophoneButton->setIcon(QIcon("Images/microphone_on.png"));
            }
            else
            {
                toggleMicrophoneButton->setIcon(QIcon("Images/microphone_off.png"));
            }

            isMicrophoneMuted = !isMicrophoneMuted;

            audioPlayer.muteMicrophone(isMicrophoneMuted);
        });

    connect(toggleHeadphonesButton, &QPushButton::pressed, [=]()
        {
            if (isHeadphonesMuted)
            {
                toggleHeadphonesButton->setIcon(QIcon("Images/headphones_on.png"));
            }
            else
            {
                toggleHeadphonesButton->setIcon(QIcon("Images/headphones_off.png"));
            }

            isHeadphonesMuted = !isHeadphonesMuted;

            audioPlayer.muteHeadphones(isHeadphonesMuted);
        });

    connect(addCatalogueButton, &QPushButton::pressed, [=]()
        {
            addCatalogue();
        });
    connect(addAudioButton, &QPushButton::pressed, this, &MainWindow::getAudioFromFileDialog);
    connect(&audioPlayer, &AudioPlayer::audioEnded, [=]()
        {
            isPlaying = false;
            toggleAudio->setIcon(QIcon("Images/play.png"));
            isAudioEnded = true;
        });
    connect(&audioPlayer, &AudioPlayer::streamStopped, [=]()
        {
            // Якщо потік завершився, щоб одразу перейти на наступне аудіо, то прапорець знімати не можна, бо аудіо гратиме
            if (!isChangingToAnotherAudio)
            {
                isPlaying = false;
                toggleAudio->setIcon(QIcon("Images/play.png"));
            }
        });
    connect(&resampler, &Resampler::partResampled, this, &MainWindow::onPartResampled);
    connect(&hotkeys, &Hotkeys::Activated, this, &MainWindow::playOrStopAudio);

    settingsWidget = new Settings(this);
    
    connect(settingsButton, &QPushButton::pressed, settingsWidget, &Settings::exec);
    connect(settingsWidget, &Settings::microphoneChanged, &audioPlayer, &AudioPlayer::setMicrophoneDevice);
    connect(settingsWidget, &Settings::headphonesChanged, &audioPlayer, &AudioPlayer::setHeadphonesDevice);
    
    
    loadAudioFiles();
    loadShortcuts();
    loadCatalogues();
    loadChosenDevices();

    if (!audioPlayer.isValidChosenDevices())
        settingsWidget->exec();
}

MainWindow::~MainWindow()
{
    database.saveAudioFiles(audioFiles.values());
    database.saveShortcuts(hotkeys.getHotkeys());
    database.saveCatalogues(audioFilesIDCatalogues);
    database.saveChosenDevices(settingsWidget->getMicrophoneDeviceIndex(), settingsWidget->getHeadphoneDeviceIndex());
}

void MainWindow::playOrStopAudio(int audioFileID)
{
    if (!audioPlayer.isValidChosenDevices())
    {
        invalidChosenDevices();
        return;
    }

    QString filepath = audioFiles[audioFileID].filepath;
    isChangingToAnotherAudio = false;

    if (isPlaying)
    {
        if (currentAudioPlayingID == audioFileID)
        {
            stopAudio();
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
        }
        else
        {
            playAudio(filepath);
            currentAudioPlayingID = audioFileID;
        }
    }
}

void MainWindow::resumeAudio()
{
    isPlaying = true;
    toggleAudio->setIcon(QIcon("Images/pause.png"));
    audioPlayer.play();
}

void MainWindow::replayAudio()
{
    isPlaying = true;
    isAudioEnded = false;
    toggleAudio->setIcon(QIcon("Images/pause.png"));
    audioPlayer.replay();
}

void MainWindow::removeShortcut(int audioFileID)
{
    hotkeys.removeHotKey(audioFileID, currentCatalogue);
}

void MainWindow::addAudioWidget(int audioFileID, int catalogue)
{
    if (!catalogueLayouts[catalogue]->isEmpty())
    {
        auto item = catalogueLayouts[catalogue]->takeAt(catalogueLayouts[catalogue]->count() - 1);

        if (item->widget())
            item->widget()->deleteLater();

        delete item;
    }

    auto * audioButton = new AudioButton(audioFiles[audioFileID].filepath, audioFileID, catalogue);

    setAudioButton(audioButton);

    catalogueLayouts[catalogue]->addWidget(audioButton, 0, Qt::AlignHCenter);
    catalogueLayouts[catalogue]->addStretch(1);
}

void MainWindow::setAudioButton(AudioButton * audioButton)
{
    int audioFileID = audioButton->getAudioFileID();
    int catalogue = audioButton->getCatalogue();

    increaseCounter(audioFileID);
    audioButtons[catalogue].insert(audioFileID, audioButton);
    audioFilesIDCatalogues[catalogue].audioFilesID.push_back(audioFileID);

    audioButton->setGraphicsEffect(getDropShadowEffect());


    // Підтягує збережену гарячу клавішу для цієї кнопки, якщо така є
    auto shortcut = hotkeys.getShortcut(audioFileID, catalogue);

     if (shortcut.virtualKey != VK_NONAME)
         audioButton->setShortcut(shortcut);

    connect(audioButton, &AudioButton::Remove, this, [=]()
        {
            decreaseCounter(audioFileID);
            audioButtons[catalogue].remove(audioFileID);
            audioFilesIDCatalogues[catalogue].audioFilesID.removeOne(audioFileID);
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
    isPlaying = false;
    isAudioEnded = false;
    toggleAudio->setIcon(QIcon("Images/play.png"));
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

void MainWindow::getAudioFromFileDialog()
{
    QStringList filepaths = QFileDialog::getOpenFileNames(
        this,
        "Оберіть аудіофайл(и)",
        "/home",
        "Аудіофайли (*.mp3);;Усі файли(*.*)"
    );

    if (filepaths.isEmpty())
        return;

    for (auto filepath : filepaths)
    {
        int id = addOrGetAudioFileID(filepath);

        if (id == -1)
            continue;

        addAudioWidget(id, currentCatalogue);
    }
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

void MainWindow::onPartResampled()
{
    // Зміна частот дорога операція, тому аудіо оброблюється і подається по одній секунді до плеєра

	if (!isPlaying)
		return;

    auto resampledPart = resampler.takeResampledPart();

    // Сигнал partResampled може опрацюватись після того, як очиститься буфер ресемплера і до того, як 
    // обробиться нове аудіо
	if (resampledPart.empty())
		return;

    audioPlayer.addPartOfAudio(resampledPart);

    if (!asyncAudioPlaying)
    {
        asyncAudioPlaying = true;
        audioPlayer.play();
    }
}

void MainWindow::playAudio(QString filepath)
{
    // Якщо прийшло нове аудіо, доки минуле обробляється, то треба зупиняти обробку
    resampler.stopResampling();

    toggleAudio->setIcon(QIcon("Images/pause.png"));

    qDebug() << "-----Decoding audiofile:";
    startDebugTimer();

    decoder.decodeFile(filepath);
    auto audioData = decoder.getAudioData();

    stopDebugTimer();

    if (asyncAudioPlaying)
        asyncAudioPlaying = false;

    isPlaying = true;
    isAudioEnded = false;
    // Виставлення параметрів обов'язково має бути швидше, до використання ресемплера
    // він може видати дані й запустити плеєр, доки плеєр ще не готовий
    audioPlayer.setAudioParameters(audioData);
    resampler.resampleByParts(audioData);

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

void MainWindow::addCatalogue(QString catalogueName)
{
    removeCataloguesLayoutStretch();
    
    int catalogueIndex = audioButtons.size();
    hotkeys.addCatalogue(catalogueIndex);
    audioButtons.push_back({});
    audioFilesIDCatalogues.push_back({catalogueIndex});



    auto * catalogue = new QWidget;
    auto * catalogueLayout = new QVBoxLayout(catalogue);

    catalogueLayouts.push_back(catalogueLayout);
    catalogueWidgets.push_back(catalogue);

    auto * catalogueButton = new QPushButton("Новий каталог");
    catalogueButtons.push_back(catalogueButton);
    cataloguesLayout->addWidget(catalogueButton);
    cataloguesLayout->addStretch(1);

    catalogueButton->setGraphicsEffect(getDropShadowEffect());

    if (!catalogueName.isEmpty())
    {
        audioFilesIDCatalogues[catalogueIndex].name = catalogueName;
        catalogueButton->setText(catalogueName);
    }
    else
        audioFilesIDCatalogues[catalogueIndex].name = "Новий каталог";

    catalogues->addWidget(catalogue);
    setCatalogue(catalogueIndex);

    connect(catalogueButton, &QPushButton::pressed, [=]()
        {
            int index = catalogues->indexOf(catalogue);
            setCatalogue(index);
        });

    if (catalogues->count() != 1 && catalogueName.isEmpty())
    {
        bool isRenamed = renameCatalogue();

        if (!isRenamed)
            deleteCatalogue();
    }
}

void MainWindow::deleteCatalogue()
{
    // Один каталог мусить існувати
    if (catalogues->count() == 1)
        return;

    hotkeys.removeCatalogue(currentCatalogue);
    audioButtons.removeAt(currentCatalogue);
    audioFilesIDCatalogues.removeAt(currentCatalogue);

    auto catalogueButton = catalogueButtons[currentCatalogue];

    catalogueLayouts.removeAt(currentCatalogue);
    catalogueWidgets.removeAt(currentCatalogue);
    catalogueButtons.removeAt(currentCatalogue);
    cataloguesLayout->removeWidget(catalogueButton);

    auto catalogue = catalogues->widget(currentCatalogue);

    catalogues->removeWidget(catalogue);

    catalogueButton->deleteLater();

    if (currentCatalogue != 0)
        currentCatalogue--;

    setCatalogue(currentCatalogue);
}

bool MainWindow::renameCatalogue()
{
    QInputDialog dialog(this);

    dialog.setWindowTitle("Назва каталогу");
    dialog.setLabelText("Введіть ім'я каталогу:");
    dialog.setOkButtonText("Гаразд");
    dialog.setCancelButtonText("Скасувати");

    auto lineEdit = dialog.findChild<QLineEdit*>();

    if (lineEdit)
        lineEdit->setMaxLength(18);

    auto result = dialog.exec();

    if (result == QDialog::Accepted)
    {
        QString text = dialog.textValue();

        if (!text.isEmpty())
        {
            catalogueButtons[currentCatalogue]->setText(text);
            audioFilesIDCatalogues[currentCatalogue].name = text;
        }

        return true;
    }

    return false;
}

void MainWindow::loadCatalogues()
{
    auto catalogues = database.loadCatalogues();

    for (int catalogueIndex = 0; catalogueIndex < catalogues.size(); catalogueIndex++)
    {
        addCatalogue(catalogues[catalogueIndex].name);
        for (int audioFileID : catalogues[catalogueIndex].audioFilesID)
            addAudioWidget(audioFileID, catalogueIndex);
    }

    // Якщо база даних попередньо не була створена, то створюється початковий каталог
    if (catalogues.isEmpty())
        addCatalogue();

    setCatalogue(0);
}

void MainWindow::setCatalogue(int catalogueIndex)
{
    catalogueButtons[currentCatalogue]->setStyleSheet("QPushButton { border: none; }");

    currentCatalogue = catalogueIndex;
    catalogues->setCurrentIndex(catalogueIndex);
    hotkeys.setCatalogue(catalogueIndex);

    catalogueButtons[currentCatalogue]->setStyleSheet("QPushButton { border: 1px solid black; }");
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

void MainWindow::loadChosenDevices()
{
    auto devices = database.loadChosenDevices();

    if (devices.first != -1 && devices.second != -1)
    {
        settingsWidget->setMicrophone(devices.first, "");
        settingsWidget->setHeadphone(devices.second, "");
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

void MainWindow::removeCataloguesLayoutStretch()
{
    if (cataloguesLayout->isEmpty())
        return;

    auto item = cataloguesLayout->takeAt(cataloguesLayout->count() - 1);

    delete item;
}

void MainWindow::invalidChosenDevices()
{
    QMessageBox::warning(this, "Не обрані пристрої", "Оберіть у налаштуваннях навушники та мікрофон", QMessageBox::Ok, QMessageBox::NoButton);
}

QGraphicsDropShadowEffect * MainWindow::getDropShadowEffect()
{
    auto * shadow = new QGraphicsDropShadowEffect;

    shadow->setBlurRadius(4);
    shadow->setOffset(0, 2);

    return shadow;
}

void MainWindow::startDebugTimer()
{
    timer.start();
}

void MainWindow::stopDebugTimer()
{
    auto time_elapsed = timer.elapsed();
    int time_elapsed_sec = time_elapsed / 1000;
    int ms_remaining = time_elapsed % 1000;

    qDebug() << "-----Time: " << time_elapsed_sec << "s " << ms_remaining << "ms";
}
