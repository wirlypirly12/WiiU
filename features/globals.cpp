#include "../mem/mem.h"

#include "../engine/basepart.hpp"
#include "../engine/players.hpp"

#include "globals.h"

static std::atomic<uint64_t> teleportGeneration = 0;

static constexpr int JOB_ID_LENGTH = 36;
static constexpr int JOB_ID_BUFFER = 128;

static bool validJobId(const std::string& s) {

    if (s.length() != JOB_ID_LENGTH)
        return false;

    for (size_t i = 0; i < s.size(); ++i) {

        switch (i) {

        case 8:
        case 13:
        case 18:
        case 23:

            if (s[i] != '-')
                return false;

            break;

        default:

            if (!std::isxdigit(
                static_cast<unsigned char>(s[i]))
                ) {
                return false;
            }

            break;
        }
    }

    return true;
}

static std::string getJobId() {

    auto& memory = globals::Memory;

    uintptr_t base =
        memory.getModuleAddress(
            L"RobloxPlayerBeta.exe"
        );

    if (!base)
        return "";

    uintptr_t fakeDataModel =
        memory.read<uintptr_t>(
            base + Offsets::FakeDataModel::Pointer
        );

    if (!fakeDataModel)
        return "";

    uintptr_t dataModel =
        memory.read<uintptr_t>(
            fakeDataModel +
            Offsets::FakeDataModel::RealDataModel
        );

    if (!dataModel)
        return "";

    uintptr_t jobIdPtr =
        memory.read<uintptr_t>(
            dataModel + Offsets::DataModel::JobId
        );

    if (!jobIdPtr)
        return "";

    std::string result;
    result.reserve(JOB_ID_LENGTH);

    for (int i = 0; i < JOB_ID_BUFFER; ++i) {

        char c =
            memory.read<char>(jobIdPtr + i);

        if (c == '\0')
            break;

        result.push_back(c);
    }

    return result;
}

static void teleportHandler(uint64_t generation) {

    std::string lastJobId =
        getJobId();

    while (generation == teleportGeneration) {

        std::string currentJobId =
            getJobId();

        if (currentJobId.empty()) {
            lastJobId = "";
            if (globals::destroy())
                info("roblox home page detected");
            std::this_thread::sleep_for(
                std::chrono::seconds(1)
            );
            continue;
        }

        if (!validJobId(currentJobId)) {

            std::this_thread::sleep_for(
                std::chrono::seconds(1)
            );
            info("invalid job");
            continue;
        }

        if (currentJobId != lastJobId) {

            info(
                "job id changed -> "
                << currentJobId
            );

            
            globals::destroy();

            Sleep(5000);

            globals::setup();

            return;
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(35)
        );
    }
}

bool globals::destroy() {

    if (!isSetup)
        return false;

    isSetup = false;

    if (globals::DestroyCallback)
        globals::DestroyCallback();

    DataModel = {};
    Workspace = {};
    Players = {};
    LocalPlayer = {};
    Camera = {};
    globals::gameBalls.clear();

    return true;
}

bool globals::setup() {
    if (isSetup)
        return false;

    if (!Memory.initialized()) {
        return false;
    }

    uintptr_t base =
        Memory.getModuleAddress(
            L"RobloxPlayerBeta.exe"
        );

    if (!base)
        return false;

    if (getJobId().empty()) {
        info("roblox home page dtc (if you are NOT in the roblox home page and see this message there is something wrong with the offsets, glooks)");
        uint64_t generation =
            ++teleportGeneration;

        std::thread(
            [generation]() {
                teleportHandler(generation);
            }
        ).detach();
        return false;
    }

    uintptr_t fakeDataModel =
        Memory.read<uintptr_t>(
            base + Offsets::FakeDataModel::Pointer
        );

    if (!fakeDataModel)
        return false;

    uintptr_t dataModel =
        Memory.read<uintptr_t>(
            fakeDataModel +
            Offsets::FakeDataModel::RealDataModel
        );

    if (!dataModel)
        return false;

    info("j*b: " << getJobId());

    uintptr_t workspaceRaw =
        Memory.read<uintptr_t>(
            dataModel +
            Offsets::DataModel::Workspace
        );

    if (!workspaceRaw)
        return false;

    RBX::Instance dm(dataModel, &Memory);

    globals::DataModel =
        dm.as<RBX::DataModel>();

    globals::Workspace =
        RBX::Instance(workspaceRaw, &Memory);

     
     
     
     
     
     
     
     
     



     
     

     
     
     
     
     
     


     
     
     
     
     
     
     
     
     

     
     
     
     
     

    globals::Players = RBX::Players(dm.findFirstChildOfClass("Players").getInstance(), &Memory);
    
    if (Players.isNil)
    {
        std::cout << "[globals] if you see this message YOU are responsible for wirlypirly12's suicide, gl";
        return false;
    }

    globals::LocalPlayer =
        globals::Players.getLocalPlayer();


    std::cout << "[globals] lp: " << "REDACTED" << std::endl;

    std::cout << "[globals] plrs: " << Players.name << std::endl;
    uintptr_t cameraRaw = Memory.read<uintptr_t>(workspaceRaw + Offsets::Workspace::CurrentCamera);
    globals::Camera = 
        RBX::Camera(cameraRaw, &Memory);

    uint64_t generation =
        ++teleportGeneration;

    std::thread(
        [generation]() {
            teleportHandler(generation);
        }
    ).detach();

    isSetup = true;

    globals::IsPractice = DataModel.getPlaceId() == 81310542478972;

    info("place: " << DataModel.getPlaceId());

    string what = IsPractice ? "yes" : "no";
    info("is practice: " << what);

    if (globals::SetupCallback)
        globals::SetupCallback();


    Memory.workspace = (void*)&Workspace;
    return true;
}