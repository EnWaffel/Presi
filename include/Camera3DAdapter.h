#pragma once

#include "Defs.h"
#include "Enums.h"

class Camera3DAdapter
{
public:
    void SetPitch(float value);
    void SetYaw(float value);
    void SetRoll(float value);

    void AnimateMotion(CREFSTR propertyName, float value, float duration, float delay, Easing::EasingFunc func, Operator op);
};