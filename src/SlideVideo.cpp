#include "SlideVideo.h"
#include "Utils.h"

extern WINDOW wnd;

SlideVideo::SlideVideo(CREFSTR file)
{
    player = VideoPlayer::Create(file, false);
}

SlideVideo::~SlideVideo()
{
    delete player;
}

void SlideVideo::Draw(const DrawData& data)
{
    player->Draw(data);
}

void SlideVideo::Update(float delta)
{
    player->Update(delta);
}

void SlideVideo::SetPosition(Alignment align, const Vec3& offset)
{
    Vec2i fixedSize = wnd->GetFixedSize();
    Vec2 scaledSize = player->size * player->scale;

    switch (align)
    {
    case Alignment::CENTER:
    {
        player->pos.x = fixedSize.x / 2 - player->size.x / 2;
        player->pos.y = fixedSize.y / 2 - player->size.y / 2;
        break;
    }
    case Alignment::CENTER_LEFT:
    {
        player->pos.y = fixedSize.y / 2 - player->size.y / 2;
        player->pos.x = 0;
        break;
    }
    case Alignment::CENTER_RIGHT:
    {
        player->pos.y = fixedSize.y / 2 - player->size.y / 2;
        player->pos.x = fixedSize.x - scaledSize.x;
        break;
    }
    case Alignment::CENTER_TOP:
    {
        player->pos.x = fixedSize.x / 2 - player->size.x / 2;
        player->pos.y = 0;
        break;
    }
    case Alignment::CENTER_BOTTOM:
    {
        player->pos.x = fixedSize.x / 2 - player->size.x / 2;
        player->pos.y = fixedSize.y - scaledSize.y;
        break;
    }
    case Alignment::TOP_LEFT:
    {
        player->pos = 0;
        break;
    }
    case Alignment::TOP_RIGHT:
    {
        player->pos.x = fixedSize.x - scaledSize.x;
        player->pos.y = 0;
        break;
    }
    case Alignment::BOTTOM_LEFT:
    {
        player->pos.x = 0;
        player->pos.y = fixedSize.y - scaledSize.y;
        break;
    }
    case Alignment::BOTTOM_RIGHT:
    {
        player->pos.x = fixedSize.x - scaledSize.x;
        player->pos.y = fixedSize.y - scaledSize.y;
        break;
    }
    case Alignment::CENTER_X:
    {
        player->pos.x = fixedSize.x / 2 - player->size.x / 2;
        break;
    }
    case Alignment::CENTER_Y:
    {
        player->pos.y = fixedSize.y / 2 - player->size.y / 2;
        break;
    }
    }

    player->pos += offset.asVec2();
}

void SlideVideo::SetSize(const Vec3& size)
{
    player->size = size.asVec2();
}

void SlideVideo::SetScale(const Vec3& scale)
{
    player->scale = scale.asVec2();
}

void SlideVideo::SetPositionRaw(const Vec3& position)
{
    player->pos = position.asVec2();
}

void SlideVideo::SetRotation(const Vec3& rotation)
{
    player->rotation = rotation.z;
}

void SlideVideo::SetColor(int type, const Color& color)
{
}

void SlideVideo::AnimateMotion(CREFSTR propertyName, float value, float duration, float delay, Easing::EasingFunc func, Operator op)
{
        if (propertyName == "x")
    {
        if (func)
        {
            player->TweenFloat(Utils::ProcessOperator(player->pos.x, value, op), &player->pos.x, duration, func, delay);
        }
        else
        {
            player->pos.x = Utils::ProcessOperator(player->pos.x, value, op);
        }
    }
    else if (propertyName == "y")
    {
        if (func)
        {
            player->TweenFloat(Utils::ProcessOperator(player->pos.y, value, op), &player->pos.y, duration, func, delay);
        }
        else
        {
            player->pos.y = Utils::ProcessOperator(player->pos.y, value, op);
        }
    }
    else if (propertyName == "w" || propertyName == "width")
    {
        if (func)
        {
            player->TweenFloat(Utils::ProcessOperator(player->size.x, value, op), &player->size.x, duration, func, delay);
        }
        else
        {
            player->size.x = Utils::ProcessOperator(player->size.x, value, op);
        }
    }
    else if (propertyName == "h" || propertyName == "height")
    {
        if (func)
        {
            player->TweenFloat(Utils::ProcessOperator(player->size.y, value, op), &player->size.y, duration, func, delay);
        }
        else
        {
            player->size.y = Utils::ProcessOperator(player->size.y, value, op);
        }
    }
    else if (propertyName == "scale_x")
    {
        if (func)
        {
            player->TweenFloat(Utils::ProcessOperator(player->scale.x, value, op), &player->scale.x, duration, func, delay);
        }
        else
        {
            player->scale.x = Utils::ProcessOperator(player->scale.x, value, op);
        }
    }
    else if (propertyName == "scale_y")
    {
        if (func)
        {
            player->TweenFloat(Utils::ProcessOperator(player->scale.y, value, op), &player->scale.y, duration, func, delay);
        }
        else
        {
            player->scale.y = Utils::ProcessOperator(player->scale.y, value, op);
        }
    }
    else if (propertyName == "scale")
    {
        if (func)
        {
            player->TweenFloat(Utils::ProcessOperator(player->scale.x, value, op), &player->scale.x, duration, func, delay);
            player->TweenFloat(Utils::ProcessOperator(player->scale.y, value, op), &player->scale.y, duration, func, delay);
        }
        else
        {
            player->scale = Vec2(Utils::ProcessOperator(player->scale.x, value, op), Utils::ProcessOperator(player->scale.y, value, op));
        }
    }
}

void SlideVideo::AnimateColor(CREFSTR propertyName, const Color& value, float duration, float delay, Easing::EasingFunc func)
{
}

Vec3 SlideVideo::GetSize()
{
    return player->size.asVec3();
}

Vec3 SlideVideo::GetPosition()
{
    return player->pos.asVec3();
}

Vec3 SlideVideo::GetScale()
{
    return player->scale.asVec3();
}

void SlideVideo::Play()
{
    player->Play();
}

void SlideVideo::Stop()
{
    player->Stop();
}

void SlideVideo::Pause()
{
    player->Pause();
}

void SlideVideo::Resume()
{
    player->Resume();
}
