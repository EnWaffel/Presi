#include "ScriptManager.h"
#include "Defs.h"
#include "Utils.h"
#include "Slide.h"

ScriptManager::~ScriptManager()
{
    for (LuaScript* script : scripts)
    {
        delete script;
    }
}

bool ScriptManager::LoadScripts(std::vector<std::string> fileNames, const std::string& presiDirName)
{
    for (const std::string& scriptFile : fileNames)
    {
        std::string path = FileUtils::CombinePaths(PRESENTATIONS_DIR, presiDirName, "scripts", scriptFile + ".lua");

        LuaScript* script = new LuaScript(path);
        if (!script->Load())
        {
            delete script;
            Utils::ShowErrorBox("Loading Error", "Failed to load script: \"" + path + "\"");
            return false;
        }

        scripts.push_back(script);
    }

    return true;
}

void ScriptManager::CallGlobal(const std::string& name)
{
    for (LuaScript* script : scripts)
    {
        script->CallGlobalFunction(name, 0, 0);
    }
}

void ScriptManager::CallGlobalF(const std::string& name, float arg1)
{
    for (LuaScript* script : scripts)
    {
        script->CallGlobalFunctionF(name, arg1);
    }
}

void ScriptManager::CallGlobalS(const std::string& name, const std::string& arg1)
{
    for (LuaScript* script : scripts)
    {
        script->CallGlobalFunctionS(name, arg1);
    }
}

std::optional<std::string> ScriptManager::GetScriptProperty(const std::string& name)
{
    return properties.count(name) > 0 ? properties.at(name).value : std::optional<std::string>();
}

void ScriptManager::SetScriptProperty(SequenceEvent& event)
{
    if (event.targetType != EventTarget::SCRIPT) return;
    if (event.action != EventAction::SET_PROPERTY) return;

    std::string& name = event.strTarget;

    if (properties.count(name) > 0) properties.erase(name);

    properties.insert({ name, { event.otherTarget } });
}
