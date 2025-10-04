#include "Presi.h"
#include "Utils.h"

extern Presentation* _presi;

static bool OnKeyPressed(const EventData& e, void* userdata)
{
    const KeyEvent& event = (const KeyEvent&)e;

    _presi->CallGlobalS("G_OnKeyPress", KeyCodeToString(event.code));

    return true;
}

Presentation::Presentation(WINDOW wnd) : wnd(wnd)
{
    curSlideIndex = -1;
    curSlide = nullptr;

    wnd->GetEventManager()->AddListener("keypress", PX_EVENT(KEY_PRESS), OnKeyPressed);
}

Presentation::~Presentation()
{
}

void Presentation::Next()
{
    if (!curSlide)
    {
        NextSlide();
        return;
    }
    
    if (curSlide->IsFinished())
    {
        NextSlide();
        return;
    }

    curSlide->Next();
}

void Presentation::NextSlide()
{
    if (curSlideIndex >= (int)slides.size() - 1) return;
    //if (curSlide && !curSlide->IsTransitionFinished(true)) return;

    curSlideIndex++;
    if (curSlide)
    {
        curSlide->CallGlobal("G_OnSlideHide");
        CallGlobal("G_OnSlideHide");
        curSlide->Hide();

        wnd->GetDefaultCamera()->Remove(curSlide.get());
        wnd->GetDefaultCamera3D()->Remove(curSlide.get());
    }

    curSlide = slides.at(curSlideIndex);
    
    wnd->GetDefaultCamera()->Add(curSlide.get());
    wnd->GetDefaultCamera3D()->Add(curSlide.get());
    
    curSlide->Show();
    curSlide->CallGlobal("G_OnSlideShow");
    CallGlobal("G_OnSlideShow");
}

void Presentation::Update(float delta)
{
    float deltaSeconds = delta / 1000.0f;

    CallGlobalF("G_OnUpdate", deltaSeconds);
    if (curSlide)
    {
        curSlide->CallGlobalF("G_OnUpdate", deltaSeconds);
    }

    if (Keys::RIGHT.justPressed || Keys::D.justPressed || Keys::PAGE_DOWN.justPressed)
    {
        Next();
    }
}

std::shared_ptr<Slide> Presentation::GetCurSlide()
{
    return curSlide;
}

Camera3DAdapter& Presentation::GetCamera3DAdapter()
{
    return camera3DAdapter;
}

void Presentation::SetScriptPropertyGlobal(SequenceEvent& event)
{
    SetScriptProperty(event);
    for (auto& v : slides) v->SetScriptProperty(event);
}

std::optional<std::string> Presentation::GetScriptPropertyGlobal(const std::string& name)
{
    auto local = GetScriptProperty(name);
    if (local) return local;

    for (auto& v : slides)
    {
        auto remote = v->GetScriptProperty(name);
        if (remote) return remote;
    }
    
    return std::optional<std::string>();
}

std::string Presentation::GetPresiPath()
{
    return presiPath;
}

bool Presentation::Build(std::unique_ptr<PresentationFile>& file)
{
    presiPath = FileUtils::CombinePaths(PRESENTATIONS_DIR, file->meta.dirName);

    wnd->SetTitle("Presi: " + file->meta.title);

    if (!LoadScripts(file->scriptFiles, file->meta.dirName))
    {
        Utils::ShowErrorBox("Loading Error", "Failed to load scripts!");
        return false;
    }

    CallGlobal("G_OnLoad");

    if (!PreloadResources(file))
    {
        Utils::ShowErrorBox("Loading Error", "Failed to preload resources!");
        return false;
    }

    for (std::shared_ptr<SlideFile>& slideFile : file->slides)
    {
        std::shared_ptr<Slide> slide = std::make_shared<Slide>();
        if (!slide->Build(file, slideFile))
        {
            Utils::ShowErrorBox("Slide Building Error", "Failed to build slide: \"" + slideFile->meta.name + "\"");
            return false;    
        }

        slides.push_back(slide);
    }

    CallGlobal("G_OnLoadComplete");

    Next();

    return true;
}

bool Presentation::PreloadResources(std::unique_ptr<PresentationFile>& file)
{
    CallGlobal("G_OnResourcePreload");

    for (std::shared_ptr<SlideFile>& slideFile : file->slides)
    {
        for (const SlideObjectData& data : slideFile->objects)
        {
            switch (data.type)
            {
            case SlideObjectType::IMAGE:
            {
                if (!AssetManager::LoadTexture(data.file, FileUtils::CombinePaths(PRESENTATIONS_DIR, file->meta.dirName, data.file)))
                {
                    Utils::ShowErrorBox("Resource Error", "Failed to load image: " + data.file);
                    return false;
                }
                break;
            }
            case SlideObjectType::TEXT:
            {
                if (!AssetManager::LoadFont(data.font + std::to_string(data.textBaseSize), FileUtils::CombinePaths(PRESENTATIONS_DIR, file->meta.dirName, data.font + ".ttf"), FontType::MSDF, data.textBaseSize))
                {
                    Utils::ShowErrorBox("Resource Error", "Failed to load font: " + data.font + ".ttf");
                    return false;
                }
                break;
            }
            case SlideObjectType::MODEL:
            {
                if (!AssetManager::LoadModel(data.file, FileUtils::CombinePaths(PRESENTATIONS_DIR, file->meta.dirName, data.file)))
                {
                    Utils::ShowErrorBox("Resource Error", "Failed to load model: " + data.file);
                    return false;
                }
                break;
            }
            case SlideObjectType::VIDEO: break;
            default:
            {
                Utils::ShowErrorBox("Resource Error", "Can't load resources for object type: Unknown");
                return false;
            }
            }
        }
    }

    return true;
}
