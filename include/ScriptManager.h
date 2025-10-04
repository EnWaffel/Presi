#pragma once

#include "LuaScript.h"

#include <vector>
#include <string>
#include <unordered_map>
#include <optional>

struct ScriptProperty
{
    std::string value;
};

class SequenceEvent;
class ScriptManager
{
private:
    std::vector<LuaScript*> scripts;
    std::unordered_map<std::string, ScriptProperty> properties;
public:
    virtual ~ScriptManager();

    bool LoadScripts(std::vector<std::string> fileNames, const std::string& presiDirName);

    void CallGlobal(const std::string& name);
    void CallGlobalF(const std::string& name, float arg1);
    void CallGlobalS(const std::string& name, const std::string& arg1);

    void SetScriptProperty(SequenceEvent& event);
    std::optional<std::string> GetScriptProperty(const std::string& name);
};