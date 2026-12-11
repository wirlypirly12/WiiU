#pragma once
#include "instance.hpp"

namespace RBX {
    class DataModel : public Instance {

    public:
        DataModel() = default;
        DataModel(uintptr_t address, mem* memory) : Instance(address, memory) {}

        std::string getJobId() {
            uintptr_t start = memory->read<uintptr_t>(address + Offsets::DataModel::JobId);
            std::string result;

            for (int i = 0; i < 128; i++) {
                char c = memory->read<char>(start + i);
                if (c == '\0')
                    break;
                result.push_back(c);
            }

            return result;
        }

        int64_t getGameId() {
            return memory->read<int64_t>(address + Offsets::DataModel::GameId);
        }

        int64_t getPlaceId()
        {
            return memory->read<int64_t>(address + Offsets::DataModel::PlaceId);
        }

        double getPing() {
            double ping = 0;

            RBX::Instance stats = findFirstChildOfClass("Stats");
            if (stats.isNil) {
                info("no stats");
                return ping;
            }
            RBX::Instance statsItem = stats.findFirstChild("Network");
            if (statsItem.isNil) {
                info("stasItem is nil");
                return ping;
            }
            RBX::Instance serverStatsItem = statsItem.findFirstChild("ServerStatsItem");
            if (serverStatsItem.isNil) {
                info("serverStatsItem is nil");
                return ping;
            }

            RBX::Instance dataPing = serverStatsItem.findFirstChild("Data Ping");
            if (dataPing.isNil) {
                info("dataPing is nil");
                return ping;
            }

            ping = memory->read<double>(dataPing + Offsets::StatsItem::Value);
            return ping;
        }
    };
}

