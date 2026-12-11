#pragma once
#include "instance.hpp"


namespace RBX {
    class Camera : public Instance {

    public:
        Camera() = default;
        Camera(uintptr_t address, mem* memory) : Instance(address, memory) {}

        CFrame getCFrame() {
            return memory->read<CFrame>(address + Offsets::Camera::Rotation);
        }
         
        Vec3 getPosition() {
            return memory->read<Vec3>(address + Offsets::Camera::position);
        }

        float getFieldOfView() {
            float fovRadians = memory->read<float>(address + Offsets::Camera::FieldOfView);
            return fovRadians * (180.f / 3.14159265f);
        }

        Vec2 getViewportSize() {
            return memory->read<Vec2>(address + Offsets::Camera::ViewportSize);
        }
    };
}

