#pragma once

#include "Defs.h"
#include "SlideObject.h"

class SlideVideo : public SlideObject
{
private:
    VideoPlayer* player;
public:
    SlideVideo(CREFSTR file);
    ~SlideVideo() override;

    void Draw(const DrawData& data) override;
    void Update(float delta) override;
    
    void SetPosition(Alignment align, const Vec3& offset) override;
    void SetSize(const Vec3& size) override;
    void SetScale(const Vec3& scale) override;
    void SetPositionRaw(const Vec3& position) override;
    void SetRotation(const Vec3& rotation) override;
    void SetColor(int type, const Color& color) override;

    void AnimateMotion(CREFSTR propertyName, float value, float duration, float delay, Easing::EasingFunc func, Operator op) override;
    void AnimateColor(CREFSTR propertyName, const Color& value, float duration, float delay, Easing::EasingFunc func) override;

    Vec3 GetSize() override;
    Vec3 GetPosition() override;
    Vec3 GetScale() override;

    void Play();
    void Stop();
    void Pause();
    void Resume();
};