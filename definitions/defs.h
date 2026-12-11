#pragma once

#include <Windows.h>
#include <winternl.h>
#include <vector>

#include <iostream>
#include <TlHelp32.h>
#include <cmath>
#include <mutex>

#include "../offsets/offsets.hpp"
#include "../ext/imgui.h"
 

#define info(x) std::cout << "[x] " << x << std::endl

struct DrawCommand {
    enum Type {
        Line, Circle, Rect, Text
    };
    Type type;
    ImVec2 p1, p2;
    ImU32 color;
    float thickness;
    float radius;
    std::string text;
};

class DrawQueue {
    std::mutex mtx;
    std::vector<DrawCommand> commands;
public:
    void addLine(ImVec2 a, ImVec2 b, ImU32 color, float thickness = 1.f) {
        std::lock_guard<std::mutex> lock(mtx);
        commands.push_back({ DrawCommand::Line, a, b, color, thickness });
    }

    void addCircle(ImVec2 pos, float radius, ImU32 color, float thickness = 1.0f) {
        std::lock_guard<std::mutex> lock(mtx);
        commands.push_back({ DrawCommand::Circle, pos, {}, color, thickness, radius });
    }

    void addText(ImVec2 pos, ImU32 color, const std::string& text) {
        std::lock_guard<std::mutex> lock(mtx);
        commands.push_back({ DrawCommand::Text, pos, {}, color, 1.0f, 0.0f, text });
    }

    void flush(ImDrawList* dl) {
        std::lock_guard<std::mutex> lock(mtx);
        for (auto& cmd : commands) {
            switch (cmd.type) {
            case DrawCommand::Line:   dl->AddLine(cmd.p1, cmd.p2, cmd.color, cmd.thickness); break;
            case DrawCommand::Circle: dl->AddCircle(cmd.p1, cmd.radius, cmd.color, 0, cmd.thickness); break;
            case DrawCommand::Text:   dl->AddText(cmd.p1, cmd.color, cmd.text.c_str()); break;
            }
        }
        commands.clear();
    }
};

struct Vec3 {
    float x, y, z;

    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}
    Vec3() : x(0), y(0), z(0) {}

    Vec3 operator+(const Vec3& o) const { return { x + o.x, y + o.y, z + o.z }; }
    Vec3 operator-(const Vec3& o) const { return { x - o.x, y - o.y, z - o.z }; }
    Vec3 operator*(float s)        const { return { x * s,   y * s,   z * s }; }
    Vec3 operator/(float s)        const { return { x / s,   y / s,   z / s }; }
    Vec3 operator^(float s) const { return { std::pow(x, s), std::pow(y, s), std::pow(z, s) }; }

    Vec3 operator*(const Vec3& o) const { return { o.x * this->x, o.y * this->y, o.z * this->z };  }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    Vec3& operator-=(const Vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
    Vec3& operator*=(float s) { x *= s;   y *= s;   z *= s;   return *this; }
    Vec3& operator/=(float s) { x /= s;   y /= s;   z /= s;   return *this; }

    bool operator==(const Vec3& o) const { return x == o.x && y == o.y && z == o.z; }
    bool operator!=(const Vec3& o) const { return !(*this == o); }

    float dot(const Vec3& o)   const { return x * o.x + y * o.y + z * o.z; }
    Vec3  cross(const Vec3& o) const {
        return { y * o.z - z * o.y,
                 z * o.x - x * o.z,
                 x * o.y - y * o.x };
    }

    float length()    const { return std::sqrt(x * x + y * y + z * z); }
    float lengthSq()  const { return x * x + y * y + z * z; }
    float distanceSq(const Vec3& o) const { return (*this - o).lengthSq(); }
    float distance(const Vec3& o)   const { return (*this - o).length(); }

    Vec3 normalized() const {
        float len = length();
        return len > 0 ? *this / len : Vec3{};
    }

    Vec3 lerp(const Vec3& o, float t) const { return *this + (o - *this) * t; }

    std::string toString() const {
        return "(" + std::to_string(x) + ", " + std::to_string(y) + ", " + std::to_string(z) + ")";
    }
};

struct UDim2 {
    float XScale;
    int   XOffset;
    float YScale;
    int   YOffset;
};

struct CFrameData {
    union {
        float rotation[9];

        struct {
            float r00, r01, r02;
            float r10, r11, r12;
            float r20, r21, r22;
        };
    };

    Vec3 position;
};

struct Vec2 {
    float x, y;

    inline float length()    const { return std::sqrt(x * x + y * y); }
};


struct CFrame {
    union {
        float rotation[9];

        struct {
            float r00, r01, r02;
            float r10, r11, r12;
            float r20, r21, r22;
        };
    };

    Vec3 position;

    CFrame inverse() const {
        CFrame inv{};

         
        inv.r00 = r00;
        inv.r01 = r10;
        inv.r02 = r20;

        inv.r10 = r01;
        inv.r11 = r11;
        inv.r12 = r21;

        inv.r20 = r02;
        inv.r21 = r12;
        inv.r22 = r22;

         
        inv.position.x = -(inv.r00 * position.x +
            inv.r01 * position.y +
            inv.r02 * position.z);

        inv.position.y = -(inv.r10 * position.x +
            inv.r11 * position.y +
            inv.r12 * position.z);

        inv.position.z = -(inv.r20 * position.x +
            inv.r21 * position.y +
            inv.r22 * position.z);

        return inv;
    }

    CFrame operator*(const CFrame& rhs) const {
        CFrame out{};

         
        out.r00 = r00 * rhs.r00 + r01 * rhs.r10 + r02 * rhs.r20;
        out.r01 = r00 * rhs.r01 + r01 * rhs.r11 + r02 * rhs.r21;
        out.r02 = r00 * rhs.r02 + r01 * rhs.r12 + r02 * rhs.r22;

        out.r10 = r10 * rhs.r00 + r11 * rhs.r10 + r12 * rhs.r20;
        out.r11 = r10 * rhs.r01 + r11 * rhs.r11 + r12 * rhs.r21;
        out.r12 = r10 * rhs.r02 + r11 * rhs.r12 + r12 * rhs.r22;

        out.r20 = r20 * rhs.r00 + r21 * rhs.r10 + r22 * rhs.r20;
        out.r21 = r20 * rhs.r01 + r21 * rhs.r11 + r22 * rhs.r21;
        out.r22 = r20 * rhs.r02 + r21 * rhs.r12 + r22 * rhs.r22;

         
        out.position.x =
            r00 * rhs.position.x +
            r01 * rhs.position.y +
            r02 * rhs.position.z +
            position.x;

        out.position.y =
            r10 * rhs.position.x +
            r11 * rhs.position.y +
            r12 * rhs.position.z +
            position.y;

        out.position.z =
            r20 * rhs.position.x +
            r21 * rhs.position.y +
            r22 * rhs.position.z +
            position.z;

        return out;
    }

    Vec3 operator*(const Vec3& v) const {
        return {
            r00 * v.x + r01 * v.y + r02 * v.z + position.x,
            r10 * v.x + r11 * v.y + r12 * v.z + position.y,
            r20 * v.x + r21 * v.y + r22 * v.z + position.z
        };
    }

    inline std::string toString() const {
        char buf[256];
        std::snprintf(buf, sizeof(buf),
            "CFrame{\n"
            "  [%.4f, %.4f, %.4f]\n"
            "  [%.4f, %.4f, %.4f]\n"
            "  [%.4f, %.4f, %.4f]\n"
            "  pos(%.4f, %.4f, %.4f)\n"
            "}",
            r00, r01, r02,
            r10, r11, r12,
            r20, r21, r22,
            position.x, position.y, position.z
        );
        return std::string(buf);
    }

    static CFrame lookAt(Vec3 from, Vec3 to) {
        Vec3 forward = {
            to.x - from.x,
            to.y - from.y,
            to.z - from.z
        };
        forward = forward.normalized();

         
        Vec3 negForward = { -forward.x, -forward.y, -forward.z };

        Vec3 worldUp = { 0.f, 1.f, 0.f };

         
        if (fabsf(negForward.y) > 0.9999f)
            worldUp = { 0.f, 0.f, negForward.y > 0 ? -1.f : 1.f };

         
        Vec3 right = {
            worldUp.y * negForward.z - worldUp.z * negForward.y,
            worldUp.z * negForward.x - worldUp.x * negForward.z,
            worldUp.x * negForward.y - worldUp.y * negForward.x
        };
        right = right.normalized();

         
        Vec3 up = {
            negForward.y * right.z - negForward.z * right.y,
            negForward.z * right.x - negForward.x * right.z,
            negForward.x * right.y - negForward.y * right.x
        };

        CFrame cf{};
        cf.r00 = right.x;    cf.r01 = up.x;    cf.r02 = negForward.x;
        cf.r10 = right.y;    cf.r11 = up.y;    cf.r12 = negForward.y;
        cf.r20 = right.z;    cf.r21 = up.z;    cf.r22 = negForward.z;
        cf.position = from;
        return cf;
    }
};

inline bool WorldToScreen(
    const Vec3& worldPos,
    Vec2& screenPos,
    const CFrame& camera,
    float fovDegrees,
    Vec2 screenSize,
    POINT rblxOrigin
) {
    Vec3 delta = worldPos - camera.position;

    Vec3 right = {
        camera.r00,
        camera.r10,
        camera.r20
    };

    Vec3 up = {
        camera.r01,
        camera.r11,
        camera.r21
    };

    Vec3 forward = {
        -camera.r02,
        -camera.r12,
        -camera.r22
    };

    float x = delta.dot(right);
    float y = delta.dot(up);
    float z = delta.dot(forward);


    if (z <= 0.01f) {
        return false;
    }

    float aspect = screenSize.x / screenSize.y;

    float fovRad = fovDegrees * 0.01745329251f;
    float tanHalfFov = tanf(fovRad * 0.5f);

    float viewportX =
        (screenSize.x * 0.5f) *
        (1.f + (x / (z * tanHalfFov * aspect)));

    float viewportY =
        (screenSize.y * 0.5f) *
        (1.f - (y / (z * tanHalfFov)));

    if (viewportX < 0.f ||
        viewportX > screenSize.x ||
        viewportY < 0.f ||
        viewportY > screenSize.y)
    {
        return false;
    }

    screenPos.x = viewportX + static_cast<float>(rblxOrigin.x);
    screenPos.y = viewportY + static_cast<float>(rblxOrigin.y);

    return true;
}



typedef NTSTATUS(NTAPI* pNtReadVirtualMemory)(
    HANDLE  ProcessHandle,
    PVOID   BaseAddress,
    PVOID   Buffer,
    SIZE_T  NumberOfBytesToRead,
    PSIZE_T NumberOfBytesRead
);

typedef NTSTATUS(NTAPI* pNtWriteVirtualMemory)(
    _In_ HANDLE ProcessHandle,
    _In_opt_ PVOID BaseAddress,
    _In_reads_bytes_(NumberOfBytesToWrite) PVOID Buffer,
    _In_ SIZE_T NumberOfBytesToWrite,
    _Out_opt_ PSIZE_T NumberOfBytesWritten
);