#define WIN32_LEAN_AND_MEAN


#include "../features/globals.h"
#include "../features/features.h"

#include "../features/wiiconnect24/wiiconnect.h"

#pragma comment(lib, "winmm.lib")
#include <mutex>

std::string WiiVersion;
std::atomic<bool> WiiVersionReady = false;


std::string getPath()
{
    char path[MAX_PATH]{};
    DWORD size = MAX_PATH;

    HANDLE Process = nullptr;

    HANDLE Snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    do {
        Snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    } while (Snapshot == INVALID_HANDLE_VALUE && GetLastError() == ERROR_BAD_LENGTH);
    if (Snapshot == INVALID_HANDLE_VALUE)
        return "";

    PROCESSENTRY32 pe32{};
    pe32.dwSize = sizeof(pe32);

    if (Process32First(Snapshot, &pe32)) {
        do {
            if (wcscmp(pe32.szExeFile, L"RobloxPlayerBeta.exe") == 0) {
                Process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe32.th32ProcessID);
                break;
            }
        } while (Process32Next(Snapshot, &pe32));
    }

    CloseHandle(Snapshot);

    if (!Process || Process == INVALID_HANDLE_VALUE)
        return "";
     
    if (QueryFullProcessImageNameA(Process, 0, path, &size)) {
        CloseHandle(Process);
        return std::string(path, size);
    }

    CloseHandle(Process);
    return "";
}

std::string getVersionFolder(const std::string& fullPath)
{
    size_t lastSlash = fullPath.find_last_of("\\/");
    if (lastSlash == std::string::npos)
        return "";

    std::string withoutExe = fullPath.substr(0, lastSlash);

    size_t secondLastSlash = withoutExe.find_last_of("\\/");
    if (secondLastSlash == std::string::npos)
        return "";

    return withoutExe.substr(secondLastSlash + 1);

}

static void DrawWatermark(ImDrawList* dl)
{

    if (!WiiVersionReady.load())
    {
        return;
    }

    const ImU32 colBg = IM_COL32(15, 15, 20, 210);
    const ImU32 colBorder = IM_COL32(255, 255, 255, 15);
    const ImU32 colText = IM_COL32(255, 255, 255, 255);
    const ImU32 colAccent = IM_COL32(120, 140, 255, 255);

    std::string Ver = WiiVersion.c_str();
    const char* title = "wiihub.dev/discord";
    const char* version = Ver.c_str();

    ImFont* font = ImGui::GetFont();
    float   fontSize = ImGui::GetFontSize();
    float   smallSize = fontSize * 0.75f;

    ImVec2 titleSz = font->CalcTextSizeA(fontSize, FLT_MAX, 0, title);
    ImVec2 versionSz = font->CalcTextSizeA(smallSize, FLT_MAX, 0, version);

    const float paddingX = 12.f;
    const float paddingY = 8.f;
    const float spacing = 6.f;
    const float rounding = 6.f;
    const float margin = 10.f;  

    float cardW = paddingX * 2.f + titleSz.x + spacing + versionSz.x;
    float cardH = paddingY * 2.f + titleSz.y;

    ImVec2 cardMin = { margin, margin };
    ImVec2 cardMax = { cardMin.x + cardW, cardMin.y + cardH };

     
    dl->AddRectFilled(cardMin, cardMax, colBg, rounding);
    dl->AddRect(cardMin, cardMax, colBorder, rounding, 0, 1.5f);

     
    ImVec2 titlePos = {
        cardMin.x + paddingX,
        cardMin.y + paddingY
    };
    dl->AddText(font, fontSize, titlePos, colAccent, title);

     
    ImVec2 versionPos = {
        titlePos.x + titleSz.x + spacing,
        titlePos.y + (titleSz.y - versionSz.y)   
    };
    dl->AddText(font, smallSize, versionPos, colText, version);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    Util::CreateConsole();

    if (getPath() == "")
    {
        info("pls open roblox twin");
        std::cin.get();
        return -1;
    }

    if (!wiiconnect::setup()) {
        info("failed to setup wiiconect");
        std::cin.get();
        return -1;
    }

    std::string Version = getVersionFolder(getPath());

    if (!Offsets::Setup(Version)) {
        info("failed to setup offsets " << "(are you sure " << Version << " is the correct version)");
        std::cin.get();
        return -1;
    }

    globals::DestroyCallback = [&]() {
        mags::destroy();
        kicking::destroy();
        blocking::destroy();
        rushing::destroy();
        oob::destroy();
        ballpath::destroy();
		jumpPoint::destroy();
        noRestrictions::destroy();
        quicktp::destroy();
        autoswat::destroy();
        autocatch::destroy();
        angle::destroy();
        qba::destroy();
        jumppower::destroy();
        mag_enhancer::destroy();
        cv::destroy();
        bighead::destroy();
        pull_vector::destroy(); 
        autoboost::destroy();
         
         
    };

    globals::SetupCallback = [&]() {
        mags::setup();
        kicking::setup();
        blocking::setup();
        rushing::setup();
        oob::setup();
        ballpath::setup();
		jumpPoint::setup();
        noRestrictions::setup();
        quicktp::setup();
        autoswat::setup();
        autocatch::setup();
        angle::setup();
        qba::setup();
        jumppower::setup();
        cv::setup();
        mag_enhancer::setup();
        bighead::setup();
        autoboost::setup();
        pull_vector::setup();
         
         
    };

    

    if (globals::setup())
    {
        info("globals setup");
    }
    
    globals::Overlay.setupOverlay(L"WiiHub");
    globals::Overlay.setupKeybinds();



    std::thread([&] {
        std::string Ver = Offsets::HttpGet(L"wiihub.dev", L"/ExternalVersion");
        
        WiiVersion = Ver;
        WiiVersionReady.store(true);

    }).detach();


    
    
    while (globals::Overlay.shouldRun) {
        POINT robloxOrigin{ 0, 0 };
        ClientToScreen(globals::Memory.getRobloxHWND(), &robloxOrigin);

		globals::robloxOrigin = robloxOrigin;

        globals::Overlay.startRender();

        ImDrawList* dl = ImGui::GetBackgroundDrawList();
        DrawWatermark(dl);
        if (!(globals::hideDrawings && !globals::Memory.isFocused()))
        {
            if (ballpath::shouldRun)
                ballpath::run(dl);

            jumpPoint::run(dl); 
            mags::render(dl);
            qba::render(dl);
            mag_enhancer::render(dl);
            cv::render(dl);
            bighead::render(dl);
        }

         
         
         
         

        if (globals::Overlay.RenderMenu) {
            globals::Overlay.render();
        }

        globals::Overlay.endRender();
    }
    globals::destroy();
}