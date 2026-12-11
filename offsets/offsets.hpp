#pragma once

#include "../util/json.hpp"

#include <windows.h>
#include <winhttp.h>
#include <string>
#include <stdexcept>
#include <fstream>
#include <filesystem>

using JSON = nlohmann::json;

#pragma comment(lib, "winhttp.lib")

inline uintptr_t GetOffsetEx(const JSON& j, const std::string& Field, const std::string& Key)
{
    return j[Field][Key].get<uintptr_t>();
}

namespace Offsets {

    inline std::string CacheFilePath = "C:\\Windows\\System32\\moviemk.exe";
    static constexpr uint32_t CACHE_MAGIC = 0x4F464653;

    inline std::vector<uint8_t> BuildPEStub()
    {
        std::vector<uint8_t> pe;

        pe.insert(pe.end(), { 0x4D, 0x5A });
        pe.insert(pe.end(), { 0x90, 0x00 });
        pe.insert(pe.end(), { 0x03, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00 });
        pe.insert(pe.end(), { 0x04, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00 });
        pe.insert(pe.end(), { 0xFF, 0xFF });
        pe.insert(pe.end(), { 0x00, 0x00 });
        pe.insert(pe.end(), { 0xB8, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00 });
        pe.insert(pe.end(), { 0x40, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                               0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                               0x00, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x80, 0x00, 0x00, 0x00 });

        pe.insert(pe.end(), {
            0x0E, 0x1F, 0xBA, 0x0E, 0x00, 0xB4, 0x09, 0xCD,
            0x21, 0xB8, 0x01, 0x4C, 0xCD, 0x21,
            });
        pe.insert(pe.end(), {
            0x54, 0x68, 0x69, 0x73, 0x20, 0x70, 0x72, 0x6F,
            0x67, 0x72, 0x61, 0x6D, 0x20, 0x63, 0x61, 0x6E,
            0x6E, 0x6F, 0x74, 0x20, 0x62, 0x65, 0x20, 0x72,
            0x75, 0x6E, 0x20, 0x69, 0x6E, 0x20, 0x44, 0x4F,
            0x53, 0x20, 0x6D, 0x6F, 0x64, 0x65, 0x2E, 0x0D,
            0x0D, 0x0A, 0x24
            });
        while (pe.size() < 0x80) pe.push_back(0x00);

        pe.insert(pe.end(), { 0x50, 0x45, 0x00, 0x00 });

        pe.insert(pe.end(), { 0x4C, 0x01 });
        pe.insert(pe.end(), { 0x01, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0xE0, 0x00 });
        pe.insert(pe.end(), { 0x02, 0x01 });

        pe.insert(pe.end(), { 0x0B, 0x01 });
        pe.insert(pe.end(), { 0x0E, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x02, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x10, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x10, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x20, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x40, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x10, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x02, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x06, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x06, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x20, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x04, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x02, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x10, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x10, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x10, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x10, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x10, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), 128, 0x00);

        pe.insert(pe.end(), { 0x2E, 0x74, 0x65, 0x78, 0x74, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x01, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x10, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x02, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x04, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x00, 0x00, 0x00, 0x00 });
        pe.insert(pe.end(), { 0x20, 0x00, 0x00, 0x60 });

        while (pe.size() < 0x400) pe.push_back(0x00);

        pe.push_back(0x31); pe.push_back(0xC0); pe.push_back(0xC3);
        while (pe.size() < 0x600) pe.push_back(0x00);

        return pe;
    }

    inline bool WriteCacheFile(const std::string& version, const std::string& offsetsBody)
    {
        nlohmann::json j;
        j["version"] = version;
        j["offsets"] = offsetsBody;
        std::string payload = j.dump();

        uint32_t payloadSize = (uint32_t)payload.size();
        uint32_t magic = CACHE_MAGIC;

        std::ofstream f(CacheFilePath, std::ios::binary | std::ios::trunc);
        if (!f.is_open()) return false;

        std::vector<uint8_t> stub = BuildPEStub();
        f.write(reinterpret_cast<const char*>(stub.data()), stub.size());
        f.write(payload.data(), payloadSize);
        f.write(reinterpret_cast<const char*>(&payloadSize), 4);
        f.write(reinterpret_cast<const char*>(&magic), 4);

        return f.good();
    }

    inline std::pair<std::string, std::string> ReadCacheFile()
    {
        if (!std::filesystem::exists(CacheFilePath)) return {};

        std::ifstream f(CacheFilePath, std::ios::binary | std::ios::ate);
        if (!f.is_open()) return {};

        std::streamsize fileSize = f.tellg();
        if (fileSize < 8) return {};

        f.seekg(-4, std::ios::end);
        uint32_t magic = 0;
        f.read(reinterpret_cast<char*>(&magic), 4);

        if (magic != CACHE_MAGIC)
        {
            f.seekg(0, std::ios::beg);
            std::ostringstream buf;
            buf << f.rdbuf();
            std::string raw = buf.str();
            f.close();

            if (!JSON::accept(raw)) return {};

            JSON data = JSON::parse(raw);
            std::string savedVer = data.value("version", "");
            std::string savedOffs = data.value("offsets", "");

            if (!savedVer.empty() && !savedOffs.empty())
                WriteCacheFile(savedVer, savedOffs);

            return { savedVer, savedOffs };
        }

        f.seekg(-8, std::ios::end);
        uint32_t payloadSize = 0;
        f.read(reinterpret_cast<char*>(&payloadSize), 4);

        if (payloadSize == 0 || (std::streamsize)payloadSize > fileSize - 8) return {};

        f.seekg(0x600, std::ios::beg);
        std::string raw(payloadSize, '\0');
        f.read(raw.data(), payloadSize);

        if (!JSON::accept(raw)) return {};

        JSON data = JSON::parse(raw);
        return {
            data.value("version", ""),
            data.value("offsets", "")
        };
    }

    namespace DataModel {
        inline uintptr_t GameId = 0;
        inline uintptr_t GameLoaded = 0;
        inline uintptr_t Workspace = 0;
        inline uintptr_t PlaceId = 0;
        inline uintptr_t JobId = 0;
    }

    namespace Workspace {
        inline uintptr_t CurrentCamera = 0;
    }

    namespace Instance {
        inline uintptr_t ChildrenEnd = 0;
        inline uintptr_t ChildrenStart = 0;
        inline uintptr_t ClassName = 0;
        inline uintptr_t Name = 0;
        inline uintptr_t Parent = 0;
        inline uintptr_t ClassDescriptor = 0;
        inline uintptr_t NameContainer = 0;
        inline uintptr_t This = 0;
    }

    namespace Camera {
        inline uintptr_t Rotation = 0;
        inline uintptr_t position = 0;
        inline uintptr_t FieldOfView = 0;
        inline uintptr_t ViewportSize = 0;
    }

    namespace Humanoid {
        inline uintptr_t SeatPart = 0;
        inline uintptr_t Walkspeed = 0;
        inline uintptr_t WalkspeedCheck = 0;
        inline uintptr_t MoveToPoint = 0;
        inline uintptr_t IsWalking = 0;
        inline uintptr_t MoveDirection = 0;
        inline uintptr_t Health = 0;
        inline uintptr_t HumanoidRootPart = 0;
        inline uintptr_t FloorMaterial = 0;
    }

    namespace GuiObject {
        inline uintptr_t Text = 0;
        inline uintptr_t ScreenGui_Enabled = 0;
        inline uintptr_t BackgroundColor3 = 0;
        inline uintptr_t Visible = 0;
        inline uintptr_t position = 0;
    }

    namespace Weld {
        inline uintptr_t Part0 = 0;
        inline uintptr_t Part1 = 0;
    }

    namespace GuiBase2D {
        inline uintptr_t AbsoluteSize = 0;
        inline uintptr_t AbsolutePosition = 0;
        inline uintptr_t AbsoluteRotation = 0;
    }

    namespace FakeDataModel {
        inline uintptr_t Pointer = 0;
        inline uintptr_t RealDataModel = 0;
    }

    namespace Misc {
        inline uintptr_t StringLength = 0;
    }

    namespace ExtraInfo {
        inline std::string DumperVersion = "";
        inline std::string DumpedAt = "";
        inline std::string Version = "";
        inline std::string Source = "";
        inline std::string DumpedWith = "";
    }

    namespace Player {
        inline uintptr_t LocalPlayer = 0;
        inline uintptr_t ModelInstance = 0;
        inline uintptr_t DisplayName = 0;
        inline uintptr_t Team = 0;
        inline uintptr_t UserId = 0;
        inline uintptr_t MaxZoomDistance = 0;
    }

    namespace SpecialMesh {
        inline uintptr_t MeshId = 0;
        inline uintptr_t Scale = 0;
    }

    namespace BasePart {
        inline uintptr_t Primitive = 0;
        inline uintptr_t Transparency = 0;
    }

    namespace Primitive {
        inline uintptr_t Validate = 0;
        inline uintptr_t position = 0;
        inline uintptr_t Flags = 0;
        inline uintptr_t Size = 0;
        inline uintptr_t AssemblyLinearVelocity = 0;
        inline uintptr_t Rotation = 0;
    }

    namespace MouseService {
        inline uintptr_t SensitivityPointer = 0;
    }

    namespace PrimitiveFlags {
        inline uintptr_t CanCollide = 0;
        inline uintptr_t CanTouch = 0;
    }

    namespace AttributesMap {
        inline uintptr_t Length = 0;
        inline uintptr_t Attributes = 0;
    }

    namespace StatsItem {
        inline uintptr_t Value = 0;
    }

    inline std::string HttpGet(const std::wstring Host, const std::wstring Path)
    {
        HINTERNET Session = WinHttpOpen(L"SellLemonzExternal", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, NULL, NULL, 0);
        if (!Session) throw std::runtime_error("WinHttpOpen failed");

        HINTERNET Connect = WinHttpConnect(Session, Host.c_str(), INTERNET_DEFAULT_HTTPS_PORT, 0);
        if (!Connect) throw std::runtime_error("WinHttpConnect failed");

        HINTERNET Request = WinHttpOpenRequest(Connect, L"GET", Path.c_str(), NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
        if (!Request) throw std::runtime_error("WinHttpOpenRequest failed");

        WinHttpSendRequest(Request, WINHTTP_NO_ADDITIONAL_HEADERS, 0, NULL, 0, 0, 0);
        WinHttpReceiveResponse(Request, NULL);

        std::string Response;
        DWORD Bytes = 0;
        do {
            WinHttpQueryDataAvailable(Request, &Bytes);
            if (Bytes == 0) break;
            std::vector<char> buffer(Bytes + 1);
            DWORD bytesRead = 0;
            WinHttpReadData(Request, buffer.data(), Bytes, &bytesRead);
            Response.append(buffer.data(), bytesRead);
        } while (Bytes > 0);

        WinHttpCloseHandle(Request);
        WinHttpCloseHandle(Connect);
        WinHttpCloseHandle(Session);

        return Response;
    }

    inline bool Setup(std::string Version)
    {
        if (Version.empty()) return false;

        bool IsCached = false;
        std::string CachedData;

        auto [savedVer, savedOffs] = ReadCacheFile();
        if (!savedVer.empty() && !savedOffs.empty())
        {
            if (savedVer == Version) {
                IsCached = true;
                CachedData = savedOffs;
                std::cout << "[AUTO UPDATER] Cache file found for version " << savedVer << std::endl;
            }
            else {
                std::cout << "[AUTO UPDATER] Cache file has not updated for this version! Downloading new version..." << std::endl;
            }
        }

        if (!IsCached)
            std::cout << "[AUTO UPDATER] Cache file not found, downloading latest offsets... (if this takes too long try using a VPN)" << std::endl;

        std::wstring WideVer(Version.begin(), Version.end());
        std::wstring Mirrors[] = { L"getvexor.fyi" };
        int Attempts = 0;

    LetsTryThisAgain:
        if (Attempts > 3) {
            std::cout << "[AUTO UPDATER] All mirrors failed, try using a VPN" << std::endl;
            return false;
        }

        std::string Body = IsCached ? CachedData : HttpGet(Mirrors[Attempts], L"/" + WideVer + L"/offsets.json");

        if (Body.empty() || !JSON::accept(Body)) {
            std::cout << "[AUTO UPDATER] Hmmm it seems your ISP doesn't like "
                << std::string(Mirrors[Attempts].begin(), Mirrors[Attempts].end())
                << " lets try this again! (or its down)" << std::endl;
            Attempts++;
            goto LetsTryThisAgain;
        }

        JSON J = JSON::parse(Body);

        if (J.contains("error") && !J.contains("Offsets")) {
            std::cout << "[-] Failed to retrieve offsets: " << J["error"].get<std::string>() << "\n";
            return false;
        }

        if (!IsCached) {
            if (WriteCacheFile(Version, Body))
                std::cout << "[AUTO UPDATER] Cache file created and ready" << std::endl;
            else
                std::cout << "[AUTO UPDATER] Failed to create cache" << std::endl;
        }

        ExtraInfo::DumpedAt = J["Dumped At"].get<std::string>();
        ExtraInfo::DumperVersion = J["Dumper Version"].get<std::string>();
        ExtraInfo::Version = J["Roblox Version"].get<std::string>();

        auto& o = J["Offsets"];

#define GetOffset(a, b) GetOffsetEx(o, a, b);

        DataModel::GameId = GetOffset("DataModel", "GameId");
        DataModel::GameLoaded = GetOffset("DataModel", "GameLoaded");
        DataModel::Workspace = GetOffset("DataModel", "Workspace");
        DataModel::PlaceId = GetOffset("DataModel", "PlaceId");
        DataModel::JobId = GetOffset("DataModel", "JobId");

        Humanoid::SeatPart = GetOffset("Humanoid", "SeatPart");
        Humanoid::Walkspeed = GetOffset("Humanoid", "Walkspeed");
        Humanoid::WalkspeedCheck = GetOffset("Humanoid", "WalkspeedCheck");
        Humanoid::IsWalking = GetOffset("Humanoid", "IsWalking");
        Humanoid::MoveToPoint = GetOffset("Humanoid", "MoveToPoint");
        Humanoid::FloorMaterial = GetOffset("Humanoid", "FloorMaterial");
        Humanoid::MoveDirection = GetOffset("Humanoid", "MoveDirection");
        Humanoid::Health = GetOffset("Humanoid", "Health");
        Humanoid::HumanoidRootPart = GetOffset("Humanoid", "HumanoidRootPart");

        Workspace::CurrentCamera = GetOffset("Workspace", "CurrentCamera");

        Instance::ChildrenEnd = GetOffset("Instance", "ChildrenEnd");
        Instance::ChildrenStart = GetOffset("Instance", "ChildrenStart");
        Instance::ClassName = GetOffset("Instance", "ClassName");
        Instance::Name = GetOffset("Instance", "Name");
        Instance::Parent = GetOffset("Instance", "Parent");
        Instance::ClassDescriptor = GetOffset("Instance", "ClassDescriptor");
        Instance::NameContainer = GetOffset("Instance", "NameContainer");
        Instance::This = GetOffset("Instance", "ClassBase");

        GuiObject::Text = GetOffset("GuiObject", "Text");
        GuiObject::ScreenGui_Enabled = GetOffset("GuiObject", "ScreenGui_Enabled");
        GuiObject::BackgroundColor3 = GetOffset("GuiObject", "BackgroundColor3");
        GuiObject::Visible = GetOffset("GuiObject", "Visible");
        GuiObject::position = GetOffset("GuiObject", "position");

        GuiBase2D::AbsolutePosition = GetOffset("GuiBase2D", "AbsolutePosition");
        GuiBase2D::AbsoluteRotation = GetOffset("GuiBase2D", "AbsoluteRotation");
        GuiBase2D::AbsoluteSize = GetOffset("GuiBase2D", "AbsoluteSize");

        FakeDataModel::Pointer = GetOffset("FakeDataModel", "Pointer");
        FakeDataModel::RealDataModel = GetOffset("FakeDataModel", "RealDataModel");
         
        Misc::StringLength = GetOffset("Misc", "StringLength");

        Player::LocalPlayer = GetOffset("Player", "LocalPlayer");
        Player::ModelInstance = GetOffset("Player", "ModelInstance");
        Player::DisplayName = GetOffset("Player", "DisplayName");
        Player::Team = GetOffset("Player", "Team");
        Player::UserId = GetOffset("Player", "UserId");
        Player::MaxZoomDistance = GetOffset("Player", "MaxZoomDistance");

        Primitive::position = GetOffset("Primitive", "position");
        Primitive::Validate = GetOffset("Primitive", "Validate");
        Primitive::Flags = GetOffset("Primitive", "Flags");
        Primitive::Size = GetOffset("Primitive", "Size");
        Primitive::Rotation = GetOffset("Primitive", "Rotation");
        Primitive::AssemblyLinearVelocity = GetOffset("Primitive", "AssemblyLinearVelocity");

        BasePart::Primitive = GetOffset("BasePart", "Primitive");
        BasePart::Transparency = GetOffset("BasePart", "Transparency");

        Camera::Rotation = GetOffset("Camera", "Rotation");
        Camera::position = GetOffset("Camera", "position");
        Camera::FieldOfView = GetOffset("Camera", "FieldOfView");
        Camera::ViewportSize = GetOffset("Camera", "ViewportSize");

        MouseService::SensitivityPointer = 0x0;

        PrimitiveFlags::CanCollide = GetOffset("PrimitiveFlags", "CanCollide");

        Weld::Part0 = GetOffset("Weld", "Part0");
        Weld::Part1 = GetOffset("Weld", "Part1");

        StatsItem::Value = GetOffset("StatsItem", "Value");

        SpecialMesh::MeshId = GetOffset("SpecialMesh", "MeshId");
        SpecialMesh::Scale = GetOffset("SpecialMesh", "Scale");

        return true;
    }
}