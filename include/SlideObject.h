#pragma once

#include "Defs.h"
#include "Enums.h"

#include <string>

#define COLOR_DEFAULT 0
#define COLOR_FOREGROUND 1
#define COLOR_BACKGROUND 2
#define COLOR_OUTLINE 3

enum class SlideObjectType
{
    UNKNOWN,
    IMAGE,
    TEXT,
    VIDEO,
    MODEL
};

enum class SlideObjectTrigger
{
    NONE,
    NEXT
};

SlideObjectType StringToSlideObjectType(const std::string& str);
std::string SlideObjectTypeToString(SlideObjectType type);

class SlideObject : public Drawable
{
public:
    SlideObjectType type = SlideObjectType::UNKNOWN;
    std::string name;
public:
    virtual ~SlideObject() = default;

    virtual void Draw(const DrawData& data) = 0;
    virtual void Update(float delta) = 0;
    
    virtual void SetPosition(Alignment align, const Vec3& offset) = 0;
    virtual void SetSize(const Vec3& size) = 0;
    virtual void SetScale(const Vec3& scale) = 0;
    virtual void SetPositionRaw(const Vec3& position) = 0;
    virtual void SetRotation(const Vec3& rotation) = 0;
    virtual void SetColor(int type, const Color& color) = 0;
    
    virtual void AnimateMotion(CREFSTR propertyName, float value, float duration, float delay, Easing::EasingFunc func, Operator op) = 0;
    virtual void AnimateColor(CREFSTR propertyName, const Color& value, float duration, float delay, Easing::EasingFunc func) = 0;

    virtual Vec3 GetSize() = 0;
    virtual Vec3 GetPosition() = 0;
    virtual Vec3 GetScale() = 0;
};