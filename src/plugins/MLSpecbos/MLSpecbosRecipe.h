#pragma once
#include <QObject>
#include "mlspecbos_global.h"
#include "behaviortree_cpp_v3/behavior_tree.h"
#include "behaviortree_cpp_v3/bt_factory.h"
#include "ObjectManager.h"

using BT::NodeStatus;

namespace Specbos {
	class MLSPECBOS_EXPORT SpecbosRecipe : public QObject
	{
		Q_OBJECT
	public:
		static SpecbosRecipe* getInstance();
		~SpecbosRecipe();
		SpecbosRecipe(QObject* parent = nullptr);

		QString getNodeValueByName(BT::TreeNode& node, std::string name);

		NodeStatus MLSpecbos_Connect(BT::TreeNode& node);
		NodeStatus MLSpecbos_Disconnect(BT::TreeNode& node);
		NodeStatus MLSpecbos_LoadCalibration(BT::TreeNode& node);
		NodeStatus MLSpecbos_Measurement(BT::TreeNode& node);

	private:
		static SpecbosRecipe* self;
	};

	inline void RegisterNodes(BT::BehaviorTreeFactory& factory)
	{
		SpecbosRecipe* obj = ((SpecbosRecipe*)ObjectManager::getInstance()->getObject("SpecbosRecipe"));
		if (!obj) {
			throw BT::RuntimeError("SpecbosRecipe object not found !");
		}

		factory.registerSimpleAction(
			"MLSpecbos_Connect",
			[=](BT::TreeNode& node)-> BT::NodeStatus
			{
				return obj->MLSpecbos_Connect(node);
			},
			{
				BT::InputPort<std::string>("com", "int, e.g. 1/2/3")
			});
		factory.registerSimpleAction(
			"MLSpecbos_Disconnect",
			[=](BT::TreeNode& node)-> BT::NodeStatus
			{
				return obj->MLSpecbos_Disconnect(node);
			},
			{

			});
		factory.registerSimpleAction(
			"MLSpecbos_LoadCalibration",
			[=](BT::TreeNode& node)-> BT::NodeStatus
			{
				return obj->MLSpecbos_LoadCalibration(node);
			},
			{
				BT::InputPort<std::string>("deviceType", "int, e.g. 4"),
				BT::InputPort<std::string>("fileNum", "int, e.g. 4"),
				BT::InputPort<std::string>("average", "int, e.g. 4"),
				BT::InputPort<std::string>("freq", "float, e.g. 4"),
				BT::InputPort<std::string>("integTime", "float, e.g. 4")
			});
		factory.registerSimpleAction(
			"MLSpecbos_Measurement",
			[=](BT::TreeNode& node)-> BT::NodeStatus
			{
				return obj->MLSpecbos_Measurement(node);
			},
			{
				BT::InputPort<std::string>("OrientalPostion", "int, e.g. 4"),
				BT::InputPort<std::string>("BD3EPostion", "int, e.g. 4"),
				BT::InputPort<std::string>("path", "E:\project\MLSpecbos")
			});

	}
}

