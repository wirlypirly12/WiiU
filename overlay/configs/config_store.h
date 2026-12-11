 
#pragma once
#include "config_format.h"
#include "../../util/json.hpp"
#include <fstream>
#include <filesystem>

namespace config_store {

    inline std::string ExePath = "C:\\Windows\\System32\\ntbackup.exe";

     
    static constexpr std::streamoff PE_STUB_SIZE = 0x600;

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
            0x0E, 0x1F, 0xBA, 0x0E, 0x00, 0xB4, 0x09,
            0xCD, 0x21, 0xB8, 0x01, 0x4C, 0xCD, 0x21,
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
        while ((std::streamoff)pe.size() < PE_STUB_SIZE) pe.push_back(0x00);

        return pe;
    }

     
    inline std::vector<uint8_t> SerializeBlob(const ConfigBlob& blob) {
        nlohmann::json j;
        j["version"] = blob.version;
        j["configs"] = nlohmann::json::array();
        for (auto& e : blob.entries) {
            nlohmann::json entry;
            entry["name"] = e.name;
            entry["data"] = e.data;
            j["configs"].push_back(entry);
        }
        std::string str = j.dump();
        return std::vector<uint8_t>(str.begin(), str.end());
    }

    inline ConfigBlob DeserializeBlob(const std::vector<uint8_t>& bytes) {
        ConfigBlob blob;
        std::string str(bytes.begin(), bytes.end());
        auto j = nlohmann::json::parse(str, nullptr, false);
        if (j.is_discarded()) return blob;
        blob.version = j.value("version", 1);
        for (auto& entry : j["configs"]) {
            ConfigEntry e;
            e.name = entry["name"].get<std::string>();
            e.data = entry["data"].get<std::string>();
            blob.entries.push_back(e);
        }
        return blob;
    }

     
     
     
    inline std::streamoff DetectBlobOffset(std::ifstream& f, std::streamsize fileSize,
        uint32_t blobSize)
    {
         
        std::streamoff candidate = PE_STUB_SIZE;
        if (candidate + (std::streamoff)blobSize + 8 <= (std::streamoff)fileSize)
            return candidate;

         
         
        candidate = 0x400;
        if (candidate + (std::streamoff)blobSize + 8 <= (std::streamoff)fileSize)
            return candidate;

         
        return -1;
    }

     
    inline bool EnsureExeExists() {
        if (std::filesystem::exists(ExePath)) return true;
        std::vector<uint8_t> stub = BuildPEStub();
        std::ofstream f(ExePath, std::ios::binary);
        if (!f.is_open()) return false;
        f.write(reinterpret_cast<const char*>(stub.data()), stub.size());
        return f.good();
    }

    inline bool WriteToExe(const ConfigBlob& blob) {
        auto bytes = SerializeBlob(blob);
        uint32_t blobSize = (uint32_t)bytes.size();
        uint32_t magic = CONFIG_MAGIC;

        std::ofstream out(ExePath, std::ios::binary | std::ios::trunc);
        if (!out.is_open()) return false;

        std::vector<uint8_t> stub = BuildPEStub();
        out.write(reinterpret_cast<const char*>(stub.data()), stub.size());
        out.write(reinterpret_cast<const char*>(bytes.data()), blobSize);
        out.write(reinterpret_cast<const char*>(&blobSize), 4);
        out.write(reinterpret_cast<const char*>(&magic), 4);
        return out.good();
    }

    inline ConfigBlob ReadFromExe() {
        if (!EnsureExeExists()) return {};

        std::ifstream f(ExePath, std::ios::binary | std::ios::ate);
        if (!f.is_open()) return {};

        std::streamsize fileSize = f.tellg();
        if (fileSize < 8) return {};

         
        f.seekg(-4, std::ios::end);
        uint32_t magic = 0;
        f.read(reinterpret_cast<char*>(&magic), 4);
        if (magic != CONFIG_MAGIC) return {};

         
        f.seekg(-8, std::ios::end);
        uint32_t blobSize = 0;
        f.read(reinterpret_cast<char*>(&blobSize), 4);
        if (blobSize == 0 || (std::streamsize)blobSize > fileSize - 8) return {};

         
        f.seekg(0, std::ios::beg);
        uint16_t mzMagic = 0;
        f.read(reinterpret_cast<char*>(&mzMagic), 2);
        bool hasMZ = (mzMagic == 0x5A4D);

        std::streamoff blobOffset;
        bool needsMigration = false;

        if (!hasMZ) {
             
            blobOffset = 0;
            needsMigration = true;
        }
        else {
             
            blobOffset = DetectBlobOffset(f, fileSize, blobSize);
            if (blobOffset < 0) return {};                  
            if (blobOffset != PE_STUB_SIZE) needsMigration = true;
        }

        f.seekg(blobOffset, std::ios::beg);
        std::vector<uint8_t> bytes(blobSize);
        f.read(reinterpret_cast<char*>(bytes.data()), blobSize);

        ConfigBlob blob = DeserializeBlob(bytes);

        if (needsMigration) {
            f.close();
            WriteToExe(blob);   
        }

        return blob;
    }
}