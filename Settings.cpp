#include "Settings.h"

Settings::Settings(QWidget *parent)
	: QDialog(parent), microphoneIndex(-1), headphonesIndex(-1)
{
	setFixedSize(470, 350);
	auto * centralLayout = new QVBoxLayout(this);

	stackedWidget = new QStackedWidget(this);

	centralLayout->addWidget(stackedWidget, 1, Qt::AlignCenter);

	// -- Основні віджети --
	QWidget * settingsWidget = new QWidget;
	QWidget * microphonesListWidget = new QWidget;
	QWidget * headphonesListWidget = new QWidget;

	stackedWidget->addWidget(settingsWidget);
	stackedWidget->addWidget(microphonesListWidget);
	stackedWidget->addWidget(headphonesListWidget);

	// -- Налаштування --
	QVBoxLayout * settingsLayout = new QVBoxLayout(settingsWidget);

	auto * settingsLabel = new QLabel("Налаштування");
	auto * microphoneSettingsWidget = new QWidget;
	auto * headphonesSettingsWidget = new QWidget;
	QPushButton * closeButton = new QPushButton("Закрити");


	settingsLabel->setStyleSheet("font-family: 'Roboto SemiBold'; font-size: 14pt;");

	microphoneSettingsWidget->setMinimumWidth(250);
	microphoneSettingsWidget->setStyleSheet("QWidget { border-radius: 15px; background-color: #F5E1CA }");
	microphoneSettingsWidget->setGraphicsEffect(getDropShadowEffect());

	headphonesSettingsWidget->setMinimumWidth(250);
	headphonesSettingsWidget->setStyleSheet("QWidget { border-radius: 15px; background-color: #F5E1CA }");
	headphonesSettingsWidget->setGraphicsEffect(getDropShadowEffect());


	closeButton->setGraphicsEffect(getDropShadowEffect());

	settingsLayout->addWidget(settingsLabel, 1, Qt::AlignHCenter);
	settingsLayout->addWidget(microphoneSettingsWidget, 1, Qt::AlignHCenter);
	settingsLayout->addWidget(headphonesSettingsWidget, 1, Qt::AlignHCenter);
	settingsLayout->addWidget(closeButton, 0, Qt::AlignHCenter);

	connect(closeButton, &QPushButton::pressed, [=]()
		{
			if (microphoneIndex == -1 || headphonesIndex == -1)
				invalidChosenDevices();
			else
				reject();
		});


	// -- Налаштування мікрофонів --
	auto * microphoneSettingsLayout = new QVBoxLayout(microphoneSettingsWidget);

	auto * microphoneLabel = new QLabel("Мікрофон <img src = 'Images/microphone_on.png' width = '14' height = '19'>");
	auto * chosenMicrophone = new QLabel("Обрано: -");
	auto * chooseMicrophone = new QPushButton("Обрати інший");

	microphoneSettingsLayout->addWidget(microphoneLabel, 1, Qt::AlignHCenter);
	microphoneSettingsLayout->addWidget(chosenMicrophone, 1, Qt::AlignHCenter);
	microphoneSettingsLayout->addWidget(chooseMicrophone, 1, Qt::AlignHCenter);
	
	chooseMicrophone->setStyleSheet("QPushButton { background-color: #F9F0E6; }"
									"QPushButton:hover { background-color: #FFFAF4; }");
	chooseMicrophone->setGraphicsEffect(getDropShadowEffect());

	connect(chooseMicrophone, &QPushButton::pressed, this, &Settings::setMicrophoneListWidget);
	connect(this, &Settings::setChosenMicrophone, chosenMicrophone, &QLabel::setText);

	// -- Налаштування навушників --
	auto * headphonesSettingsLayout = new QVBoxLayout(headphonesSettingsWidget);

	auto * headphonesLabel = new QLabel("Навушники <img src = 'Images/headphones_on.png' width = '18' height = '18'>");
	auto * chosenHeadphones = new QLabel("Обрано: -");
	auto * chooseHeadphones = new QPushButton("Обрати інші");

	headphonesSettingsLayout->addWidget(headphonesLabel, 1, Qt::AlignHCenter);
	headphonesSettingsLayout->addWidget(chosenHeadphones, 1, Qt::AlignHCenter);
	headphonesSettingsLayout->addWidget(chooseHeadphones, 1, Qt::AlignHCenter);

	chooseHeadphones->setStyleSheet("QPushButton { background-color: #F9F0E6; }"
									"QPushButton:hover { background-color: #FFFAF4; }");
	chooseHeadphones->setGraphicsEffect(getDropShadowEffect());

	connect(chooseHeadphones, &QPushButton::pressed, this, &Settings::setHeadphoneListWidget);
	connect(this, &Settings::setChosenHeadphone, chosenHeadphones, &QLabel::setText);

	// -- Список мікрофонів --
	auto microphonesListLayout = new QVBoxLayout(microphonesListWidget);

	auto * microphonesListLabel = new QLabel("Мікрофони");
	auto * microphonesArea = new QScrollArea;
	auto * microphonesBackButton = new QPushButton("Повернутись");

	auto * microphonesWidget = new QWidget;
	microphonesLayout = new QVBoxLayout(microphonesWidget);

	microphonesArea->setWidget(microphonesWidget);
	microphonesArea->setWidgetResizable(true);

	microphonesListLayout->addWidget(microphonesListLabel, 0, Qt::AlignHCenter | Qt::AlignTop);
	microphonesListLayout->addWidget(microphonesArea);
	microphonesListLayout->addWidget(microphonesBackButton, 0, Qt::AlignHCenter | Qt::AlignBottom);

	microphonesArea->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);

	microphonesBackButton->setGraphicsEffect(getDropShadowEffect());
	connect(microphonesBackButton, &QPushButton::pressed, this, &Settings::setMainWidget);

	// -- Список навушників --
	auto headphonesListLayout = new QVBoxLayout(headphonesListWidget);

	auto * headphonesListLabel = new QLabel("Навушники");
	auto * headphonesArea = new QScrollArea;
	auto * headphonesBackButton = new QPushButton("Повернутись");

	auto * headphonesWidget = new QWidget;
	headphonesLayout = new QVBoxLayout(headphonesWidget);

	headphonesArea->setWidget(headphonesWidget);
	headphonesArea->setWidgetResizable(true);

	headphonesListLayout->addWidget(headphonesListLabel, 0, Qt::AlignHCenter | Qt::AlignTop);
	headphonesListLayout->addWidget(headphonesArea);
	headphonesListLayout->addWidget(headphonesBackButton, 0, Qt::AlignHCenter | Qt::AlignBottom);

	headphonesArea->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);

	headphonesBackButton->setGraphicsEffect(getDropShadowEffect());
	connect(headphonesBackButton, &QPushButton::pressed, this, &Settings::setMainWidget);

	connect(this, &Settings::rejected, this, &Settings::setMainWidget);

	// -- Заповнення списків пристроїв --
	setMicrophoneButtons();
	setHeadphoneButtons();
}

Settings::~Settings()
{}

void Settings::setMicrophoneButtons()
{
	int deviceCount = Pa_GetDeviceCount();

	for (int i = 0; i < deviceCount; i++)
	{
		auto deviceInfo = Pa_GetDeviceInfo(i);
		auto hostIndex = deviceInfo->hostApi;
		auto host = Pa_GetHostApiInfo(hostIndex);

		if (deviceInfo->maxOutputChannels != 0)
			addMicrophone(deviceInfo->name, i);
	}
	microphonesLayout->addStretch(1);
}

void Settings::setHeadphoneButtons()
{
	int deviceCount = Pa_GetDeviceCount();

	for (int i = 0; i < deviceCount; i++)
	{
		auto deviceInfo = Pa_GetDeviceInfo(i);
		auto hostIndex = deviceInfo->hostApi;
		auto host = Pa_GetHostApiInfo(hostIndex);

		if (deviceInfo->maxOutputChannels != 0)
			addHeadphone(deviceInfo->name, i);
	}
	headphonesLayout->addStretch(1);
}

void Settings::addMicrophone(QString name, int index)
{
	if (!name.contains("VB-Audio Virtual Cable"))
		return;

	auto * deviceButton = new QPushButton(name);
	deviceButton->setMinimumWidth(225);
	deviceButton->setStyleSheet("QPushButton { font-size: 16px; }");

	microphonesLayout->addWidget(deviceButton, 0, Qt::AlignHCenter);

	deviceButton->setGraphicsEffect(getDropShadowEffect());

	connect(deviceButton, &QPushButton::pressed, [=]()
		{
			setMainWidget();
			setMicrophone(index, name);
		});
}

void Settings::addHeadphone(QString name, int index)
{
	if (name.contains("VB-Audio Virtual Cable"))
		return;

	auto * deviceButton = new QPushButton(name);
	deviceButton->setMinimumWidth(225);
	deviceButton->setStyleSheet("QPushButton { font-size: 16px; }");

	headphonesLayout->addWidget(deviceButton, 0, Qt::AlignHCenter);

	deviceButton->setGraphicsEffect(getDropShadowEffect());

	connect(deviceButton, &QPushButton::pressed, [=]()
		{
			setMainWidget();
			setHeadphone(index, name);
		});
}

void Settings::setMainWidget()
{
	stackedWidget->setCurrentIndex(0);
}

void Settings::setMicrophoneListWidget()
{
	stackedWidget->setCurrentIndex(1);
}

void Settings::setHeadphoneListWidget()
{
	stackedWidget->setCurrentIndex(2);
}

void Settings::setMicrophone(int deviceIndex, QString deviceName)
{
	if (deviceName.isEmpty())
		deviceName = getDeviceName(deviceIndex);

	setChosenMicrophone(deviceName);
	microphoneChanged(deviceIndex);
	microphoneIndex = deviceIndex;
}

void Settings::setHeadphone(int deviceIndex, QString deviceName)
{
	if (deviceName.isEmpty())
		deviceName = getDeviceName(deviceIndex);

	setChosenHeadphone(deviceName);
	headphonesChanged(deviceIndex);
	headphonesIndex = deviceIndex;
}

int Settings::getMicrophoneDeviceIndex()
{
	return microphoneIndex;
}


int Settings::getHeadphoneDeviceIndex()
{
	return headphonesIndex;
}

QGraphicsDropShadowEffect * Settings::getDropShadowEffect()
{
	auto * shadow = new QGraphicsDropShadowEffect;

	shadow->setBlurRadius(4);
	shadow->setOffset(0, 2);

	return shadow;
}

QString Settings::getDeviceName(int deviceIndex)
{
	auto deviceInfo = Pa_GetDeviceInfo(deviceIndex);

	return deviceInfo->name;
}

void Settings::invalidChosenDevices()
{
	QMessageBox::warning(this, "Не обрані пристрої", "Оберіть у налаштуваннях навушники та мікрофон", QMessageBox::Ok, QMessageBox::NoButton);
}