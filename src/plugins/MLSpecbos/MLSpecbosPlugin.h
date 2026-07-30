#pragma once
#include <iplugin.h>
#include "mlspecbos_global.h"
#include "MLSpecbosWidgets.h"

class MLSPECBOS_EXPORT SpecbosPlugin : public ExtensionSystem::IPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "MLPlugins" FILE "SpecbosControl.json")

public:
    SpecbosPlugin();
    ~SpecbosPlugin();

    bool initialize(const QStringList& arguments, QString* errorMessage) override;

    void extensionsInitialized() override;
};
