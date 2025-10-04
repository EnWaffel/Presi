#include "SlideImage.h"
#include "Utils.h"

extern WINDOW wnd;

SlideImage::SlideImage(TEXTURE tex)
{
    sprite.SetTexture(tex);
}

SlideImage::~SlideImage()
{
}

void SlideImage::Draw(const DrawData& data)
{
    sprite.Draw(data);
}

void SlideImage::Update(float delta)
{
    sprite.Update(delta);
}

void SlideImage::SetPosition(Alignment align, const Vec3& offset)
{
    Vec2i fixedSize = wnd->GetFixedSize();
    Vec2 scaledSize = sprite.size * sprite.scale;

    switch (align)
    {
    case Alignment::CENTER:
    {
        sprite.Center(XY);
        break;
    }
    case Alignment::CENTER_LEFT:
    {
        sprite.Center(Y);
        sprite.pos.x = 0;
        break;
    }
    case Alignment::CENTER_RIGHT:
    {
        sprite.Center(Y);
        sprite.pos.x = fixedSize.x - scaledSize.x;
        break;
    }
    case Alignment::CENTER_TOP:
    {
        sprite.Center(X);
        sprite.pos.y = 0;
        break;
    }
    case Alignment::CENTER_BOTTOM:
    {
        sprite.Center(X);
        sprite.pos.y = fixedSize.y - scaledSize.y;
        break;
    }
    case Alignment::TOP_LEFT:
    {
        sprite.pos = 0;
        break;
    }
    case Alignment::TOP_RIGHT:
    {
        sprite.pos.x = fixedSize.x - scaledSize.x;
        sprite.pos.y = 0;
        break;
    }
    case Alignment::BOTTOM_LEFT:
    {
        sprite.pos.x = 0;
        sprite.pos.y = fixedSize.y - scaledSize.y;
        break;
    }
    case Alignment::BOTTOM_RIGHT:
    {
        sprite.pos.x = fixedSize.x - scaledSize.x;
        sprite.pos.y = fixedSize.y - scaledSize.y;
        break;
    }
    case Alignment::CENTER_X:
    {
        sprite.Center(X);
        break;
    }
    case Alignment::CENTER_Y:
    {
        sprite.Center(Y);
        break;
    }
    }

    sprite.pos += offset.asVec2();
}

void SlideImage::SetSize(const Vec3& size)
{
    sprite.size = size.asVec2();
}

void SlideImage::SetScale(const Vec3& scale)
{
    sprite.scale = scale.asVec2();
}

void SlideImage::SetPositionRaw(const Vec3& position)
{
    sprite.pos = position.asVec2();
}

void SlideImage::SetRotation(const Vec3& rotation)
{
    sprite.rotation = rotation.z;
}

void SlideImage::SetColor(int type, const Color& color)
{
}

void SlideImage::AnimateMotion(CREFSTR propertyName, float value, float duration, float delay, Easing::EasingFunc func, Operator op)
{
    if (propertyName == "x")
    {
        if (func)
        {
            sprite.TweenFloat(Utils::ProcessOperator(sprite.pos.x, value, op), &sprite.pos.x, duration, func, delay);
        }
        else
        {
            sprite.pos.x = Utils::ProcessOperator(sprite.pos.x, value, op);
        }
    }
    else if (propertyName == "y")
    {
        if (func)
        {
            sprite.TweenFloat(Utils::ProcessOperator(sprite.pos.y, value, op), &sprite.pos.y, duration, func, delay);
        }
        else
        {
            sprite.pos.y = Utils::ProcessOperator(sprite.pos.y, value, op);
        }
    }
    else if (propertyName == "w" || propertyName == "width")
    {
        if (func)
        {
            sprite.TweenFloat(Utils::ProcessOperator(sprite.size.x, value, op), &sprite.size.x, duration, func, delay);
        }
        else
        {
            sprite.size.x = Utils::ProcessOperator(sprite.size.x, value, op);
        }
    }
    else if (propertyName == "h" || propertyName == "height")
    {
        if (func)
        {
            sprite.TweenFloat(Utils::ProcessOperator(sprite.size.y, value, op), &sprite.size.y, duration, func, delay);
        }
        else
        {
            sprite.size.y = Utils::ProcessOperator(sprite.size.y, value, op);
        }
    }
    else if (propertyName == "scale_x")
    {
        if (func)
        {
            sprite.TweenFloat(Utils::ProcessOperator(sprite.scale.x, value, op), &sprite.scale.x, duration, func, delay);
        }
        else
        {
            sprite.scale.x = Utils::ProcessOperator(sprite.scale.x, value, op);
        }
    }
    else if (propertyName == "scale_y")
    {
        if (func)
        {
            sprite.TweenFloat(Utils::ProcessOperator(sprite.scale.y, value, op), &sprite.scale.y, duration, func, delay);
        }
        else
        {
            sprite.scale.y = Utils::ProcessOperator(sprite.scale.y, value, op);
        }
    }
    else if (propertyName == "scale")
    {
        if (func)
        {
            sprite.TweenFloat(Utils::ProcessOperator(sprite.scale.x, value, op), &sprite.scale.x, duration, func, delay);
            sprite.TweenFloat(Utils::ProcessOperator(sprite.scale.y, value, op), &sprite.scale.y, duration, func, delay);
        }
        else
        {
            sprite.scale = Vec2(Utils::ProcessOperator(sprite.scale.x, value, op), Utils::ProcessOperator(sprite.scale.y, value, op));
        }
    }
    else if (propertyName == "alpha")
    {
        if (func)
        {
            sprite.TweenFloat(Utils::ProcessOperator(sprite.color.a, value, op), &sprite.color.a, duration, func, delay);
        }
        else
        {
            sprite.color.a = Utils::ProcessOperator(sprite.color.a, value, op);
        }
    }
}

void SlideImage::AnimateColor(CREFSTR propertyName, const Color& value, float duration, float delay, Easing::EasingFunc func)
{
    if (propertyName == "color")
    {
        if (func)
        {
            sprite.TweenColor(value, &sprite.color, duration, func, delay);
        }
        else
        {
            sprite.color = value;
        }
    }
}

Vec3 SlideImage::GetSize()
{
    return Vec2(sprite.tex->GetWidth(), sprite.tex->GetHeight()).asVec3();
}

Vec3 SlideImage::GetPosition()
{
    return sprite.pos.asVec3();
}

Vec3 SlideImage::GetScale()
{
    return sprite.scale.asVec3();
}
