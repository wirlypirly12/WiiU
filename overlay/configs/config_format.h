 
#pragma once
#include <string>
#include <vector>
#include <cstdint>

#define CONFIG_MAGIC 0xDEADBEEF
#define CONFIG_VERSION 1

struct ConfigEntry {
    std::string name;
    std::string data;  
};

 
 
 
struct ConfigBlob {
    uint32_t version = CONFIG_VERSION;
    std::vector<ConfigEntry> entries;
};