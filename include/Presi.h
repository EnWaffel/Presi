#pragma once

#include "Defs.h"
#include "PresentationFile.h"
#include "Slide.h"
#include "ScriptManager.h"
#include "Camera3DAdapter.h"

#include <vector>
#include <memory>
#include <optional>

class Presentation : public ScriptManager
{
private:
    WINDOW wnd;
    std::vector<std::shared_ptr<Slide>> slides;
    int curSlideIndex;
    std::shared_ptr<Slide> curSlide;
    std::vector<LuaScript*> scripts;
    Camera3DAdapter camera3DAdapter;
    std::string presiPath;
public:
    Presentation(WINDOW wnd);
    ~Presentation() override;

    void Next();
    void NextSlide();
    void Update(float delta);
    std::shared_ptr<Slide> GetCurSlide();
    Camera3DAdapter& GetCamera3DAdapter();
    void SetScriptPropertyGlobal(SequenceEvent& event);
    std::optional<std::string> GetScriptPropertyGlobal(const std::string& name);
    std::string GetPresiPath();

    bool Build(std::unique_ptr<PresentationFile>& file);
private:
    bool PreloadResources(std::unique_ptr<PresentationFile>& file);
};