#pragma once
#include "instance.hpp"
#include "player.hpp"

namespace RBX {
    class Players : public Instance {
    public:
        Players() = default;
        Players(uintptr_t address, mem* memory) : Instance(address, memory) {}

        std::vector<Player> getPlayers() {
            std::vector<Player> result;
            for (auto& c : getChildren())
                result.push_back(Player(c.getInstance(), memory));
            return result;
        }

        std::vector<Player> get_players()
        {
            return getPlayers();
        }

        Player getLocalPlayer() {
            uintptr_t addr = memory->read<uintptr_t>(address + Offsets::Player::LocalPlayer);
            return Player(addr, memory);
        }

        Player findPlayer(const std::string& name) {
            for (auto& p : getPlayers())
                if (p.name == name) return p;
            return {};
        }

        Player getCarrier() {
            for (auto& p : getPlayers()) {
                if (p.isDead())
                    continue;

                RBX::Instance character = p.getCharacter();
                if (character.isNil)
                    continue;

                RBX::Instance football = character.findFirstChild("Football");
                if (!football.isNil)
                    return p;
            }
            return {};
        }
    };
}
