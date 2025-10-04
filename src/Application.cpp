#include "Application.h"
#include "PresentationFile.h"
#include "Utils.h"
#include "Config.h"
#include "Presi.h"

#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

WINDOW wnd;
Presentation* _presi;
bool presi3D;

int Application::Run()
{
    if (!Config::Load())
    {
        Utils::ShowErrorBox("Loading Error", "Failed to load config!");
        return -1;
    }

    if (!px::Init())
    {
        Utils::ShowErrorBox("Loading Error", "Failed to initialize pixl!");
        return -1;
    }

    if (!fs::exists(PRESENTATIONS_DIR))
    {
        px::End();
        Utils::ShowErrorBox("File Error", "\"presentations\" directory not found!");
        return -1;
    }

    fs::path dirPath = FileUtils::CombinePaths(PRESENTATIONS_DIR, Config::presentationName);
    if (!fs::exists(dirPath))
    {
        px::End();
        Utils::ShowErrorBox("File Error", "Presentation directory not found: " + Config::presentationName);
        return -1;
    }

    std::unique_ptr<PresentationFile> presiFile = PresentationFile::LoadFile(dirPath.string());
    if (!presiFile)
    {
        px::End();
        return -1;
    }
    
    wnd = CreateWindow("Presi", { 1280, 720 }, true);
    if (presiFile->meta.presi3D) wnd->SetRenderPipeline(wnd->CreateDefault3DPipeline());
    if (Config::vsync) wnd->SetVSync(true);

    Presentation presi(wnd);
    _presi = &presi;
    presi3D = presiFile->meta.presi3D;

    if (!presi.Build(presiFile))
    {
        px::End();
        return -1;
    }
    
    double last = GetTime() * 1000.0f;
	while (!wnd->ShouldClose())
	{
		double now = GetTime() * 1000.0f;
		if (now >= last + 1000.0f / Config::fps || Config::vsync)
		{
			float delta = now - last;
			last = now;

            wnd->UpdateEvents(delta);

            presi.Update(delta);

			wnd->Update(delta);
			wnd->Draw();
		}
	}

    px::End();

    return 0;
}
