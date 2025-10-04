#include "SlideText.h"
#include "Utils.h"

extern WINDOW wnd;

SlideText::SlideText(FONT fnt, CREFSTR txt, int textSize, float outlineWidth)
{
    text.fnt = fnt;
    text.textSize = textSize;
    text.outlineWidth = outlineWidth;
    text.SetText(ToUTF(txt));
}

SlideText::~SlideText()
{
}

void SlideText::Draw(const DrawData& data)
{
    text.Draw(data);
}

void SlideText::Update(float delta)
{
    text.Update(delta);
}

void SlideText::SetPosition(Alignment align, const Vec3& offset)
{
    Vec2i fixedSize = wnd->GetFixedSize();
    Vec2 scaledSize = text.size;

    switch (align)
    {
    case Alignment::CENTER:
    {
        text.Center(XY);
        break;
    }
    case Alignment::CENTER_LEFT:
    {
        text.Center(Y);
        text.pos.x = 0;
        break;
    }
    case Alignment::CENTER_RIGHT:
    {
        text.Center(Y);
        text.pos.x = fixedSize.x - scaledSize.x;
        break;
    }
    case Alignment::CENTER_TOP:
    {
        text.Center(X);
        text.pos.y = text.size.y;
        break;
    }
    case Alignment::CENTER_BOTTOM:
    {
        text.Center(X);
        text.pos.y = fixedSize.y - scaledSize.y;
        break;
    }
    case Alignment::TOP_LEFT:
    {
        text.pos = 0;
        break;
    }
    case Alignment::TOP_RIGHT:
    {
        text.pos.x = fixedSize.x - scaledSize.x;
        text.pos.y = 0;
        break;
    }
    case Alignment::BOTTOM_LEFT:
    {
        text.pos.x = 0;
        text.pos.y = fixedSize.y - scaledSize.y;
        break;
    }
    case Alignment::BOTTOM_RIGHT:
    {
        text.pos.x = fixedSize.x - scaledSize.x;
        text.pos.y = fixedSize.y - scaledSize.y;
        break;
    }
    case Alignment::CENTER_X:
    {
        text.Center(X);
        break;
    }
    case Alignment::CENTER_Y:
    {
        text.Center(Y);
        break;
    }
    }

    text.pos += offset.asVec2();
    text.pos += text.size.y / 2;
}

void SlideText::SetSize(const Vec3& size)
{
}

void SlideText::SetScale(const Vec3& scale)
{
}

void SlideText::SetPositionRaw(const Vec3& position)
{
    text.pos = position.asVec2();
}

void SlideText::SetRotation(const Vec3& rotation)
{
    text.rotation = rotation.z;
}

void SlideText::SetColor(int type, const Color& color)
{
    switch (type)
    {
    case COLOR_DEFAULT:
    case COLOR_FOREGROUND: text.fgColor = color; break;
    case COLOR_BACKGROUND: text.bgColor = color; break;
    case COLOR_OUTLINE: text.outlineColor = color; break;
    }
}

void SlideText::AnimateMotion(CREFSTR propertyName, float value, float duration, float delay, Easing::EasingFunc func, Operator op)
{
    if (propertyName == "x")
    {
        if (func)
        {
            text.TweenFloat(Utils::ProcessOperator(text.pos.x, value, op), &text.pos.x, duration, func, delay);
        }
        else
        {
            text.pos.x = Utils::ProcessOperator(text.pos.x, value, op);
        }
    }
    else if (propertyName == "y")
    {
        if (func)
        {
            text.TweenFloat(Utils::ProcessOperator(text.pos.y, value, op), &text.pos.y, duration, func, delay);
        }
        else
        {
            text.pos.y = Utils::ProcessOperator(text.pos.y, value, op);
        }
    }
    else if (propertyName == "w" || propertyName == "width")
    {
        if (func)
        {
            text.TweenFloat(Utils::ProcessOperator(text.size.x, value, op), &text.size.x, duration, func, delay);
        }
        else
        {
            text.size.x = Utils::ProcessOperator(text.size.x, value, op);
        }
    }
    else if (propertyName == "h" || propertyName == "height")
    {
        if (func)
        {
            text.TweenFloat(Utils::ProcessOperator(text.size.y, value, op), &text.size.y, duration, func, delay);
        }
        else
        {
            text.size.y = Utils::ProcessOperator(text.size.y, value, op);
        }
    }
}

void SlideText::AnimateColor(CREFSTR propertyName, const Color& value, float duration, float delay, Easing::EasingFunc func)
{
}

Vec3 SlideText::GetSize()
{
    return text.size.asVec3();
}

Vec3 SlideText::GetPosition()
{
    return text.pos.asVec3();
}

Vec3 SlideText::GetScale()
{
    return Vec3(text.scale);
}
