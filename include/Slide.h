#pragma once

#include "SlideFile.h"
#include "SlideObject.h"
#include "ScriptManager.h"

#include <vector>
#include <queue>
#include <unordered_map>

struct SequenceEvent
{
    EventTarget targetType = EventTarget::NONE;
    EventAction action = EventAction::SHOW;
    EventTriggerMode triggerMode = EventTriggerMode::DEFAULT;
    SlideObject* objTarget = nullptr;
    std::string strTarget;
    std::string otherTarget;
    bool isCamera;
    bool executed = false;
};

struct AnimationAction
{
    MotionType motionType;
    Operator op = Operator::NONE;
    float fValue = 0;
    std::string sValue;
    Color cValue;
    std::string targetPropertyName;
    ActionType type = ActionType::NONE;
    float duration = 0;
    float delay = 0;
    Easing::EasingFunc easeFunc = nullptr;
};

struct AnimationEvent
{
    std::string name;
    std::vector<AnimationAction> actions;  
};

struct SlideTransition
{
    Transition type = Transition::NONE;
    float duration;
    Easing::EasingFunc easeFunc = nullptr;
};

struct TimedSequenceEvent
{
    SequenceEvent event;
    float time;
};

class PresentationFile;

class Slide : public Drawable, public ScriptManager
{
private:
    std::vector<SlideObject*> objects;
    std::queue<SequenceEvent> sequence;
    std::vector<SequenceEvent> sequenceList;
    std::unordered_map<std::string, AnimationEvent> animations;
    std::vector<TimedSequenceEvent> timedEvents;
    int drawCallNum = 0;
    int updateCallNum = 0;
    SlideTransition transitionOut;
    SlideTransition transitionIn;
public:
    Slide();
    ~Slide() override;

    bool Build(std::unique_ptr<PresentationFile>& presiFile, std::shared_ptr<SlideFile>& file);
    void Next();
    void ExecuteEvent(SequenceEvent& event);
    SlideObject* GetObjectByName(CREFSTR name);
    bool IsFinished();
    void PlayAnimation(SequenceEvent& event);
    bool IsTransitionFinished(bool out);
    bool HasTransition(bool out);
    void Show();
    void Hide();
    void AddObject(SlideObject* obj);

    void Draw(const DrawData& data) override;
    void Update(float delta) override;
};