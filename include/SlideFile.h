#pragma once

#include "SlideObject.h"
#include "Defs.h"
#include "Enums.h"

#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <pugixml.hpp>

struct SlideTransitionData
{
    Transition type;
    std::string duration;
    std::string easing;
};

struct SlideMeta
{
    std::string name;
    SlideTransitionData transitionIn;
    SlideTransitionData transitionOut;
};

struct SlideObjectData
{
    SlideObjectType type = SlideObjectType::UNKNOWN;

    std::string name;
    std::string file;
    std::string font;
    std::string text;
    
    Alignment align;
    Vec3 offset;
    Vec3 size;
    Vec3 scale;
    int textBaseSize = 64;
    int textSize;
    std::string color = "#FFFFFFFF";
    std::string bgColor = "#FFFFFFFF";
    std::string outlineColor = "#FFFFFFFF";
    float outlineWidth;
    bool visible = true;

    bool doSizeX;
    bool doSizeY;
    bool doSizeZ;

    SlideObjectTrigger trigger;
};

struct SlideSequenceEventData
{
    EventTarget targetType;
    EventAction action;
    EventTriggerMode triggerMode;
    std::string target1;
    std::string target2;
    bool isCamera;
};

struct SlideAnimationActionData
{
    // Motion
    MotionType motionType;
    std::string targetValue;
    std::string targetProperty;

    // Common
    ActionType type;
    std::string duration;
    std::string delay;
    std::string ease;
};

struct SlideAnimationData
{
    std::string name;
    std::vector<SlideAnimationActionData> actions;
};

class SlideFile
{
public:
    SlideMeta meta;
    std::vector<SlideObjectData> objects;
    std::vector<SlideSequenceEventData> sequence;
    std::vector<SlideAnimationData> animations;
    std::vector<std::string> scriptFiles;
public:
    SlideFile(const SlideMeta& meta, const std::vector<SlideObjectData>& objects, const std::vector<SlideSequenceEventData>& sequence, const std::vector<SlideAnimationData>& animations, const std::vector<std::string>& scriptFiles);
public:
    static std::shared_ptr<SlideFile> LoadFile(const std::string& path);
    static std::optional<std::vector<SlideAnimationData>> LoadAnimations(pugi::xml_node& animationsNode);
};