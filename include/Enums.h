#pragma once

#include <string>

enum class MotionType
{
    LINEAR,
    TWEEN,
    SNAP
};

std::string MotionTypeToString(MotionType type);
MotionType StringToMotionType(const std::string& str);

enum class EventTarget
{
    NONE,
    OBJECT,
    ANIMATION,
    SLIDE,
    SCRIPT
};

std::string EventTargetToString(EventTarget target);
EventTarget StringToEventTarget(const std::string& str);

enum class EventAction
{
    SHOW,
    HIDE,
    PLAY,
    STOP,
    PAUSE,
    RESUME,
    NEXT,
    SET_PROPERTY
};

std::string EventActionToString(EventAction action);
EventAction StringToEventAction(const std::string& str);

enum class Alignment
{
    NONE,

    CENTER,

    CENTER_LEFT,
    CENTER_RIGHT,
    CENTER_TOP,
    CENTER_BOTTOM,

    TOP_LEFT,
    TOP_RIGHT,

    BOTTOM_LEFT,
    BOTTOM_RIGHT,

    CENTER_X,
    CENTER_Y
};

std::string AlignmentToString(Alignment align);
Alignment StringToAlignment(const std::string& str);

enum class Transition
{
    NONE,
    FADE_BLACK,
    FADE_WHITE,
    FADE_OVER
};

std::string TransitionToString(Transition transition);
Transition StringToTransition(const std::string& transition);

enum class TimeUnit
{
    MILLISECOND,
    SECOND,
    MINUTE,
    HOUR
};

std::string TimeUnitToString(TimeUnit unit);
TimeUnit StringToTimeUnit(const std::string& unit);

enum class Operator
{
    NONE,
    ADD,
    SUBTRACT,
    MULTIPLY,
    DIVIDE
};

std::string OperatorToString(Operator op);
Operator StringToOperator(const std::string& op);

enum class ActionType
{
    NONE,
    MOTION
};

std::string ActionTypeToString(ActionType type);
ActionType StringToActionType(const std::string& type);

enum class EventTriggerMode
{
    DEFAULT,
    AT_START,
    FOLLOW_PREV,
    AT_END,
    AFTER_PREV
};

std::string EventTriggerModeToString(EventTriggerMode mode);
EventTriggerMode StringToEventTriggerMode(const std::string& mode);