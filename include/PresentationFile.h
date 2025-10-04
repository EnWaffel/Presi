#pragma once

#include "Enums.h"
#include "SlideFile.h"

#include <memory>
#include <string>
#include <vector>

struct Author
{
    std::string name;
};

struct PresentationMeta
{
    std::string dirName;
    std::string title;
    std::vector<Author> authors;
    bool presi3D;
};

class PresentationFile
{
public:
    PresentationMeta meta;
    std::vector<std::shared_ptr<SlideFile>> slides;
    std::vector<std::string> scriptFiles;
public:
    PresentationFile(const PresentationMeta& meta, const std::vector<std::shared_ptr<SlideFile>>& slides, const std::vector<std::string>& scriptFiles);
public:
    static std::unique_ptr<PresentationFile> LoadFile(const std::string& dirPath);
    static std::vector<SlideAnimationData> LoadAdditionalAnimations(const std::vector<std::string>& files);
};