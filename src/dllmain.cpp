// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"

class MyModule : public IModule
{
public:
    bool ShowWindow = true;
    std::string Greeting = "Hello from C++!";
    int32_t CountdownSeconds = 3;

    int32_t SecondsRunning = 0;
    std::string Status = "Idle";
    TwinkieX::Awaitable Countdown;

    MyModule(TwinkTrackmania& TrackmaniaMgr, ILoggert& Loggert) : IModule(TrackmaniaMgr, Loggert, "MyModule", "My module")
    {
        TwinkieX::Settings::Add(*this, ShowWindow, "Show window", { .Description = "F7 toggles this too" });
        TwinkieX::Settings::Add(*this, Greeting, "Greeting");
        TwinkieX::Settings::Add(*this, CountdownSeconds, "Countdown seconds", { .Min = 1, .Max = 10 });
    }

    virtual ~MyModule() {}

    virtual void Main() override
    {
        TwinkieX::Print("My module started");

        while (true)
        {
            TwinkieX::Sleep(1000);
            SecondsRunning++;
        }
    }

    void StartCountdown()
    {
        Countdown = TwinkieX::StartNew([this]
        {
            for (int32_t Left = CountdownSeconds; Left > 0; Left--)
            {
                Status = std::to_string(Left) + "...";
                TwinkieX::Sleep(1000);
            }
            Status = "Done";
            ShowNotification("My module", Greeting);
        });
    }

    virtual InputBlocking OnKeyPress(bool Down, int Key) override
    {
        if (not Down or Key != VK_F7) return InputBlocking::DoNothing;
        ShowWindow = not ShowWindow;
        return InputBlocking::Block;
    }

    virtual void Render() override
    {
        if (not ShowWindow) return;

        ImGui::Begin("Hi!", &ShowWindow);

        ImGui::Text("\\$f00Funk\\$0f0y\\$f00.");
        ImGui::Text("Running for %d seconds", SecondsRunning);

        ImGui::BeginDisabled(TwinkieX::IsRunning(Countdown));
        if (ImGui::Button("Start a countdown")) StartCountdown();
        ImGui::EndDisabled();
        ImGui::SameLine();
        ImGui::TextUnformatted(Status.c_str());

        if (ImGui::Button("Show a notification")) ShowNotification("My module", Greeting);
        if (ImGui::Button("Open my settings")) TwinkieX::Settings::OpenSettings(*this);

        ImGui::End();
    }
};

IModule* MyModuleFactory(TwinkTrackmania* TrackmaniaMgr, ILoggert* Loggert)
{
    return static_cast<IModule*>(new MyModule(*TrackmaniaMgr, *Loggert));
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        AddModuleToQueue(MyModuleFactory);
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

