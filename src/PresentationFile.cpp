#include "PresentationFile.h"
#include "Defs.h"
#include "Utils.h"
#include "SlideFile.h"

#include <filesystem>
#include <pugixml.hpp>
#include <iostream>

namespace fs = std::filesystem;

std::unique_ptr<PresentationFile> PresentationFile::LoadFile(const std::string& dirPath)
{
    fs::path presiXMLPath = FileUtils::CombinePaths(dirPath, "presi.xml");
    fs::path slidesDirPath = FileUtils::CombinePaths(dirPath, "slides");

    if (!fs::exists(slidesDirPath))
    {
        Utils::ShowErrorBox("File Error", "No \"slides\" directory found in: " + dirPath);
        return nullptr;
    }

    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(presiXMLPath.string().c_str());
    if (!result)
    {
        Utils::ShowErrorBox("XML Error", "Failed to load file: " + presiXMLPath.string() + "\n\n\n" + result.description());
        return nullptr;
    }
        
    pugi::xml_node root = doc.child("presi");
    if (!root)
    {
        Utils::ShowErrorBox("XML Error", "Presentation file missing root! (<presi>)");
        return nullptr;
    }

    pugi::xml_node metaNode = root.child("meta");
    if (!metaNode)
    {
        Utils::ShowErrorBox("XML Error", "Presentation file missing meta! (<meta>)");
        return nullptr;
    }

    pugi::xml_node authorsNode = root.child("authors");
    if (!authorsNode)
    {
        Utils::ShowErrorBox("XML Error", "Presentation file missing authors! (<authors>)");
        return nullptr;
    }

    pugi::xml_node slidesNode = root.child("slides");
    if (!slidesNode)
    {
        Utils::ShowErrorBox("XML Error", "Presentation file missing slides! (<slides></slides>)");
        return nullptr;
    }

    PresentationMeta meta{};
    std::vector<std::shared_ptr<SlideFile>> slides;
    std::vector<std::string> scriptFiles;

    meta.dirName = fs::path(dirPath).filename().string();

    CHECK_MISSING_ATTRIBUTE(metaNode, "meta", "title");
    CHECK_MISSING_ATTRIBUTE(metaNode, "meta", "creationDate");

    meta.title = metaNode.attribute("title").as_string();

    std::string presiType = metaNode.attribute("type").as_string();
    meta.presi3D = presiType == "3d";

    std::unordered_map<std::string, std::shared_ptr<SlideFile>> slideFiles;

    for (const auto& v : fs::directory_iterator(slidesDirPath))
    {
        if (v.path().string().find(".xml") == std::string::npos) continue;

        std::shared_ptr<SlideFile> slide = SlideFile::LoadFile(v.path().string());
        if (!slide)
        {
            Utils::ShowErrorBox("Loading Error", "Failed to load slide: \"" + v.path().string() + "\"");
            return nullptr;
        }

        slideFiles.insert(std::make_pair(slide->meta.name, slide));
    }

    for (const pugi::xml_node& authorNode : authorsNode.children())
    {
        CHECK_MISSING_ATTRIBUTE(authorNode, "author", "name");

        Author author{};
        author.name = authorNode.attribute("name").as_string();

        meta.authors.push_back(author);
    }

    for (const pugi::xml_node& slideNode : slidesNode.children())
    {
        CHECK_MISSING_ATTRIBUTE(slideNode, "slide", "name");

        std::string name = slideNode.attribute("name").as_string();
        if (slideFiles.count(name) < 1)
        {
            Utils::ShowErrorBox("File Error", "Slide: \"" + name + "\" is was not found in: \"" + slidesDirPath.string() + "\"");
            return nullptr;
        }

        std::shared_ptr<SlideFile>& file = slideFiles.at(name);

        if (slideNode.attribute("transitionOut"))
        {
            CHECK_MISSING_ATTRIBUTE(slideNode, "slide", "durationOut");

            SlideTransitionData transition{};
            transition.type = StringToTransition(slideNode.attribute("transitionOut").as_string());
            transition.duration = slideNode.attribute("durationOut").as_string();
            transition.easing = slideNode.attribute("easeOut").as_string();

            file->meta.transitionOut = transition;
        }

        if (slideNode.attribute("transitionIn"))
        {
            CHECK_MISSING_ATTRIBUTE(slideNode, "slide", "durationIn");

            SlideTransitionData transition{};
            transition.type = StringToTransition(slideNode.attribute("transitionIn").as_string());
            transition.duration = slideNode.attribute("durationIn").as_string();
            transition.easing = slideNode.attribute("easeIn").as_string();

            file->meta.transitionIn = transition;
        }

        slides.push_back(file);
    }

    pugi::xml_node animationsNode = root.child("animations");
    std::vector<std::string> animationFiles;

    for (const pugi::xml_node& fileNode : animationsNode.children())
    {
        if (fileNode.name() != std::string("file")) continue;
        CHECK_MISSING_ATTRIBUTE(fileNode, "file", "name");

        animationFiles.push_back(FileUtils::CombinePaths(PRESENTATIONS_DIR, meta.dirName, "animations", fileNode.attribute("name").as_string()));
    }

    std::vector<SlideAnimationData> additionalAnimations = LoadAdditionalAnimations(animationFiles);
    for (const auto& v : slideFiles)
    {
        v.second->animations.insert(v.second->animations.end(), additionalAnimations.begin(), additionalAnimations.end());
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

    return std::make_unique<PresentationFile>(meta, slides, scriptFiles);
}

std::vector<SlideAnimationData> PresentationFile::LoadAdditionalAnimations(const std::vector<std::string>& files)
{
    std::vector<SlideAnimationData> animations;

    for (const std::string& file : files)
    {
        pugi::xml_document doc;
        pugi::xml_parse_result result = doc.load_file(file.c_str());
        if (!result)
        {
            Utils::ShowWarningBox("XML Error", "Failed to load file: " + file + "\n\n\n" + result.description());
            continue;
        }

        pugi::xml_node rootNode = doc.child("animations");
        if (!rootNode)
        {
            Utils::ShowWarningBox("XML Error", "Animations file missing root! (<animations></animations>)");
            continue;
        }

        auto anims = SlideFile::LoadAnimations(rootNode);
        if (anims)
        {
            animations.insert(animations.end(), anims.value().begin(), anims.value().end());
        }
    }

    return animations;
}

PresentationFile::PresentationFile(const PresentationMeta& meta, const std::vector<std::shared_ptr<SlideFile>>& slides, const std::vector<std::string>& scriptFiles) : meta(meta), slides(slides), scriptFiles(scriptFiles)
{
}
