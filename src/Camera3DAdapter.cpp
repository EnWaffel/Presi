#include "Camera3DAdapter.h"
#include "Utils.h"

extern WINDOW wnd;

void Camera3DAdapter::SetPitch(float value)
{
    wnd->GetDefaultCamera3D()->pitch = value;
}

void Camera3DAdapter::SetYaw(float value)
{
    wnd->GetDefaultCamera3D()->yaw = value;
}

void Camera3DAdapter::SetRoll(float value)
{
    wnd->GetDefaultCamera3D()->roll = value;
}

void Camera3DAdapter::AnimateMotion(CREFSTR propertyName, float value, float duration, float delay, Easing::EasingFunc func, Operator op)
{
    CAMERA3D cam = wnd->GetDefaultCamera3D();

    if (propertyName == "x")
    {
        if (func)
        {
            cam->TweenFloat(Utils::ProcessOperator(cam->pos.x, value, op), &cam->pos.x, duration, func, delay);
        }
        else
        {
            cam->pos.x = Utils::ProcessOperator(cam->pos.x, value, op);
        }
    }
    else if (propertyName == "y")
    {
        if (func)
        {
            cam->TweenFloat(Utils::ProcessOperator(cam->pos.y, value, op), &cam->pos.y, duration, func, delay);
        }
        else
        {
            cam->pos.y = Utils::ProcessOperator(cam->pos.y, value, op);
        }
    }
    else if (propertyName == "y")
    {
        if (func)
        {
            cam->TweenFloat(Utils::ProcessOperator(cam->pos.y, value, op), &cam->pos.y, duration, func, delay);
        }
        else
        {
            cam->pos.y = Utils::ProcessOperator(cam->pos.y, value, op);
        }
    }
    else if (propertyName == "z")
    {
        if (func)
        {
            cam->TweenFloat(Utils::ProcessOperator(cam->pos.z, value, op), &cam->pos.z, duration, func, delay);
        }
        else
        {
            cam->pos.z = Utils::ProcessOperator(cam->pos.z, value, op);
        }
    }
    else if (propertyName == "pitch")
    {
        if (func)
        {
            cam->TweenFloat(Utils::ProcessOperator(cam->pitch, value, op), &cam->pitch, duration, func, delay);
        }
        else
        {
            cam->pitch = Utils::ProcessOperator(cam->pitch, value, op);
        }
    }
    else if (propertyName == "yaw")
    {
        if (func)
        {
            cam->TweenFloat(Utils::ProcessOperator(cam->yaw, value, op), &cam->yaw, duration, func, delay);
        }
        else
        {
            cam->yaw = Utils::ProcessOperator(cam->yaw, value, op);
        }
    }
    else if (propertyName == "roll")
    {
        if (func)
        {
            cam->TweenFloat(Utils::ProcessOperator(cam->roll, value, op), &cam->roll, duration, func, delay);
        }
        else
        {
            cam->roll = Utils::ProcessOperator(cam->roll, value, op);
        }
    }
    else if (propertyName == "fov")
    {
        if (func)
        {
            cam->TweenFloat(Utils::ProcessOperator(cam->fov, value, op), &cam->fov, duration, func, delay);
        }
        else
        {
            cam->fov = Utils::ProcessOperator(cam->fov, value, op);
        }
    }
}
