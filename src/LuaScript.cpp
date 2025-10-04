#include "LuaScript.h"
#include "Utils.h"

LuaScript::LuaScript(const std::string& file) : filePath(file)
{
}

LuaScript::~LuaScript()
{
    if (L)
    {
        lua_close(L);
    }
}

bool LuaScript::Load()
{
    L = luaL_newstate();
    luaL_openlibs(L);

    int r;
    if ((r = luaL_loadfile(L, filePath.c_str())) != LUA_OK)
    {
        Utils::ShowErrorBox("Lua Error", "Failed to load script: \"" + filePath + "\" (" + lua_tostring(L, -1) + ")");
        lua_close(L);
        return false;
    }

    LuaAPI::LoadLib(L);

    DoPCall(0, 0);

    return true;
}

void LuaScript::DoPCall(int args, int results)
{
    if (lua_pcall(L, args, results, 0) != LUA_OK)
    {
        Utils::ShowErrorBox("Lua Error", lua_tostring(L, -1));
    }
}

void LuaScript::CallGlobalFunction(const std::string& name, int args, int results)
{
    lua_getglobal(L, name.c_str());

    if (lua_isfunction(L, -1))
    {
        DoPCall(args, results);
    }
    else
    {
        lua_pop(L, -1);
    }

}

void LuaScript::CallGlobalFunctionF(const std::string& name, float arg1)
{
    lua_getglobal(L, name.c_str());
    PushValue(arg1);

    if (lua_isfunction(L, -2))
    {
        DoPCall(1, 0);
    }
    else
    {
        lua_pop(L, -1);
        lua_pop(L, -1);
    }
}

void LuaScript::CallGlobalFunctionS(const std::string& name, const std::string& arg1)
{
    lua_getglobal(L, name.c_str());
    PushValue(arg1);

    if (lua_isfunction(L, -2))
    {
        DoPCall(1, 0);
    }
    else
    {
        lua_pop(L, -1);
        lua_pop(L, -1);
    }
}

void LuaScript::PushValue(float value)
{
    lua_pushnumber(L, value);
}

void LuaScript::PushValue(const std::string& value)
{
    lua_pushstring(L, value.c_str());
}
