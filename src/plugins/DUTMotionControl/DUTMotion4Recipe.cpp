#include "DUTMotion4Recipe.h"
#include "OrientalMotorControl.h"
#include "SpecbosMotionWidget.h"
#include "BD3EMotorControl.h"
#include "loggingwrapper.h"
#include <QFile>
#include <QTextStream>
#include <QFileInfo>
#include <QStringList>

using namespace DUTMotion;

DUTMotion4Recipe* DUTMotion4Recipe::self = nullptr;
DUTMotion4Recipe* DUTMotion4Recipe::getInstance()
{
	if (!self)
	{
		self = new DUTMotion4Recipe();
	}
	return self;
}

DUTMotion4Recipe::DUTMotion4Recipe(QObject* parent)
	: QObject(parent)
{
	ObjectManager::getInstance()->registerObject("DUTMotion4Recipe", static_cast<void*>(this));
}

DUTMotion4Recipe::~DUTMotion4Recipe()
{
}

QString DUTMotion4Recipe::getNodeValueByName(BT::TreeNode& node, std::string name)
{
	auto f_value = node.getInput<std::string>(name);
	if (!f_value)
	{
		throw BT::RuntimeError("Missing input [", name, "]: ", f_value.error());
	}
	return QString::fromStdString(f_value.value());
}

NodeStatus DUTMotion::DUTMotion4Recipe::OM_Open(BT::TreeNode& node)
{
	QString module = getNodeValueByName(node, "module");

	int nType = OrientalAxle::DX;
	if (module == "X")
		nType = OrientalAxle::DX;
	else if (module == "Y")
		nType = OrientalAxle::DY;
	else if (module == "Z")
		nType = OrientalAxle::DZ;

	OrientalMotorControl* montor = OrientalMotorControl::getInstance();
	Result ret;
	if (nullptr != montor)
	{
		ret = montor->Connect();
	}
	else
	{
		ret = Result(false, "can not get montor");
	}
	if (!ret.success)
	{
		QString strerr = QString("Recipe [OrientalMontor: OM_Open] run error,%1").arg(QString::fromStdString(ret.errorMsg));
		LoggingWrapper::instance()->error(strerr);
		return BT::NodeStatus::FAILURE;
	}
	return BT::NodeStatus::SUCCESS;
}

NodeStatus DUTMotion::DUTMotion4Recipe::OM_Close(BT::TreeNode& node)
{
	QString module = getNodeValueByName(node, "module");

	int nType = OrientalAxle::DX;
	if (module == "X")
		nType = OrientalAxle::DX;
	else if (module == "Y")
		nType = OrientalAxle::DY;
	else if (module == "Z")
		nType = OrientalAxle::DZ;

	OrientalMotorControl* montor = OrientalMotorControl::getInstance();
	Result ret;
	if (nullptr != montor)
	{
		ret = montor->Disconnect();
	}
	else
	{
		ret = Result(false, "can not get montor");
	}
	if (!ret.success)
	{
		QString strerr = QString("Recipe [OrientalMontor: OM_Open] run error,%1").arg(QString::fromStdString(ret.errorMsg));
		LoggingWrapper::instance()->error(strerr);
		return BT::NodeStatus::FAILURE;
	}
	return BT::NodeStatus::SUCCESS;
}

NodeStatus DUTMotion4Recipe::OM_Degree_Async(BT::TreeNode& node)
{
	QString module = getNodeValueByName(node, "module");
	QString degree = getNodeValueByName(node, "degree");

	int nType = OrientalAxle::DX;
	if (module == "X")
		nType = OrientalAxle::DX;
	else if (module == "Y")
		nType = OrientalAxle::DY;
	else if (module == "Z")
		nType = OrientalAxle::DZ;

	OrientalMotorControl* motorControl = OrientalMotorControl::getInstance();
	Result res = motorControl->MoveByDegreeAsync(nType, degree.toDouble());
	if (!res.success)
	{
		QString message = QString("Recipe [ OrientalMotor : OM_Degree_Async ] run error, %1").arg(QString::fromStdString(res.errorMsg));
		LoggingWrapper::instance()->error(message);
		return BT::NodeStatus::FAILURE;
	}
	return BT::NodeStatus::SUCCESS;
}

NodeStatus DUTMotion4Recipe::OM_Degree_Sync(BT::TreeNode& node)
{
	QString module = getNodeValueByName(node, "module");
	QString target_Degree = getNodeValueByName(node, "degree");

	int nType = OrientalAxle::DX;
	if (module == "X")
		nType = OrientalAxle::DX;
	else if (module == "Y")
		nType = OrientalAxle::DY;
	else if (module == "Z")
		nType = OrientalAxle::DZ;

	OrientalMotorControl* motorControl = OrientalMotorControl::getInstance();

	Result res = motorControl->MoveByDegreeSync(nType, target_Degree.toDouble());
	if (!res.success)
	{
		QString message = QString("Recipe [ OrientalMotor : OM_Degree_Sync ] run error, %1").arg(QString::fromStdString(res.errorMsg));
		LoggingWrapper::instance()->error(message);
		return BT::NodeStatus::FAILURE;
	}
	return BT::NodeStatus::SUCCESS;
}

NodeStatus DUTMotion4Recipe::OM_Degree_Abs_Async(BT::TreeNode& node)
{
	QString module = getNodeValueByName(node, "module");
	QString target_Degree = getNodeValueByName(node, "degree");

	int nType = OrientalAxle::DX;
	if (module == "X")
		nType = OrientalAxle::DX;
	else if (module == "Y")
		nType = OrientalAxle::DY;
	else if (module == "Z")
		nType = OrientalAxle::DZ;

	OrientalMotorControl* motorControl = OrientalMotorControl::getInstance();

	double cur_Degree = OrientalMotorControl::getInstance()->GetPosition(nType);
	double degree = target_Degree.toDouble() - cur_Degree;

	Result res = motorControl->MoveByDegreeAsync(nType, degree);
	if (!res.success)
	{
		QString message = QString("Recipe [ OrientalMotor : OM_Degree_Async ] run error, %1").arg(QString::fromStdString(res.errorMsg));
		LoggingWrapper::instance()->error(message);
		return BT::NodeStatus::FAILURE;
	}
	return BT::NodeStatus::SUCCESS;
}

NodeStatus DUTMotion4Recipe::OM_Degree_Abs_Sync(BT::TreeNode& node)
{
	QString module = getNodeValueByName(node, "module");
	QString target_Degree = getNodeValueByName(node, "degree");

	int nType = OrientalAxle::DX;
	if (module == "X")
		nType = OrientalAxle::DX;
	else if (module == "Y")
		nType = OrientalAxle::DY;
	else if (module == "Z")
		nType = OrientalAxle::DZ;

	OrientalMotorControl* motorControl = OrientalMotorControl::getInstance();

	double cur_Degree = OrientalMotorControl::getInstance()->GetPosition(nType);
	double degree = target_Degree.toDouble() - cur_Degree;

	Result res = motorControl->MoveByDegreeSync(nType, degree);
	if (!res.success)
	{
		QString message = QString("Recipe [ OrientalMotor : OM_Degree_Abs_Sync ] run error, %1").arg(QString::fromStdString(res.errorMsg));
		LoggingWrapper::instance()->error(message);
		return BT::NodeStatus::FAILURE;
	}
	return BT::NodeStatus::SUCCESS;
}

NodeStatus DUTMotion4Recipe::BD3EMotor_Open(BT::TreeNode& node)
{
	BD3EMotorControl* montor = BD3EMotorControl::getInstance();
	Result ret;
	if (nullptr != montor)
	{
		ret = montor->Connect();
	}
	else
	{
		ret = Result(false, "can not get montor");
	}
	if (!ret.success)
	{
		QString strerr = QString("Recipe [BD3EMotor: BD3EMotor_Open] run error,%1").arg(QString::fromStdString(ret.errorMsg));
		LoggingWrapper::instance()->error(strerr);
		return BT::NodeStatus::FAILURE;
	}
	return BT::NodeStatus::SUCCESS;
}

NodeStatus DUTMotion4Recipe::BD3EMotor_Close(BT::TreeNode& node)
{
	BD3EMotorControl* montor = BD3EMotorControl::getInstance();
	Result ret;
	if (nullptr != montor)
	{
		ret = montor->Disconnect();
	}
	else
	{
		ret = Result(false, "can not get montor");
	}
	if (!ret.success)
	{
		QString strerr = QString("Recipe [BD3EMotor: BD3EMotor_Close] run error,%1").arg(QString::fromStdString(ret.errorMsg));
		LoggingWrapper::instance()->error(strerr);
		return BT::NodeStatus::FAILURE;
	}
	return BT::NodeStatus::SUCCESS;
}

NodeStatus DUTMotion4Recipe::BD3EMotor_Degree_Async(BT::TreeNode& node)
{
	QString module = getNodeValueByName(node, "module");
	QString target_Degree = getNodeValueByName(node, "degree");

	BD3EMotorControl* motorControl = BD3EMotorControl::getInstance();
	Result res = motorControl->MoveByDegreeSync(module.toInt(), target_Degree.toDouble());
	if (!res.success)
	{
		QString message = QString("Recipe [ BD3EMotor : BD3EMotor_Degree_Async ] run error, %1").arg(QString::fromStdString(res.errorMsg));
		LoggingWrapper::instance()->error(message);
		return BT::NodeStatus::FAILURE;
	}

	return BT::NodeStatus::SUCCESS;
}