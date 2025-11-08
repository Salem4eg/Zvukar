#pragma once

#include <QDialog>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QGraphicsDropShadowEffect>
#include <QMessageBox>
#include "portaudio.h"

class Settings : public QDialog
{
	Q_OBJECT

public:
	Settings(QWidget *parent = nullptr);
	~Settings();

public slots:
	void setMicrophone(int deviceIndex, QString deviceName);
	void setHeadphone(int deviceIndex, QString deviceName);

	int getMicrophoneDeviceIndex();
	int getHeadphoneDeviceIndex();
signals:
	void microphoneChanged(int deviceIndex);
	void headphonesChanged(int deviceIndex);

private:
	int microphoneIndex;
	int headphonesIndex;

	QStackedWidget * stackedWidget;
	QVBoxLayout * microphonesLayout;
	QVBoxLayout * headphonesLayout;

private slots:
	void setMicrophoneButtons();
	void setHeadphoneButtons();
	void addMicrophone(QString name, int index);
	void addHeadphone(QString name, int index);

	void setMainWidget();
	void setMicrophoneListWidget();
	void setHeadphoneListWidget();

	QGraphicsDropShadowEffect * getDropShadowEffect();
	QString getDeviceName(int deviceIndex);

	void invalidChosenDevices();

signals:
	void setChosenMicrophone(const QString& deviceName);
	void setChosenHeadphone(const QString& deviceName);
};

