#include "MLSpecbosPlugin.h"
#include "MLSpecbosRecipe.h"

BT_REGISTER_NODES(factory)
{
    Specbos::RegisterNodes(factory);
}

SpecbosPlugin::SpecbosPlugin()
{
}

SpecbosPlugin::~SpecbosPlugin()
{
}

bool SpecbosPlugin::initialize(const QStringList& arguments, QString* errorMessage)
{

    Specbos::SpecbosRecipe::getInstance();
    MLSpecbosWidgets* specbosWidget = new MLSpecbosWidgets("MLSpecbos Control");

    return true;
}

void SpecbosPlugin::extensionsInitialized()
{
}
