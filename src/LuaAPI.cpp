#include "LuaAPI.h"
#include "Presi.h"
#include "Utils.h"
#include "Enums.h"
#include "SlideVideo.h"

#include <float.h>

#define GET_FLOAT(idx, name, var) lua_getfield(L, idx, name); if (!lua_isnil(L, -1)) var = luaL_checknumber(L, -1); lua_pop(L, 1)
#define GET_STR(idx, name, var) lua_getfield(L, idx, name); if (!lua_isnil(L, -1)) var = luaL_checkstring(L, -1); lua_pop(L, 1)

extern Presentation* _presi;

static int l_SetPosition(lua_State* L)
{
    if (!_presi->GetCurSlide()) return 0;

    const char* name = luaL_checkstring(L, 1);
    float x = luaL_checknumber(L, 2);
    float y = luaL_checknumber(L, 3);
    float z = 0.0f;

    if (lua_gettop(L) >= 4)
    {
        z = luaL_checknumber(L, 4);
    }

    SlideObject* obj = _presi->GetCurSlide()->GetObjectByName(name);
    if (!obj) luaL_error(L, "No object named: %s", name);

    obj->SetPositionRaw(Vec3(x, y, z));

    return 0;
}

static int l_SetSize(lua_State* L)
{
    if (!_presi->GetCurSlide()) return 0;

    const char* name = luaL_checkstring(L, 1);
    float x = luaL_checknumber(L, 2);
    float y = luaL_checknumber(L, 3);
    float z = 0.0f;

    if (lua_gettop(L) >= 4)
    {
        z = luaL_checknumber(L, 4);
    }

    SlideObject* obj = _presi->GetCurSlide()->GetObjectByName(name);
    if (!obj) luaL_error(L, "No object named: %s", name);

    obj->SetSize(Vec3(x, y, z));

    return 0;
}

static int l_SetScale(lua_State* L)
{
    if (!_presi->GetCurSlide()) return 0;

    const char* name = luaL_checkstring(L, 1);
    float x = luaL_checknumber(L, 2);
    float y = luaL_checknumber(L, 3);
    float z = 0.0f;

    if (lua_gettop(L) >= 4)
    {
        z = luaL_checknumber(L, 4);
    }

    SlideObject* obj = _presi->GetCurSlide()->GetObjectByName(name);
    if (!obj) luaL_error(L, "No object named: %s", name);

    obj->SetScale(Vec3(x, y, z));

    return 0;
}

static int l_SetRotation(lua_State* L)
{
    if (!_presi->GetCurSlide()) return 0;

    const char* name = luaL_checkstring(L, 1);
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    if (lua_gettop(L) == 2)
    {
        z = luaL_checknumber(L, 2);
    }
    else if (lua_gettop(L) == 3)
    {
        x = luaL_checknumber(L, 2);
        y = luaL_checknumber(L, 3);
    }
    else if (lua_gettop(L) >= 4)
    {
        x = luaL_checknumber(L, 2);
        y = luaL_checknumber(L, 3);
        z = luaL_checknumber(L, 4);
    }

    SlideObject* obj = _presi->GetCurSlide()->GetObjectByName(name);
    if (!obj) luaL_error(L, "No object named: %s", name);

    obj->SetRotation(Vec3(x, y, z));

    return 0;
}

static int l_GetPropertyBool(lua_State* L)
{
    const char* name = luaL_checkstring(L, 1);

    auto result = _presi->GetScriptPropertyGlobal(name);
    if (!result) luaL_error(L, "No property named: %s", name);

    std::string value = Utils::ToLower(result.value());
    lua_pushboolean(L, value == "true");

    return 1;
}

static int l_SetProperty(lua_State* L)
{
    const char* name = luaL_checkstring(L, 1);
    const char* value = luaL_checkstring(L, 2);

    SequenceEvent event{};

    event.action = EventAction::SET_PROPERTY;
    event.targetType = EventTarget::SCRIPT;
    event.strTarget = name;
    event.otherTarget = value;

    _presi->SetScriptPropertyGlobal(event);

    return 0;
}

static int l_CreateObject(lua_State* L)
{
    const char* type = luaL_checkstring(L, 1);
    const char* name = luaL_checkstring(L, 2);
    luaL_checktype(L, 3, LUA_TTABLE);

    SlideObjectType objectType = StringToSlideObjectType(type);
    if (objectType == SlideObjectType::UNKNOWN) luaL_error(L, "Unknown object type: '%s'", type);

    Vec3 pos;
    Vec3 size = Vec3(FLT_MAX);
    Vec3 scale = Vec3(1.0f);

    GET_FLOAT(3, "x", pos.x);
    GET_FLOAT(3, "y", pos.y);
    GET_FLOAT(3, "x", pos.z);

    GET_FLOAT(3, "sizeX", size.x);
    GET_FLOAT(3, "sizeY", size.y);
    GET_FLOAT(3, "sizeZ", size.z);

    GET_FLOAT(3, "scaleX", scale.x);
    GET_FLOAT(3, "scaleY", scale.y);
    GET_FLOAT(3, "scaleZ", scale.z);

    SlideObject* obj = nullptr;

    switch (objectType)
    {
    case SlideObjectType::VIDEO:
    {
        const char* file = "";
        GET_STR(3, "file", file);

        SlideVideo* video = new SlideVideo(_presi->GetPresiPath() + "/" + file);

        video->SetPositionRaw(pos);
        video->SetScale(scale);
        
        Vec3 s = video->GetSize();

        if (size.x != FLT_MAX) s.x = size.x;
        if (size.y != FLT_MAX) s.y = size.y;
        if (size.z != FLT_MAX) s.z = size.z;

        video->SetSize(s);

        obj = video;
        break;
    }
    default: luaL_error(L, "Object type: '%s' is not available for Lua!", type); break;
    }

    if (!obj) luaL_error(L, "Failed to create object!");

    obj->name = name;
    obj->type = objectType;

    _presi->GetCurSlide()->AddObject(obj);

    return 0;
}

static int l_ExecuteEvent(lua_State* L)
{
    const char* type = luaL_checkstring(L, 1);
    const char* action = luaL_checkstring(L, 2);
    const char* target1 = luaL_checkstring(L, 3);
    const char* target2 = luaL_checkstring(L, 4);

    EventTarget eventTarget = StringToEventTarget(type);
    EventAction eventAction = StringToEventAction(action);
    
    SequenceEvent event{};
    event.targetType = eventTarget;
    event.action = eventAction;
    event.strTarget = target1;
    event.otherTarget = target2;

    if (eventTarget == EventTarget::OBJECT)
    {
        event.objTarget = _presi->GetCurSlide()->GetObjectByName(target1);
        if (!event.objTarget) luaL_error(L, "Object '%s' not found for event target 'object'");
    }

    _presi->GetCurSlide()->ExecuteEvent(event);

    return 0;
}

void LuaAPI::LoadLib(lua_State* L)
{
    lua_pushcfunction(L, l_SetPosition);
    lua_setglobal(L, "G_SetPosition");

    lua_pushcfunction(L, l_SetSize);
    lua_setglobal(L, "G_SetSize");

    lua_pushcfunction(L, l_SetScale);
    lua_setglobal(L, "G_SetScale");

    lua_pushcfunction(L, l_SetRotation);
    lua_setglobal(L, "G_SetRotation");

    lua_pushcfunction(L, l_GetPropertyBool);
    lua_setglobal(L, "G_GetPropertyBool");

    lua_pushcfunction(L, l_SetProperty);
    lua_setglobal(L, "G_SetProperty");

    lua_pushcfunction(L, l_CreateObject);
    lua_setglobal(L, "G_CreateObject");

    lua_pushcfunction(L, l_ExecuteEvent);
    lua_setglobal(L, "G_ExecuteEvent");
}
