#include "Enums.h"
#include "Utils.h"

std::string TransitionToString(Transition transition)
{
    switch (transition)
    {
    default: return "None";
    }
}

Transition StringToTransition(const std::string& transition)
{
    std::string name = Utils::ToLower(transition);

    

    return Transition::NONE;
}

std::string TimeUnitToString(TimeUnit unit)
{
    switch (unit)
    {
    case TimeUnit::MILLISECOND: return "ms";
    case TimeUnit::MINUTE: return "m";
    case TimeUnit::HOUR: return "h";
    default: return "s";
    }
}

TimeUnit StringToTimeUnit(const std::string &unit)
{
    std::string name = Utils::ToLower(unit);

    if (name == "ms")
    {
        return TimeUnit::MILLISECOND;
    }
    else if (name == "m")
    {
        return TimeUnit::MINUTE;
    }
    else if (name == "h")
    {
        return TimeUnit::HOUR;
    }

    return TimeUnit::SECOND;
}

std::string OperatorToString(Operator op)
{
    switch (op)
    {
    case Operator::ADD: return "+";
    case Operator::SUBTRACT: return "-";
    case Operator::MULTIPLY: return "*";
    case Operator::DIVIDE: return "/";
    default: return "?";
    }
}

Operator StringToOperator(const std::string& op)
{
    std::string name = Utils::ToLower(op);

    if (name == "+")
    {
        return Operator::ADD;
    }
    else if (name == "-")
    {
        return Operator::SUBTRACT;
    }
    else if (name == "*")
    {
        return Operator::MULTIPLY;
    }
    else if (name == "/")
    {
        return Operator::DIVIDE;
    }

    return Operator::NONE;
}

std::string ActionTypeToString(ActionType type)
{
    switch (type)
    {
    case ActionType::MOTION: return "motion";
    default: return "none";
    }
}

ActionType StringToActionType(const std::string& type)
{
    std::string name = Utils::ToLower(type);

    if (name == "motion")
    {
        return ActionType::MOTION;
    }

    return ActionType::NONE;
}

std::string EventTriggerModeToString(EventTriggerMode mode)
{
    switch (mode)
    {
    case EventTriggerMode::AT_START: return "At Start";
    case EventTriggerMode::FOLLOW_PREV: return "Follow Previous";
    case EventTriggerMode::AT_END: return "At End";
    case EventTriggerMode::AFTER_PREV: return "After Previous";
    default: return "Default";
    }
}

EventTriggerMode StringToEventTriggerMode(const std::string& mode)
{
    std::string name = Utils::ToLower(mode);

    if (name == "at_start")
    {
        return EventTriggerMode::AT_START;
    }
    else if (name == "follow_prev")
    {
        return EventTriggerMode::FOLLOW_PREV;
    }
    else if (name == "at_end")
    {
        return EventTriggerMode::AT_END;
    }
    else if (name == "after_prev")
    {
        return EventTriggerMode::AFTER_PREV;
    }

    return EventTriggerMode::DEFAULT;
}

std::string MotionTypeToString(MotionType type)
{
    switch (type)
    {
    case MotionType::TWEEN: return "Tween";
    case MotionType::SNAP: return "Snap";
    default: return "Linear";
    }
}

MotionType StringToMotionType(const std::string& str)
{
    std::string name = Utils::ToLower(str);

    if (name == "tween")
    {
        return MotionType::TWEEN;
    }
    else if (name == "snap")
    {
        return MotionType::SNAP;
    }

    return MotionType::LINEAR;
}

std::string EventTargetToString(EventTarget target)
{
    switch (target)
    {
    case EventTarget::OBJECT: return "Object";
    case EventTarget::ANIMATION: return "Animation";
    case EventTarget::SLIDE: return "Slide";
    case EventTarget::SCRIPT: return "Script";
    default: return "None";
    }
}

EventTarget StringToEventTarget(const std::string& str)
{
    std::string name = Utils::ToLower(str);

    if (name == "object")
    {
        return EventTarget::OBJECT;
    }
    else if (name == "animation")
    {
        return EventTarget::ANIMATION;
    }
    else if (name == "slide")
    {
        return EventTarget::SLIDE;
    }
    else if (name == "script")
    {
        return EventTarget::SCRIPT;
    }

    return EventTarget::NONE;
}

std::string EventActionToString(EventAction action)
{
    switch (action)
    {
    case EventAction::HIDE: return "Hide";
    case EventAction::PLAY: return "Play";
    case EventAction::STOP: return "Stop";
    case EventAction::PAUSE: return "Pause";
    case EventAction::RESUME: return "Resume";
    case EventAction::NEXT: return "Next";
    case EventAction::SET_PROPERTY: return "Set Property";
    default: return "Show";
    }
}

EventAction StringToEventAction(const std::string& str)
{
    std::string name = Utils::ToLower(str);

    if (name == "hide")
    {
        return EventAction::HIDE;
    }
    else if (name == "play")
    {
        return EventAction::PLAY;
    }
    else if (name == "stop")
    {
        return EventAction::STOP;
    }
    else if (name == "pause")
    {
        return EventAction::PAUSE;
    }
    else if (name == "resume")
    {
        return EventAction::RESUME;
    }
    else if (name == "next")
    {
        return EventAction::NEXT;
    }
    else if (name == "set_property")
    {
        return EventAction::SET_PROPERTY;
    }

    return EventAction::SHOW;
}

std::string AlignmentToString(Alignment align)
{
    switch (align)
    {
    case Alignment::CENTER: return "center";
    case Alignment::CENTER_LEFT: return "center_left";
    case Alignment::CENTER_RIGHT: return "center_right";
    case Alignment::CENTER_TOP: return "center_top";
    case Alignment::CENTER_BOTTOM: return "center_bottom";
    case Alignment::TOP_LEFT: return "top_left";
    case Alignment::TOP_RIGHT: return "top_right";
    case Alignment::BOTTOM_LEFT: return "bottom_left";
    case Alignment::BOTTOM_RIGHT: return "bottom_right";
    case Alignment::CENTER_X: return "center_x";
    case Alignment::CENTER_Y: return "center_y";
    default: return "";
    }
}

Alignment StringToAlignment(const std::string& str)
{
    std::string name = Utils::ToLower(str);

    if (name == "center")
    {
        return Alignment::CENTER;
    }
    else if (name == "center_left")
    {
        return Alignment::CENTER_LEFT;
    }
    else if (name == "center_right")
    {
        return Alignment::CENTER_RIGHT;
    }
    else if (name == "center_top")
    {
        return Alignment::CENTER_TOP;
    }
    else if (name == "center_bottom")
    {
        return Alignment::CENTER_BOTTOM;
    }
    else if (name == "top_left")
    {
        return Alignment::TOP_LEFT;
    }
    else if (name == "top_right")
    {
        return Alignment::TOP_RIGHT;
    }
    else if (name == "bottom_left")
    {
        return Alignment::BOTTOM_LEFT;
    }
    else if (name == "bottom_right")
    {
        return Alignment::BOTTOM_RIGHT;
    }
    else if (name == "center_x")
    {
        return Alignment::CENTER_X;
    }
    else if (name == "center_y")
    {
        return Alignment::CENTER_Y;
    }

    return Alignment::NONE;
}
