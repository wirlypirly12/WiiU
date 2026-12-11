#pragma once
#include "instance.hpp"

namespace RBX {
    class BasePart : public Instance {
    public:
        BasePart() = default;
        BasePart(uintptr_t address, mem* memory) : Instance(address, memory) {}

        uintptr_t getPrimitive() const {
            return memory->read<uintptr_t>(address + Offsets::BasePart::Primitive);
        }

        uintptr_t get_primitive() const
        {
            return getPrimitive();
        }
        bool canCollide() {
            uintptr_t flags_ptr = getPrimitive() + Offsets::Primitive::Flags;
            BYTE flags = memory->read<BYTE>(flags_ptr);
            return (flags & Offsets::PrimitiveFlags::CanCollide) != 0;
        }

        bool canTouch() {
            uintptr_t flags_ptr = getPrimitive() + Offsets::Primitive::Flags;
            BYTE flags = memory->read<BYTE>(flags_ptr);
            return (flags & Offsets::PrimitiveFlags::CanTouch) != 0;
        }

        void setCanTouch(bool state) {
            uintptr_t flags_ptr = getPrimitive() + Offsets::Primitive::Flags;
            BYTE flags = memory->read<BYTE>(flags_ptr);
            if (state) {
                flags |= Offsets::PrimitiveFlags::CanTouch;
            }
            else {
                flags &= ~Offsets::PrimitiveFlags::CanTouch;
            }
            memory->write<BYTE>(flags_ptr, flags);
        }

        void setCanCollide(bool state) {
            uintptr_t flags_ptr = getPrimitive() + Offsets::Primitive::Flags;

            BYTE flags = memory->read<BYTE>(flags_ptr);
            if (state) {
                flags |= Offsets::PrimitiveFlags::CanCollide;
            }
            else {
                flags &= ~Offsets::PrimitiveFlags::CanCollide;
            }
            memory->write<BYTE>(flags_ptr, flags);
        }

        void setSize(Vec3 size) {
            uintptr_t primitive = memory->read<uintptr_t>(getInstance() + Offsets::BasePart::Primitive);
            memory->write<Vec3>(primitive + Offsets::Primitive::Size, size);
        }

        Vec3 getSize() const {
            return memory->read<Vec3>(getPrimitive() + Offsets::Primitive::Size);
        }

        Vec3 getPosition() const {
            return memory->read<Vec3>(getPrimitive() + Offsets::Primitive::position);
        }

        Vec3 get_position() const
        {
            return getPosition();
        }

        CFrame getCFrame() const {
            return memory->read<CFrame>(getPrimitive() + Offsets::Primitive::Rotation);
        }

        void writeCFrame(CFrame& cf) {
            memory->write<CFrame>(getPrimitive() + Offsets::Primitive::Rotation, cf);
        }

        void writePos(Vec3& pos) {
            memory->write<Vec3>(getPrimitive() + Offsets::Primitive::position, pos);
        }

        Vec3 getVelocity() const {
            return memory->read<Vec3>(getPrimitive() + Offsets::Primitive::AssemblyLinearVelocity);
        }
        Vec3 get_velocity() const {
            return getVelocity();
        }
    };
}

