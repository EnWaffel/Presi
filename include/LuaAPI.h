#pragma once

extern "C"
{
#include <lua.h>
#include <lapi.h>
#include <lualib.h>
#include <lauxlib.h>
}

class LuaAPI
{
public:
    static void LoadLib(lua_State* L);
};