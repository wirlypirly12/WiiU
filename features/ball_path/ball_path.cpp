#include "ball_path.h"
#include "../globals.h"


float calcFlightTime(float vy, float gravity) {
     
    if (gravity >= 0) return 0.f;
    return (-2.f * vy) / gravity;

}


void ballpath::setup() {
    if (shouldRun || globals::Workspace.isNil)
        return;

    info("ball path setup");

    globals::Workspace.onChildAdded([&](RBX::Instance inst) {
        if (inst.name != "Football") return;
        std::this_thread::sleep_for(std::chrono::milliseconds(4));
        RBX::BasePart ball = inst.as<RBX::BasePart>();
        Vec3 vel = ball.getVelocity();
        if (vel.length() <= 0.1f) return;

        float flightTime = calcFlightTime(vel.y, -28.f) * 1.2f;
        Vec3 pos = ball.getPosition();

        std::vector<Vec3> pts;
        Vec3 simVel = vel;
        Vec3 simPos = pos;
        for (float t = 0; t < flightTime; t += 0.015f) {
            simVel.y += -28.f * 0.015f;
            simPos.x += simVel.x * 0.015f;
            simPos.y += simVel.y * 0.015f;
            simPos.z += simVel.z * 0.015f;

            if (simPos.y < 5.f)
                break;

            pts.push_back(simPos);
        }

        globals::gameBalls.push_back({ ball, flightTime, std::chrono::steady_clock::now(), pos, vel, pts });
        });

    globals::Workspace.onChildRemoved([&](RBX::Instance inst) {
        if (inst.name != "Football") return;
        globals::gameBalls.erase(std::remove_if(globals::gameBalls.begin(), globals::gameBalls.end(), [&](const BallData& b) {
            return b.ball == inst;
        }), globals::gameBalls.end());
    });

    globals::Workspace.listenForChildren();

    shouldRun = true;
}

void ballpath::destroy() {
    if (!shouldRun)
        return;

    shouldRun = false;
}

void ballpath::run(ImDrawList* dl) {
    if (!enabled)
    {
        return;
    }

    CFrame cam = globals::Camera.getCFrame();
    float fov = globals::Camera.getFieldOfView();
    Vec2 ss = globals::Camera.getViewportSize();

    for (auto& data : globals::gameBalls) {
        auto elapsed = std::chrono::duration<float>(
            std::chrono::steady_clock::now() - data.throwTime).count();
        if (elapsed >= data.flightTime) continue;

        Vec2 prev; bool hasPrev = false;
        for (auto& pt : data.pathPoints) {
            Vec2 screen;
            if (!WorldToScreen(pt, screen, cam, fov, ss, globals::robloxOrigin)) {
                hasPrev = false; continue;
            }
            if (hasPrev) {
                if (outline)
                    dl->AddLine(ImVec2(prev.x, prev.y), ImVec2(screen.x, screen.y),
                        IM_COL32(
                            static_cast<int>(color[0] * 255.0f * 0.4f),
                            static_cast<int>(color[1] * 255.0f * 0.4f),
                            static_cast<int>(color[2] * 255.0f * 0.4f),
                            static_cast<int>(color[3] * 255.0f * 0.7f)
                        ), 3.0f);

                dl->AddLine(
                    ImVec2(prev.x, prev.y),
                    ImVec2(screen.x, screen.y),
                    IM_COL32(
                        static_cast<int>(color[0] * 255.0f),
                        static_cast<int>(color[1] * 255.0f),
                        static_cast<int>(color[2] * 255.0f),
                        static_cast<int>(color[3] * 255.0f)
                    ),
                    2.0f
                );
            }
            prev = screen; hasPrev = true;
        }
    }
}