#pragma once

#include <string>

class Config
{
public:
    static std::string presentationName;
    static bool vsync;
    static int fps;
public:
    static bool Load();
};