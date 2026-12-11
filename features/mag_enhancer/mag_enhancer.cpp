#include "mag_enhancer.h"
#include "../globals.h"

float last_angle = 0.f;
bool ball_in_range = false;
bool in_zone = false;
Vec3 root_pos;
CFrame last_rootCF{};
Vec3 last_ballPos{};

void mag_enhancer::render(void* vDrawList)
{
    ImDrawList* DL = reinterpret_cast<ImDrawList*>(vDrawList);

    if (!enabled || !visualize) return;

    Vec2 originScreen;
    CFrame cam = globals::Camera.getCFrame();
    float fov = globals::Camera.getFieldOfView();
    Vec2  vp = globals::Camera.getViewportSize();

    if (!WorldToScreen(root_pos, originScreen, cam, fov, vp, globals::robloxOrigin))
        return;

    ImVec2 origin = { originScreen.x, originScreen.y };

    Vec3 rootUp = { last_rootCF.r01, last_rootCF.r11, last_rootCF.r21 };
    Vec3 rootRight = { last_rootCF.r00, last_rootCF.r10, last_rootCF.r20 };
    Vec3 rootLook = { last_rootCF.r02, last_rootCF.r12, last_rootCF.r22 };

    float lineLen = 3.f;

     
     
     
     
     
     
     

    float angleRad = activation_angle * (PI / 180.f);

     
     
     
     
     
     
     
     
     
     
     
     

    const int segments = 32;

    auto makeRimPt = [&](float elevation, float theta) -> Vec3 {
        float ce = std::cos(elevation), se = std::sin(elevation);
        float ct = std::cos(theta), st = std::sin(theta);
        return {
            root_pos.x + (rootLook.x * ce * ct + rootRight.x * ce * st + rootUp.x * se) * lineLen,
            root_pos.y + (rootLook.y * ce * ct + rootRight.y * ce * st + rootUp.y * se) * lineLen,
            root_pos.z + (rootLook.z * ce * ct + rootRight.z * ce * st + rootUp.z * se) * lineLen,
        };
        };

     
    auto project = [&](Vec3 p, ImVec2& out) -> bool {
        Vec2 s;
        if (!WorldToScreen(p, s, cam, fov, vp, globals::robloxOrigin)) return false;
        out = { s.x, s.y };
        return true;
        };

    ImU32 fillColor = IM_COL32(color[0] * 255.f, color[1] * 255.f, color[2] * 255.f, color[3] * 255.f, color[4] * 255.f);
    ImU32 rimColor = IM_COL32(color[0] * 255.f, color[1] * 255.f, color[2] * 255.f, color[3] * 255.f, color[4] * 255.f);
    ImU32 floorColor = IM_COL32(255, 140, 40, 120);  
    ImU32 centerColor = IM_COL32(255, 200, 50, 220);

     
    std::vector<ImVec2> upperArc, lowerArc;
    bool valid = true;

    for (int i = 0; i <= segments; ++i)
    {
        float t = static_cast<float>(i) / static_cast<float>(segments);
        float theta = -PI / 2.f + t * PI;  

        ImVec2 uPt, lPt;
        if (!project(makeRimPt(angleRad, theta), uPt)) { valid = false; break; }
        if (!project(makeRimPt(0.f, theta), lPt)) { valid = false; break; }

        upperArc.push_back(uPt);
        lowerArc.push_back(lPt);
    }

    if (valid)
    {
         
        for (int i = 0; i < segments; ++i)
        {
             
            DL->AddTriangleFilled(lowerArc[i], lowerArc[i + 1], upperArc[i], fillColor);
            DL->AddTriangleFilled(upperArc[i], lowerArc[i + 1], upperArc[i + 1], fillColor);
        }

         
        for (int i = 0; i < segments; ++i)
            DL->AddLine(upperArc[i], upperArc[i + 1], rimColor, 1.5f);

         
        for (int i = 0; i < segments; ++i)
            DL->AddLine(lowerArc[i], lowerArc[i + 1], floorColor, 1.f);

         
        DL->AddLine(lowerArc.front(), upperArc.front(), rimColor, 1.5f);
        DL->AddLine(lowerArc.back(), upperArc.back(), rimColor, 1.5f);

         
        DL->AddLine(origin, upperArc.front(), fillColor, 1.f);
        DL->AddLine(origin, upperArc.back(), fillColor, 1.f);
        DL->AddLine(origin, lowerArc.front(), IM_COL32(255, 140, 40, 60), 1.f);
        DL->AddLine(origin, lowerArc.back(), IM_COL32(255, 140, 40, 60), 1.f);

         
        const int ribCount = 5;
        for (int i = 0; i <= ribCount; ++i)
        {
            int idx = (i * segments) / ribCount;
            if (idx > segments) idx = segments;
            DL->AddLine(origin, upperArc[idx], IM_COL32(255, 40, 40, 40), 1.f);
        }
    }

     
    Vec3 lookTip3D = {
        root_pos.x + rootLook.x * lineLen,
        root_pos.y + rootLook.y * lineLen,
        root_pos.z + rootLook.z * lineLen
    };
    ImVec2 centerS;
    if (project(lookTip3D, centerS))
        DL->AddLine(origin, centerS, centerColor, 2.f);

    DL->AddCircleFilled(origin, 3.f, IM_COL32(255, 255, 255, 200));

     
    if (!ball_in_range) return;

    Vec2 ballScreen;
    if (!WorldToScreen(last_ballPos, ballScreen, cam, fov, vp, globals::robloxOrigin)) return;

    ImU32  ballColor = in_zone ? IM_COL32(100, 255, 100, 255) : IM_COL32(255, 80, 80, 255);
    ImVec2 ballS = { ballScreen.x, ballScreen.y };

    DL->AddLine(origin, ballS, ballColor, 2.f);
    DL->AddCircleFilled(ballS, 4.f, ballColor);
    DL->AddCircle(ballS, 6.f, IM_COL32(255, 255, 255, 160), 12, 1.2f);
}

void mag_enhancer::setup()
{
    if (should_run)
    {
        return;
    }

    should_run = true;
    thread([&]()
        {
            while (should_run)
            {
                run();
                tt::sleep_for(milliseconds(1));
            }
        }).detach();
}

void mag_enhancer::destroy()
{
    should_run = false;
}

void mag_enhancer::run()
{
    if (!enabled || globals::LocalPlayer.isDead())
    {
        return;
    }

    RBX::BasePart Root = globals::LocalPlayer.getRootPart();
    CFrame rootCF = Root.getCFrame();

    last_rootCF = rootCF;
    root_pos = rootCF.position;

    RBX::Instance Football = GetClosestBallMags(activation_distance);
    if (Football.isNil)
    {
        ball_in_range = false;
        return;
    }

    CFrame cf = Football.as<RBX::BasePart>().getCFrame();


    Vec3 rootPos = rootCF.position;
    Vec3 ballPos = cf.position;

    

    last_ballPos = ballPos;

    Vec3 worldDir = {
        ballPos.x - rootPos.x,
        ballPos.y - rootPos.y,
        ballPos.z - rootPos.z
    };
    worldDir = worldDir.normalized();

    Vec3 rootUp = { rootCF.r01, rootCF.r11, rootCF.r21 };
    Vec3 rootLook = { rootCF.r02, rootCF.r12, rootCF.r22 };

    float lookDot = worldDir.x * rootLook.x + worldDir.y * rootLook.y + worldDir.z * rootLook.z;
    if (lookDot <= 0.f)
    {
        ball_in_range = false;
        return;
    }

    float upDot = worldDir.x * rootUp.x + worldDir.y * rootUp.y + worldDir.z * rootUp.z;
    float Angle = std::atan2(upDot, std::abs(lookDot)) * (180.f / PI);

    ball_in_range = true;
    last_angle = Angle;
    in_zone = Angle >= 0.f && Angle <= activation_angle;

    
    if (!in_zone)
    {
        return;
    }


    auto character = globals::LocalPlayer.getCharacter();

    RBX::BasePart leftArm = character.findFirstChild("Left Arm").as<RBX::BasePart>();
    RBX::BasePart rightArm = character.findFirstChild("Right Arm").as<RBX::BasePart>();

    RBX::BasePart CatchLeft = GetCatchPart(leftArm);
    RBX::BasePart CatchRight = GetCatchPart(rightArm);

    if (CatchLeft.isNil || CatchRight.isNil)
    {
        info("Catch Parts nil");
        return;
    }

    for (int i = 0; i < 3000; i++)
    {
        globals::Memory.write<Vec3>(CatchLeft.getPrimitive() + Offsets::Primitive::position, ballPos);
        globals::Memory.write<Vec3>(CatchRight.getPrimitive() + Offsets::Primitive::position, ballPos);
    }

    leftArm.setSize(Vec3(1, 2, 1));
    rightArm.setSize(Vec3(1, 2, 1));
}