#pragma once

#include <QWidget>
#include "Result.h"
#include "itoolbox.h"
#include "ui_MLSpecbosWidgets.h"
#include "MLSpecbosLogic.h"
#include <QFutureWatcher>
#include <QObject>
#include <QTimer>

class MLSpecbosWidgets : public Core::IToolBox
{
	Q_OBJECT

public:
	MLSpecbosWidgets(QString toolboxName = "", QWidget* parent = nullptr);
	~MLSpecbosWidgets();

private:
	void init();
	void loadDeviceType();
	void loadCalibrationFile();

private slots:
	void on_btn_connect_clicked();
	void on_btn_disconnect_clicked();
	void on_btnCalibrate_clicked();

private:
	Ui::MLSpecbosWidgetsClass ui;
	bool isOpen;
	ML::MLSpecbos::MeasurementConfig m_measurementConfig;
	ML::MLSpecbos::MeasurementResults* m_measurementResults;
	ML::MLSpecbos::CalibrationInfo* m_CalibrationInfo;
	QFutureWatcher<Result> watcher;
	QTimer* m_checkStateTimer;
};

