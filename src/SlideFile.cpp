#include "SlideFile.h"
#include "Defs.h"
#include "Utils.h"

#include <pugixml.hpp>
#include <optional>

static int _GLOBAL_OBJECT_COUNTER = 0;

static std::optional<SlideObjectData> CreateObjectData(pugi::xml_node objectNode)
{
    SlideObjectData data{};

    data.type = StringToSlideObjectType(objectNode.name());
    if (data.type == SlideObjectType::UNKNOWN)
    {
        Utils::ShowErrorBox("XML Error (Slide)", std::string("Unknown slide object: \"") + objectNode.name() + "\"");
        return std::nullopt;
    }

    pugi::xml_attribute nameAttribute = objectNode.attribute("name");
    if (nameAttribute)
    {
        data.name = nameAttribute.as_string();
    }
    else
    {
        data.name = SlideObjectTypeToString(data.type) + "#" + std::to_string(_GLOBAL_OBJECT_COUNTER++);
    }

    if (objectNode.attribute("color")) data.color = objectNode.attribute("color").as_string();
    if (objectNode.attribute("fgColor")) data.color = objectNode.attribute("fgColor").as_string();
    if (objectNode.attribute("bgColor")) data.bgColor = objectNode.attribute("bgColor").as_string();
    if (objectNode.attribute("outlineColor")) data.outlineColor = objectNode.attribute("outlineColor").as_string();
    data.outlineWidth = objectNode.attribute("outlineWidth").as_float();
    data.file = objectNode.attribute("file").as_string();
    data.font = objectNode.attribute("font").as_string();
    data.textSize = objectNode.attribute("size").as_int();
    if (objectNode.attribute("textRes")) data.textBaseSize = objectNode.attribute("textRes").as_int();
    data.align = StringToAlignment(objectNode.attribute("align").as_string());
    data.offset = Vec3(
        objectNode.attribute("x").as_float(),
        objectNode.attribute("y").as_float(),
        objectNode.attribute("z").as_float()
    );
    data.text = objectNode.attribute("text").as_string();
    if (objectNode.attribute("visible")) data.visible = Utils::ToLower(objectNode.attribute("visible").as_string()) == "true";

    data.doSizeX = false;
    data.doSizeY = false;

    if (objectNode.attribute("sizeX"))
    {
        data.doSizeX = true;
        data.size.x = objectNode.attribute("sizeX").as_float();
    }

    if (objectNode.attribute("sizeY"))
    {
        data.doSizeY = true;
        data.size.y = objectNode.attribute("sizeY").as_float();
    }

    if (objectNode.attribute("sizeZ"))
    {
        data.doSizeZ = true;
        data.size.z = objectNode.attribute("sizeZ").as_float();
    }

    data.scale = 1;

    if (objectNode.attribute("scaleX"))
    {
        data.scale.x = objectNode.attribute("scaleX").as_float();
    }

    if (objectNode.attribute("scaleY"))
    {
        data.scale.y = objectNode.attribute("scaleY").as_float();
    }

    if (objectNode.attribute("scaleZ"))
    {
        data.scale.z = objectNode.attribute("scaleZ").as_float();
    }

    if (objectNode.attribute("scale"))
    {
        data.scale = objectNode.attribute("scale").as_float();
    }

    return data;
}

std::shared_ptr<SlideFile> SlideFile::LoadFile(const std::string& path)
{
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(path.c_str());
    if (!result)
    {
        Utils::ShowErrorBox("XML Error (Slide)", "Failed to load file: " + path + "\n\n\n" + result.description());
        return nullptr;
    }
    
    pugi::xml_node root = doc.child("slide");
    if (!root)
    {
        Utils::ShowErrorBox("XML Error (Slide)", "Slide file missing root! (<slide></slide>)");
        return nullptr;
    }

    CHECK_MISSING_ATTRIBUTE(root, "slide", "name");

    SlideMeta meta{};
    meta.name = root.attribute("name").as_string();

    std::vector<SlideObjectData> objects;
    std::vector<SlideSequenceEventData> sequence;
    std::vector<SlideAnimationData> animations;
    std::vector<std::string> scriptFiles;

    pugi::xml_node objectsNode = root.child("objects");
    pugi::xml_node animationsNode = root.child("animations");
    pugi::xml_node sequenceNode = root.child("sequence");

    if (objectsNode)
    {
        for (const pugi::xml_node& objectNode : objectsNode.children())
        {
            auto data = CreateObjectData(objectNode);
            if (!data)
            {
                Utils::ShowErrorBox("XML Error", "Failed to create object!");
                return nullptr;
            }

            SlideObjectData& obj = data.value();

            objects.push_back(obj);
        }   
    }

    if (animationsNode)
    {
        auto anims = LoadAnimations(animationsNode);
        if (!anims) return nullptr;
        animations = anims.value();
    }

    if (sequenceNode)
    {
        for (const pugi::xml_node& eventNode : sequenceNode.children())
        {
            if (eventNode.name() != std::string("event")) continue;

            SlideSequenceEventData data{};

            CHECK_MISSING_ATTRIBUTE(eventNode, "event", "target");
            CHECK_MISSING_ATTRIBUTE(eventNode, "event", "action");

            data.isCamera = eventNode.attribute("camera");
            data.targetType = StringToEventTarget(eventNode.attribute("target").as_string());

            if (!data.isCamera && data.targetType != EventTarget::SLIDE) CHECK_MISSING_ATTRIBUTE(eventNode, "event", "name");

            data.action = StringToEventAction(eventNode.attribute("action").as_string());
            data.target1 = eventNode.attribute("name").as_string();
            data.target2 = eventNode.attribute(data.isCamera ? "camera" : "object").as_string();
            if (eventNode.attribute("value")) data.target2 = eventNode.attribute("value").as_string();
            data.triggerMode = eventNode.attribute("triggerMode") ? StringToEventTriggerMode(eventNode.attribute("triggerMode").as_string()) : EventTriggerMode::DEFAULT;

            sequence.push_back(data);
        }
    }
    else
    {
        Utils::ShowErrorBox("XML Error (Slide)", "Slide file missing sequence! (<sequence></sequence>)");
        return nullptr;
    }

    pugi::xml_node scriptsNode = root.child("scripts");

    for (const pugi::xml_node& scriptNode : scriptsNode.children())
    {
        if (scriptNode.name() != std::string("script")) continue;
        CHECK_MISSING_ATTRIBUTE(scriptNode, "script", "name");

        std::string file = scriptNode.attribute("name").as_string();
        if (file.empty())
        {
            Utils::ShowWarningBox("Loading Warning", "Tried to load script with no name!");
            continue;
        }

        scriptFiles.push_back(file);
    }

    return std::make_shared<SlideFile>(meta, objects, sequence, animations, scriptFiles);
}

std::optional<std::vector<SlideAnimationData>> SlideFile::LoadAnimations(pugi::xml_node& animationsNode)
{
    std::vector<SlideAnimationData> animations;

    for (const pugi::xml_node& animationNode : animationsNode.children())
    {
        CHECK_MISSING_ATTRIBUTEoptional(animationNode, "animation", "name");

        SlideAnimationData data{};
        data.name = animationNode.attribute("name").as_string();

        for (const pugi::xml_node& actionNode : animationNode.children())
        {
            std::string nodeName = actionNode.name();

            SlideAnimationActionData actionData{};

            actionData.duration = actionNode.attribute("duration") ? actionNode.attribute("duration").as_string() : "0s";

            actionData.delay = actionNode.attribute("delay").as_string();

            if (nodeName == "motion")
            {
                CHECK_MISSING_ATTRIBUTEoptional(actionNode, "motion", "type");
                CHECK_MISSING_ATTRIBUTEoptional(actionNode, "motion", "targetProperty");
                CHECK_MISSING_ATTRIBUTEoptional(actionNode, "motion", "targetValue");

                actionData.type = ActionType::MOTION;
                actionData.motionType = StringToMotionType(actionNode.attribute("type").as_string());
                actionData.targetProperty = actionNode.attribute("targetProperty").as_string();
                actionData.targetValue = actionNode.attribute("targetValue").as_string();
                actionData.ease = actionNode.attribute("ease").as_string();
            }
            else
            {
                continue;
            }

            data.actions.push_back(actionData);
        }

        animations.push_back(data);
    }

    return animations;
}

SlideFile::SlideFile(const SlideMeta& meta, const std::vector<SlideObjectData>& objects, const std::vector<SlideSequenceEventData>& sequence, const std::vector<SlideAnimationData>& animations, const std::vector<std::string>& scriptFiles) : meta(meta), objects(objects), sequence(sequence), animations(animations), scriptFiles(scriptFiles)
{
}
