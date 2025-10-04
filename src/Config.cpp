#include "Config.h"
#include "Utils.h"

#include <pugixml.hpp>

std::string Config::presentationName;
bool Config::vsync = true;
int Config::fps = 60;

bool Config::Load()
{
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file("config.xml");
    if (!result)
    {
        Utils::ShowErrorBox("Config Error", "Failed to load config.xml!");
        return false;
    }
        
    pugi::xml_node root = doc.child("config");
    if (!root)
    {
        Utils::ShowErrorBox("Config Error", "Config missing root! (<config></config>)");
        return false;
    }

    pugi::xml_node windowNode = root.child("window");
    if (!windowNode)
    {
        Utils::ShowErrorBox("Config Error", "Config missing window! (<window/>)");
        return false;
    }

    pugi::xml_node presentationNode = root.child("presentation");
    if (!presentationNode)
    {
        Utils::ShowErrorBox("Config Error", "Config missing presentation! (<presentation/>)");
        return false;
    }

    CHECK_MISSING_ATTRIBUTEb(windowNode, "window", "vsync");
    CHECK_MISSING_ATTRIBUTEb(windowNode, "window", "fps");
    CHECK_MISSING_ATTRIBUTEb(presentationNode, "presentation", "name");

    vsync = windowNode.attribute("vsync").as_bool();
    fps = windowNode.attribute("fps").as_int();
    presentationName = presentationNode.attribute("name").as_string();

    return true;
}