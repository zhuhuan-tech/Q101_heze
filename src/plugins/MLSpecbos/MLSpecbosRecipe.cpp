#include "MLSpecbosRecipe.h"
#include "MLSpecbosLogic.h"
#include "loggingwrapper.h"
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QFileInfo>
#include <QStringList>

using namespace Specbos;
using namespace ML::MLSpecbos;

SpecbosRecipe* SpecbosRecipe::self = nullptr;
SpecbosRecipe* SpecbosRecipe::getInstance()
{
	if (!self)
	{
		self = new SpecbosRecipe();
	}
	return self;
}

SpecbosRecipe::SpecbosRecipe(QObject* parent)
	: QObject(parent)
{
	ObjectManager::getInstance()->registerObject("SpecbosRecipe", static_cast<void*>(this));
}

SpecbosRecipe::~SpecbosRecipe()
{
}

QString SpecbosRecipe::getNodeValueByName(BT::TreeNode& node, std::string name)
{
	auto f_value = node.getInput<std::string>(name);
	if (!f_value)
	{
		throw BT::RuntimeError("Missing input [", name, "]: ", f_value.error());
	}
	return QString::fromStdString(f_value.value());
}

NodeStatus SpecbosRecipe::MLSpecbos_Connect(BT::TreeNode& node)
{
	QString com = getNodeValueByName(node, "com");
	auto* logic = MLSpecbosLogic::getInstance();
	const WORD port = static_cast<WORD>(com.toInt());

	if (logic->Isopen())
	{
		if (logic->GetDeviceInfo().wPort == port)
		{
			LoggingWrapper::instance()->info(
				"Recipe [ Specbos : Specbos Connect ] specbos already open, skip");
			return BT::NodeStatus::SUCCESS;
		}
		if (!logic->Close())
		{
			LoggingWrapper::instance()->error(
				"Recipe [ Specbos : Specbos Connect ] close specbos failed before reopen");
			return BT::NodeStatus::FAILURE;
		}
	}

	// 只在未打开时初始化
	logic->Init("D:\\jeticonfig.ini");   
	if (!logic->Open("COM" + com.toStdString()))
	{
		LoggingWrapper::instance()->error(
			"Recipe [ Specbos : Specbos Connect ] open specbos failed");
		return BT::NodeStatus::FAILURE;
	}
	return BT::NodeStatus::SUCCESS;
}

NodeStatus SpecbosRecipe::MLSpecbos_Disconnect(BT::TreeNode& node)
{
	if (!MLSpecbosLogic::getInstance()->Close())
	{
		QString message = QString("Recipe [ Specbos : Specbos Disconnect ] run error, close specbos failed");
		LoggingWrapper::instance()->error(message);
		return BT::NodeStatus::FAILURE;
	}
	return BT::NodeStatus::SUCCESS;
}

NodeStatus SpecbosRecipe::MLSpecbos_LoadCalibration(BT::TreeNode& node)
{
	QString deviceType = getNodeValueByName(node, "deviceType");
	QString fileNum = getNodeValueByName(node, "fileNum");
	QString average = getNodeValueByName(node, "average");
	QString freq = getNodeValueByName(node, "freq");
	QString integTime = getNodeValueByName(node, "integTime");

	if (!MLSpecbosLogic::getInstance()->SetDeviceType(DeviceType(deviceType.toInt())))
	{
		QString message = QString("Recipe [ Specbos : Specbos_LoadCalibration ] run error, set deviceType failed");
		LoggingWrapper::instance()->error(message);
		return BT::NodeStatus::FAILURE;
	}

	MLSpecbosLogic::getInstance()->LoadCalibrationFile();

	if (!MLSpecbosLogic::getInstance()->SetCalibrationFileNumber(fileNum.toInt()))
	{
		QString message = QString("Recipe [ Specbos : Specbos_LoadCalibration ] run error, set calibration file number failed");
		LoggingWrapper::instance()->error(message);
		return BT::NodeStatus::FAILURE;
	}

	if (!MLSpecbosLogic::getInstance()->SetAverage(average.toInt()))
	{
		QString message = QString("Recipe [ Specbos : Specbos_LoadCalibration ] run error, set average failed");
		LoggingWrapper::instance()->error(message);
		return BT::NodeStatus::FAILURE;
	}

	if (!MLSpecbosLogic::getInstance()->SetSyncFreq(freq.toFloat()))
	{
		QString message = QString("Recipe [ Specbos : Specbos_LoadCalibration ] run error, set freq failed");
		LoggingWrapper::instance()->error(message);
		return BT::NodeStatus::FAILURE;
	}

	if (!MLSpecbosLogic::getInstance()->SetFixedTintConf(integTime.toFloat()))
	{
		QString message = QString("Recipe [ Specbos : Specbos_LoadCalibration ] run error, set fixedTint failed");
		LoggingWrapper::instance()->error(message);
		return BT::NodeStatus::FAILURE;
	}

	return BT::NodeStatus::SUCCESS;
}

NodeStatus SpecbosRecipe::MLSpecbos_Measurement(BT::TreeNode& node)
{
	QString OrientalPostion = getNodeValueByName(node, "OrientalPostion");
	QString BD3EPostion = getNodeValueByName(node, "BD3EPostion");
	QString path = getNodeValueByName(node, "path");

	// 检查文件夹是否存在，不存在则创建
	QDir dir(path);
	if (!dir.exists())
	{
		if (!dir.mkpath("."))
		{
			QString message = QString("Recipe [ Specbos : Specbos_Measurement ] run error, create directory failed: %1")
				.arg(path);
			LoggingWrapper::instance()->error(message);
			return BT::NodeStatus::FAILURE;
		}
	}

	QString file_path = path + "\\" + "Wavelength_" + OrientalPostion + ".csv";
	QString file_path2 = path + "\\" + "Chrom_" + OrientalPostion + ".csv";
	MLSpecbosLogic::getInstance()->TakeMeasurement();
	MeasurementResults* res = MLSpecbosLogic::getInstance()->GetMeasurementResults();
	MeasurementConfig config = MLSpecbosLogic::getInstance()->GetMeasurementConfig();

	QFile file(file_path);
	QStringList lines;
	QFile file2(file_path2);
	QStringList lines2;

	// ÎÄ¼þ´æÔÚ£¬¶ÁÈ¡Ô­Êý¾Ý
	if (file.exists())
	{
		if (file.open(QIODevice::ReadOnly | QIODevice::Text))
		{
			QTextStream in(&file);

			while (!in.atEnd())
			{
				lines.append(in.readLine());
			}

			file.close();
		}
	}
	if (file2.exists())
	{
		if (file2.open(QIODevice::ReadOnly | QIODevice::Text))
		{
			QTextStream in(&file2);

			while (!in.atEnd())
			{
				lines2.append(in.readLine());
			}

			file2.close();
		}
	}

	// µÚÒ»´Î´´½¨CSV
	if (lines.isEmpty())
	{
		QString header = "Wavelength/position";
		header += "," + BD3EPostion;
		lines.append(header);
		for (int i = config.dwBegin - 1; i < config.dwEnd; i++)
		{
			int wavelength = i + 1;
			float fsprad = res->fSprad[wavelength - 380];
			lines.append(
				QString::number(wavelength) + "," +
				QString::number(fsprad, 'E', 6)
			);
		}
	}
	else
	{
		// µ±Ç°ÒÑÓÐ¶àÉÙÁÐ
		QStringList header = lines[0].split(",");

		int newColumn = header.size();

		// Ôö¼Ó±íÍ·
		lines[0] += "," + BD3EPostion;

		// Ôö¼ÓÊý¾ÝÁÐ
		int row = 1;
		for (int i = config.dwBegin - 1; i < config.dwEnd; i++)
		{
			int wavelength = i + 1;
			float fsprad = res->fSprad[wavelength - 380];
			if (row < lines.size())
			{
				lines[row] += "," + QString::number(fsprad, 'E', 6);
			}
			row++;
		}
	}

	if (lines2.isEmpty())
	{
		QString header = "Chrom/position";
		header += "," + BD3EPostion;
		lines2.append(header);
		lines2.append("chromx," + QString::number(res->fChromx, 'f', 3));
		lines2.append("chromy," + QString::number(res->fChromy, 'f', 3));
		lines2.append("Y," + QString::number(res->fY, 'f', 3));
	}
	else
	{
		// µ±Ç°ÒÑÓÐ¶àÉÙÁÐ
		QStringList header = lines2[0].split(",");

		int newColumn = header.size();

		// Ôö¼Ó±íÍ·
		lines2[0] += "," + BD3EPostion;

		// Ôö¼ÓÊý¾ÝÁÐ
		lines2[1] += "," + QString::number(res->fChromx, 'f', 3);
		lines2[2] += "," + QString::number(res->fChromy, 'f', 3);
		lines2[3] += "," + QString::number(res->fY, 'f', 3);
	}


	// ÖØÐÂÐ´ÎÄ¼þ
	if (file.open(QIODevice::WriteOnly | QIODevice::Text))
	{
		QTextStream out(&file);

		for (const QString& line : lines)
		{
			out << line << "\n";
		}

		file.close();
	}
	else
	{
		QString message = QString("Recipe [ Specbos : Specbos_Measurement ] run error, write file failed");
		LoggingWrapper::instance()->error(message);
		return BT::NodeStatus::FAILURE;
	}

	if (file2.open(QIODevice::WriteOnly | QIODevice::Text))
	{
		QTextStream out(&file2);

		for (const QString& line : lines2)
		{
			out << line << "\n";
		}

		file2.close();

	}
	else
	{
		QString message = QString("Recipe [ Specbos : Specbos_Measurement ] run error, write file failed");
		LoggingWrapper::instance()->error(message);
		return BT::NodeStatus::FAILURE;
	}

	return BT::NodeStatus::SUCCESS;
}