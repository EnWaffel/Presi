#include "SlideObject.h"
#include "Utils.h"

SlideObjectType StringToSlideObjectType(const std::string& str)
{
    std::string type = Utils::ToLower(str);

    if (type == "image")
    {
        return SlideObjectType::IMAGE;
    }
    else if (type == "text")
    {
        return SlideObjectType::TEXT;
    }
    else if (type == "video")
    {
        return SlideObjectType::VIDEO;
    }
    else if (type == "model")
    {
        return SlideObjectType::MODEL;
    }
    else {
        return SlideObjectType::UNKNOWN;
    }
}

std::string SlideObjectTypeToString(SlideObjectType type)
{
    switch (type)
    {
    case SlideObjectType::IMAGE: return "image";
    case SlideObjectType::TEXT: return "text";
    case SlideObjectType::VIDEO: return "video";
    case SlideObjectType::MODEL: return "model";
    default: return "unknown";
    }
}
