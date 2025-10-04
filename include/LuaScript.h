#pragma once

#include "LuaAPI.h"

#include <string>

class LuaScript
{
private:
    std::string filePath;
    lua_State* L = NULL;
public:
    LuaScript(const std::string& file);
    ~LuaScript();

    bool Load();

    void DoPCall(int args, int results);
    void CallGlobalFunction(const std::string& name, int args, int results);
    void CallGlobalFunctionF(const std::string& name, float arg1);
    void CallGlobalFunctionS(const std::string& name, const std::string& arg1);
    void PushValue(float value);
    void PushValue(const std::string& value);
};