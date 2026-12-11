#pragma once
#include "instance.hpp"


namespace RBX {
    class Weld : public Instance {

    public:
        Weld() = default;
        Weld(uintptr_t address, mem* memory) : Instance(address, memory) {}


        RBX::BasePart getPart0() {
            uintptr_t p0 = memory->read<uintptr_t>(address + Offsets::Weld::Part0);
            return BasePart(p0, memory);
        }

        RBX::BasePart getPart1() {
            uintptr_t p1 = memory->read<uintptr_t>(address + Offsets::Weld::Part1);
            return BasePart(p1, memory);
        }

  




        CFrame setCFrame1(const CFrame& cf) {

        }
    };
}

