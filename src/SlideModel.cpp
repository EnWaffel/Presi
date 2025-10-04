#include "SlideModel.h"

#include "Utils.h"

extern WINDOW wnd;

SlideModel::SlideModel(MODEL model)
{
    obj = new Object3D(model);
}

SlideModel::~SlideModel()
{
    delete obj;
}

void SlideModel::Draw(const DrawData& data)
{
    obj->Draw(data);
}

void SlideModel::Update(float delta)
{
    obj->Update(delta);
}

void SlideModel::SetPosition(Alignment align, const Vec3& offset)
{
    obj->pos = offset;
}

void SlideModel::SetSize(const Vec3& size)
{
}

void SlideModel::SetScale(const Vec3& scale)
{
    obj->scale = scale;
}

void SlideModel::SetPositionRaw(const Vec3& position)
{
    obj->pos = position;
}

void SlideModel::SetRotation(const Vec3& rotation)
{
    obj->rotation = rotation;
}

void SlideModel::SetColor(int type, const Color& color)
{
    obj->color = color;
}

void SlideModel::AnimateMotion(CREFSTR propertyName, float value, float duration, float delay, Easing::EasingFunc func, Operator op)
{
    if (propertyName == "x")
    {
        if (func)
        {
            //obj->TweenFloat(Utils::ProcessOperator(obj->pos.x, value, op), &obj->pos.x, duration, func, delay);
        }
        else
        {
            obj->pos.x = Utils::ProcessOperator(obj->pos.x, value, op);
        }
    }
    else if (propertyName == "y")
    {
        if (func)
        {
            //obj->TweenFloat(Utils::ProcessOperator(obj->pos.y, value, op), &obj->pos.y, duration, func, delay);
        }
        else
        {
            obj->pos.y = Utils::ProcessOperator(obj->pos.y, value, op);
        }
    }
    else if (propertyName == "z")
    {
        if (func)
        {
            //obj->TweenFloat(Utils::ProcessOperator(obj->pos.z, value, op), &obj->pos.z, duration, func, delay);
        }
        else
        {
            obj->pos.z = Utils::ProcessOperator(obj->pos.z, value, op);
        }
    }
    else if (propertyName == "scale_x")
    {
        if (func)
        {
            //obj->TweenFloat(Utils::ProcessOperator(obj->scale.x, value, op), &obj->scale.x, duration, func, delay);
        }
        else
        {
            obj->scale.x = Utils::ProcessOperator(obj->scale.x, value, op);
        }
    }
    else if (propertyName == "scale_y")
    {
        if (func)
        {
            //obj->TweenFloat(Utils::ProcessOperator(obj->scale.y, value, op), &obj->scale.y, duration, func, delay);
        }
        else
        {
            obj->scale.y = Utils::ProcessOperator(obj->scale.y, value, op);
        }
    }
    else if (propertyName == "scale_z")
    {
        if (func)
        {
            //obj->TweenFloat(Utils::ProcessOperator(obj->scale.z, value, op), &obj->scale.z, duration, func, delay);
        }
        else
        {
            obj->scale.z = Utils::ProcessOperator(obj->scale.z, value, op);
        }
    }
    else if (propertyName == "scale")
    {
        if (func)
        {
            //obj->TweenFloat(Utils::ProcessOperator(obj->scale.x, value, op), &obj->scale.x, duration, func, delay);
            //obj->TweenFloat(Utils::ProcessOperator(obj->scale.y, value, op), &obj->scale.y, duration, func, delay);
        }
        else
        {
            obj->scale = Vec3(Utils::ProcessOperator(obj->scale.x, value, op), Utils::ProcessOperator(obj->scale.y, value, op), Utils::ProcessOperator(obj->scale.z, value, op));
        }
    }
    else if (propertyName == "rot_x")
    {
        if (func)
        {
            obj->TweenFloat(Utils::ProcessOperator(obj->rotation.x, value, op), &obj->rotation.x, duration, func, delay);
        }
        else
        {
            obj->rotation.x = Utils::ProcessOperator(obj->rotation.x, value, op);
        }
    }
    else if (propertyName == "rot_y")
    {
        if (func)
        {
            obj->TweenFloat(Utils::ProcessOperator(obj->rotation.y, value, op), &obj->rotation.y, duration, func, delay);
        }
        else
        {
            obj->rotation.y = Utils::ProcessOperator(obj->rotation.y, value, op);
        }
    }
    else if (propertyName == "rot_z")
    {
        if (func)
        {
            obj->TweenFloat(Utils::ProcessOperator(obj->rotation.z, value, op), &obj->rotation.z, duration, func, delay);
        }
        else
        {
            obj->rotation.z = Utils::ProcessOperator(obj->rotation.z, value, op);
        }
    }
}

void SlideModel::AnimateColor(CREFSTR propertyName, const Color& value, float duration, float delay, Easing::EasingFunc func)
{
}

Vec3 SlideModel::GetSize()
{
    return Vec3(0);
}

Vec3 SlideModel::GetPosition()
{
    return obj->pos;
}

Vec3 SlideModel::GetScale()
{
    return obj->scale;
}
