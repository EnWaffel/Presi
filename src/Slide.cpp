#include "Slide.h"
#include "SlideImage.h"
#include "Utils.h"
#include "SlideText.h"
#include "SlideVideo.h"
#include "PresentationFile.h"
#include "SlideModel.h"
#include "Presi.h"

#include <algorithm>

extern WINDOW wnd;
extern bool presi3D;
extern Presentation* _presi;

static Color HexToColor(uint32_t hex)
{
    Color c;
    
    if (hex <= 0xFFFFFF)
    {
        c.r = (hex >> 16) & 0xFF;
        c.g = (hex >> 8)  & 0xFF;
        c.b = (hex)       & 0xFF;
        c.a = 0xFF;
    }
    else
    {
        c.r = (hex >> 24) & 0xFF;
        c.g = (hex >> 16) & 0xFF;
        c.b = (hex >> 8)  & 0xFF;
        c.a = (hex)       & 0xFF;
    }

    c /= 255.0f;

    return c;
}

static Color HexStrToColor(const std::string& hexStr)
{
    Color c; 

    std::string hex = hexStr;

    if (!hex.empty() && hex[0] == '#')
    {
        hex = hex.substr(1);
    }

    if (hex.length() != 6 && hex.length() != 8)
    {
        return c;
    }

    uint32_t hexValue;
    std::stringstream ss;
    ss << std::hex << hex;
    ss >> hexValue;

    if (hex.length() == 6)
    {
        c.r = (hexValue >> 16) & 0xFF;
        c.g = (hexValue >> 8) & 0xFF;
        c.b = hexValue & 0xFF;
        c.a = 255;
    }
    else
    {
        c.r = (hexValue >> 24) & 0xFF;
        c.g = (hexValue >> 16) & 0xFF;
        c.b = (hexValue >> 8) & 0xFF;
        c.a = hexValue & 0xFF;
    }

    c /= 255.0f;

    return c;
}

static Color ParseColorString(const std::string& str)
{
    if (str.front() == '#')
    {
        return HexStrToColor(str);
    }
    else if (str.length() > 2 && str.substr(0, 2) == "0x")
    {
        return HexStrToColor(str.substr(2));
    }

    return PX_WHITE;
}

static SlideImage* CreateImageObject(const SlideObjectData& data)
{
    SlideImage* obj = new SlideImage(AssetManager::GetTexture(data.file));
    obj->type = SlideObjectType::IMAGE;
    return obj;
}

static SlideText* CreateTextObject(const SlideObjectData& data)
{
    SlideText* obj = new SlideText(AssetManager::GetFont(data.font + std::to_string(data.textBaseSize)), data.text, data.textSize, data.outlineWidth);
    obj->type = SlideObjectType::TEXT;
    obj->SetColor(COLOR_FOREGROUND, ParseColorString(data.color));
    obj->SetColor(COLOR_BACKGROUND, ParseColorString(data.bgColor));
    obj->SetColor(COLOR_OUTLINE, ParseColorString(data.outlineColor));
    return obj;
}

static SlideVideo* CreateVideoObject(const SlideObjectData& data, CREFSTR dirName)
{
    SlideVideo* obj = new SlideVideo(FileUtils::CombinePaths(PRESENTATIONS_DIR, dirName, data.file));
    obj->type = SlideObjectType::VIDEO;
    return obj;
}

static SlideModel* CreateModelObject(const SlideObjectData& data)
{
    SlideModel* obj = new SlideModel(AssetManager::GetModel(data.file));
    obj->type = SlideObjectType::MODEL;
    return obj;
}

static float SumActions(AnimationEvent& anim)
{
    float total = 0.0f;

    for (AnimationAction& action : anim.actions)
    {
        total += action.duration + action.delay;
    }

    return total;
}

Slide::Slide()
{
}

Slide::~Slide()
{
    for (SlideObject* obj : objects)
    {
        delete obj;
    }
}

bool Slide::Build(std::unique_ptr<PresentationFile>& presiFile, std::shared_ptr<SlideFile>& file)
{
    if (!LoadScripts(file->scriptFiles, presiFile->meta.dirName))
    {
        Utils::ShowErrorBox("Loading Error", "Failed to load scripts!");
        return false;
    }

    CallGlobal("G_OnLoad");

    for (const SlideObjectData& data : file->objects)
    {
        SlideObject* obj = nullptr;

        switch (data.type)
        {
        case SlideObjectType::IMAGE: obj = CreateImageObject(data); break;
        case SlideObjectType::TEXT: obj = CreateTextObject(data); break;
        case SlideObjectType::VIDEO: obj = CreateVideoObject(data, presiFile->meta.dirName); break;
        case SlideObjectType::MODEL: obj = CreateModelObject(data); break;
        default:
        {
            Utils::ShowWarningBox("Object Creation Warning", "Tried to create an unknown object type! (\"" + data.name + "\")");
            break;
        }
        }

        if (!obj) continue;

        obj->name = data.name;

        Vec3 size = obj->GetSize();

        if (data.doSizeX) size.x = data.size.x;
        if (data.doSizeY) size.y = data.size.y;
        if (data.doSizeZ) size.z = data.size.z;

        obj->SetSize(size);
        obj->SetScale(data.scale);
        obj->SetPosition(data.align, data.offset);
        obj->SetColor(COLOR_DEFAULT, ParseColorString(data.color));
        obj->SetColor(COLOR_FOREGROUND, ParseColorString(data.color));
        obj->SetColor(COLOR_BACKGROUND, ParseColorString(data.bgColor));
        obj->visible = data.visible;

        objects.push_back(obj);
    }

    for (const SlideSequenceEventData& data : file->sequence)
    {
        if (data.targetType == EventTarget::OBJECT && data.action == EventAction::PLAY)
        {
            SlideObject* obj = GetObjectByName(data.target1);
            if (!obj) continue;
            obj->visible = false;
        }

        SequenceEvent event{};
        event.action = data.action;
        event.targetType = data.targetType;
        event.isCamera = data.isCamera;
        event.triggerMode = data.triggerMode;

        if (event.targetType == EventTarget::OBJECT)
        {
            event.objTarget = GetObjectByName(data.target1);
        }
        else
        {
            event.strTarget = data.target1;
        }

        event.otherTarget = data.target2;

        printf("action: %s\n", EventActionToString(event.action).c_str());
        sequenceList.push_back(event);
    }

    for (const SlideAnimationData& data : file->animations)
    {
        AnimationEvent anim{};
        anim.name = data.name;

        for (const SlideAnimationActionData& actionData : data.actions)
        {
            AnimationAction action{};

            action.duration = Utils::ParseTime(actionData.duration);
            action.delay = Utils::ParseTime(actionData.delay);
            action.type = actionData.type;

            if (actionData.type == ActionType::MOTION)
            {
                action.op = Utils::ParseOperator(actionData.targetValue);
                action.targetPropertyName = actionData.targetProperty;
                action.motionType = actionData.motionType;
                action.easeFunc = Easing::StringToEasing(Utils::ToUpper(actionData.ease));

                if (!actionData.targetValue.empty())
                {
                    if (actionData.targetValue.front() == '#')
                    {
                        action.cValue = HexStrToColor(actionData.targetValue);
                    }
                    else if (actionData.targetValue.length() > 2 && actionData.targetValue.substr(0, 2) == "0x")
                    {
                        action.cValue = HexStrToColor(actionData.targetValue.substr(2));
                    }
                    else if (!isdigit(actionData.targetValue.front()))
                    {
                        if (actionData.targetValue.length() > 2)
                        {
                            if (actionData.targetValue.substr(0, 2) == "--")
                            {
                                action.op = Operator::NONE;
                                action.fValue = -atof(actionData.targetValue.substr(2).c_str());    
                            }
                        }
                        else
                        {
                            action.fValue = atof(actionData.targetValue.substr(1).c_str());
                        }
                    }
                    else
                    {
                        action.fValue = atof(actionData.targetValue.c_str());
                    }
                }
            }
            else
            {
                Utils::ShowErrorBox("Slide Building Error", "Invalid animation action! (\"" + data.name + "\")");
                return false;
            }

            anim.actions.push_back(action);
        }

        animations.insert({ data.name, anim });
    }

    CallGlobal("G_OnLoadComplete");

    for (SequenceEvent& event : sequenceList)
    {
        if (event.triggerMode != EventTriggerMode::AT_START) sequence.push(event);
    }

    return true;
}

void Slide::Next()
{
    if (sequence.empty()) return;

    SequenceEvent& event = sequence.front();
    sequence.pop();

    ExecuteEvent(event);

    printf("(next) action: %s\n", EventActionToString(event.action).c_str());

    if (sequence.front().triggerMode == EventTriggerMode::FOLLOW_PREV)
    {
        Next();
    }

    if (sequence.front().triggerMode == EventTriggerMode::AFTER_PREV && event.targetType == EventTarget::ANIMATION)
    {
        if (animations.count(event.strTarget) < 1) return;
        AnimationEvent& animEvent = animations.at(event.strTarget);

        TimedSequenceEvent timedEvent{};
        timedEvent.event = sequence.front();
        timedEvent.time = SumActions(animEvent);

        timedEvents.push_back(timedEvent);

        sequence.pop();
    }
}

void Slide::ExecuteEvent(SequenceEvent& event)
{
    if (event.targetType == EventTarget::OBJECT)
    {
        if (!event.objTarget) return;

        SlideVideo* video = dynamic_cast<SlideVideo*>(event.objTarget);

        printf("%s\n", EventActionToString(event.action).c_str());

        switch (event.action)
        {
        case EventAction::SHOW: event.objTarget->visible = true; break;
        case EventAction::HIDE: event.objTarget->visible = false; break;
        case EventAction::PLAY:
        {
            if (event.objTarget->type != SlideObjectType::VIDEO) break;
            video->visible = true;
            video->Play();
            break;
        }
        case EventAction::STOP:
        {
            if (event.objTarget->type != SlideObjectType::VIDEO) break;
            video->visible = false;
            video->Stop();
            break;
        }
        case EventAction::PAUSE:
        {
            if (event.objTarget->type != SlideObjectType::VIDEO) break;
            video->Pause();
            break;
        }
        case EventAction::RESUME:
        {
            if (event.objTarget->type != SlideObjectType::VIDEO) break;
            video->Resume();
            break;
        }
        }
    }
    else if (event.targetType == EventTarget::ANIMATION)
    {
        switch (event.action)
        {
        case EventAction::PLAY: PlayAnimation(event); break;
        }
    }
    else if (event.targetType == EventTarget::SLIDE)
    {
        if (event.action == EventAction::NEXT)
        {
            _presi->NextSlide();
        }
    }
    else if (event.targetType == EventTarget::SCRIPT)
    {
        switch (event.action)
        {
        case EventAction::SET_PROPERTY: _presi->SetScriptPropertyGlobal(event); break;
        }
    }

    event.executed = true;
}

SlideObject* Slide::GetObjectByName(CREFSTR name)
{
    for (SlideObject* obj : objects)
    {
        if (obj->name == name) return obj;   
    }

    return nullptr;
}

bool Slide::IsFinished()
{
    return sequence.empty();
}

void Slide::PlayAnimation(SequenceEvent& event)
{
    if (animations.count(event.strTarget) < 1) return;

    AnimationEvent& anim = animations.at(event.strTarget);

    for (AnimationAction& action : anim.actions)
    {
        switch (action.type)
        {
        case ActionType::MOTION:
        {
            SlideObject* obj = GetObjectByName(event.otherTarget);
            if (!obj && !event.isCamera) break;

            Easing::EasingFunc func = PX_LINEAR;

            switch (action.motionType)
            {
            case MotionType::SNAP: func = nullptr; break;
            case MotionType::TWEEN: func = action.easeFunc; break;
            }

            if (event.isCamera)
            {
                if (event.otherTarget == "3d")
                {
                    _presi->GetCamera3DAdapter().AnimateMotion(action.targetPropertyName, action.fValue, action.duration, action.delay, func, action.op);
                }
            }
            else
            {
                if (action.targetPropertyName == "color")
                {
                    obj->AnimateColor(action.targetPropertyName, action.cValue, action.duration, action.delay, func);
                }
                else
                {
                    obj->AnimateMotion(action.targetPropertyName, action.fValue, action.duration, action.delay, func, action.op);
                }
            }


            break;
        }
        }
    }
}

bool Slide::IsTransitionFinished(bool out)
{
    return false;
}

bool Slide::HasTransition(bool out)
{
    return out ? transitionOut.type != Transition::NONE : transitionIn.type != Transition::NONE;
}

void Slide::Show()
{
    for (SequenceEvent& event : sequenceList)
    {
        if (event.executed) continue;

        if (event.triggerMode == EventTriggerMode::AT_START)
        {
            ExecuteEvent(event);
        }
    }
}

void Slide::Hide()
{
    for (SequenceEvent& event : sequenceList)
    {
        if (event.executed) continue;

        if (event.triggerMode == EventTriggerMode::AT_END)
        {
            ExecuteEvent(event);
        }
    }
}

void Slide::AddObject(SlideObject* obj)
{
    objects.push_back(obj);
}

void Slide::Draw(const DrawData& data)
{
    drawCallNum++;

    if (drawCallNum == 1 || !presi3D)
    {
        for (SlideObject* obj : objects)
        {
            if (!obj->visible) continue;
            if (obj->type != SlideObjectType::MODEL) continue;

            obj->Draw(data);
        }
    }
    else
    {
        drawCallNum = 0;

        for (SlideObject* obj : objects)
        {
            if (!obj->visible) continue;
            if (obj->type == SlideObjectType::MODEL) continue;

            obj->Draw(data);
        }
    }
}

void Slide::Update(float delta)
{
    updateCallNum++;

    if (updateCallNum == 1 || !presi3D)
    {
        for (SlideObject* obj : objects)
        {
            obj->Update(delta);
        }

        for (TimedSequenceEvent& event : timedEvents)
        {
            event.time -= delta;

            if (event.time <= 0.0f)
            {
                ExecuteEvent(event.event);
            }
        }

        timedEvents.erase(std::remove_if(timedEvents.begin(), timedEvents.end(), [](TimedSequenceEvent& event) { return event.time <= 0.0f; }), timedEvents.end());
    }
    else
    {
        updateCallNum = 0;
    }
}
