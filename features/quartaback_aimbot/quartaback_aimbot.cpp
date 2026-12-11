#include "quartaback_aimbot.h"
#include "../globals.h"
#include <vector>
#include <algorithm>
#include <numeric>

static constexpr float GRAVITY = 28.f;             
static const Vec3 kGravity = { 0.f, -GRAVITY, 0.f };
RBX::Instance CurrentTarget;
static float  s_angle = 45.f;
static int    s_power = 65;
static Vec3   s_direction = { 0.f, 1.f, 0.f };
static Vec3   s_pos;
static Vec3  s_spawnPos = {};
static Vec3  s_velVec = {};
static float s_airtime = 0.f;
static bool  s_hasThrow = false;

static std::string s_throwType = "Dime";

static Vec3 BallPosAtTime(Vec3 initPos, Vec3 initVel, float t)
{
    return {
        initPos.x + initVel.x * t + 0.5f * kGravity.x * t * t,
        initPos.y + initVel.y * t + 0.5f * kGravity.y * t * t,
        initPos.z + initVel.z * t + 0.5f * kGravity.z * t * t,
    };
}

static std::pair<float, float> CalcAngle(float distance, float heightDiff, float v0)
{
     
    float p1 = v0 * v0 * v0 * v0
        - GRAVITY * (GRAVITY * distance * distance + 2.f * heightDiff * v0 * v0);

    constexpr float kFallback = 3.14159265f / 4.f;  
    if (p1 < 0.f)
        return { kFallback, kFallback };

    p1 = sqrtf(p1);

    float e1 = atanf((v0 * v0 + p1) / (GRAVITY * distance));
    float e2 = atanf((v0 * v0 - p1) / (GRAVITY * distance));

     
    constexpr float kMinRad = -0.7853982f;   
    constexpr float kMaxRad = 1.5707963f;   
    float low = std::clamp(min(e1, e2), kMinRad, kMaxRad);
    float high = std::clamp(max(e1, e2), kMinRad, kMaxRad);

    return { low, high };
}

 
 
 
 
static std::pair<float, float> CalcVelocity(float horizontalDist,
    float originY, float targetY,
    float angleParam,
    const std::string& type)
{
    if (type == "Bullet" || type == "Fit")
        return { 95.f, 95.f };

    float yDiff = targetY - originY;
    float part1 = GRAVITY * horizontalDist * horizontalDist;
    float cosA = cosf(angleParam);
    float part2 = 2.f * cosA * cosA * (horizontalDist * tanf(angleParam) - yDiff);

     
    if (part2 <= 0.f || !std::isfinite(part2) || !std::isfinite(part1))
        return { 95.f, 95.f };  

    float exact = sqrtf(part1 / part2);
    if (!std::isfinite(exact))
        return { 95.f, 95.f };

    float rounded = ceilf(exact);
    rounded = std::clamp(rounded, 1.f, 95.f);
    exact = std::clamp(exact, 1.f, 95.f);
    return { rounded, exact };
}
 
 
static float ProjectileRange(float v0, float angle)
{
    return (v0 * v0 * sinf(2.f * angle)) / GRAVITY;
}

 
 
static float CorrectAngle(float distance, float heightDiff,
    float intPower, float origPower,
    float origAngle)
{
    auto [lowInt, highInt] = CalcAngle(distance, heightDiff, intPower);
    auto [lowOrig, highOrig] = CalcAngle(distance, heightDiff, origPower);

    float angleDiff = (origAngle > (lowOrig + highOrig) * 0.5f)
        ? (highOrig - highInt)    
        : (lowOrig - lowInt);     
    float corrected = origAngle - angleDiff;

    constexpr float kHalfPi = 1.5707963f;
    if (corrected > kHalfPi || !std::isfinite(corrected))
        corrected = kHalfPi / 2.f;

     
    float minCorrected = origAngle - (1.0f * 3.14159265f / 180.f);
    corrected = std::clamp(corrected, minCorrected, kHalfPi);

    return corrected;
}

 
 
 
 

struct ThrowComponents
{
    Vec3  initialDiff;
    Vec3  initialDirection;
    Vec3  spawnPos;        
    Vec3  diff;            
    float horizontalDist;
    Vec3  horizontalDir;
};

 
 
static ThrowComponents BuildComponents(Vec3 targetPos, Vec3 originPos, float angleParam)
{
    ThrowComponents c;

    c.initialDiff = targetPos - originPos;
    c.initialDirection = c.initialDiff.normalized();

     
     
    Vec3 flatDir = { c.initialDirection.x, 0.f, c.initialDirection.z };
    float flatLen = flatDir.length();
    if (flatLen > 0.f) flatDir = flatDir * (1.f / flatLen);

    static constexpr float kSpawnYOffset = 1.5f;
    c.spawnPos = {
        originPos.x + flatDir.x * 5.f,
        originPos.y + kSpawnYOffset,
        originPos.z + flatDir.z * 5.f,
    };

    c.diff = targetPos - c.spawnPos;

    Vec3 flatDiff = { c.diff.x, 0.f, c.diff.z };
    c.horizontalDist = flatDiff.length();
    c.horizontalDir = flatDiff.normalized();

    return c;
}
 
 
 
 
 

 
 
 
static std::string AutoType(Vec3 myPos, Vec3 targetPos, Vec3 targetVelocity,
    const std::string& autoMode)
{
    Vec3  toTarget = (targetPos - myPos).normalized();
    float velMag = targetVelocity.length();
    if (velMag < 0.5f) return "Bullet";  

    float dot = (targetVelocity.x * toTarget.x
        + targetVelocity.y * toTarget.y
        + targetVelocity.z * toTarget.z) / velMag;
    float awaySpeed = dot * velMag;  


    if (awaySpeed > 15.f) return (autoMode == "High Arc") ? "Dive" : "Fit";
    if (awaySpeed > 9.f) return (autoMode == "High Arc") ? "Dime" : "Jump";
    if (awaySpeed > 4.f) return (autoMode == "High Arc") ? "Jump" : "Dime";
    return "Bullet";
}

 
 
 

struct ThrowResult
{
    Vec3  horizontalDir;
    Vec3  spawnPos;
    Vec3  throwPosition;   
    float power;
    float airtime;
    Vec3  velocityVector;
    float angleParam;      
};

 
 
struct ArcProfile { float minDeg; float maxDeg; float distScale; };
static const std::unordered_map<std::string, ArcProfile> kArcProfiles = {
    { "Dime",   { 55.f, 68.f, 0.f } },   
    { "Dive",   { 60.f, 75.f, 0.f } },
    { "Jump",   { 35.f, 62.f, 0.f } },
    { "Bullet", { 10.f, 25.f, 0.f } },
    { "Fit",    { 10.f, 25.f, 0.f } },
};

 
 
static float IdealAngleForDistance(const std::string& type, float horizontalDist)
{
    ArcProfile prof = { 38.f, 65.f, 0.75f };
    auto it = kArcProfiles.find(type);
    if (it != kArcProfiles.end()) prof = it->second;

     
     
    float distFactor = std::clamp(horizontalDist / 45.f, 0.f, 1.f);
    float targetDeg = prof.minDeg + (prof.maxDeg - prof.minDeg) * distFactor;

    return targetDeg * (3.14159265f / 180.f);
}
static ThrowResult Calculate(Vec3 targetPos, Vec3 originPos,
    float angleParam,
    const std::string& type,
    bool  movingAway,
    bool  preferHighArc,    
    bool  autoCorrect,
    bool  manualAngleMode,
    float manualPower)
{
    ThrowResult result{};
    result.angleParam = angleParam;

    if (qba::AntiOOB && !globals::IsPractice)
    {
        targetPos.x = std::clamp(targetPos.x,
            -75.f + qba::AntiOOBxTolerance,
            75.f + qba::AntiOOBxTolerance);
        targetPos.z = std::clamp(targetPos.z,
            -175.f + qba::AntiOOBzTolerance,
            175.f + qba::AntiOOBzTolerance);
    }

    auto lead = qba::leads.count(type) ? qba::leads[type] : LeadOffsets{ 0.f, 0.f };
    float yLead = lead.y;

    if (movingAway)                          targetPos.y += yLead;
    if (!movingAway && type == "Jump")       targetPos.y += yLead;

     
    ThrowComponents comp = BuildComponents(targetPos, originPos, angleParam);
    float power = 95.f;

     
     
     
     
     
    if (preferHighArc && !manualAngleMode
        && type != "Bullet" && type != "Fit")
    {
         
        ThrowComponents seedComp = BuildComponents(targetPos, originPos, angleParam);

         
        float idealAngle = IdealAngleForDistance(type, seedComp.horizontalDist);

         
         
        auto [low95, high95] = CalcAngle(seedComp.horizontalDist, seedComp.diff.y, 95.f);

         
         
        idealAngle = std::clamp(idealAngle, high95 * 0.75f, high95);

         
        ThrowComponents idealComp = BuildComponents(targetPos, originPos, idealAngle);
        auto [roundedPwr, exactPwr] = CalcVelocity(
            idealComp.horizontalDist,
            idealComp.spawnPos.y, targetPos.y,
            idealAngle, type);

         
         
        if (roundedPwr >= 94.f)
        {
            roundedPwr = 95.f;
            exactPwr = 95.f;
        }

        angleParam = idealAngle;
        power = roundedPwr;

         
        if (autoCorrect && roundedPwr != exactPwr)
        {
            angleParam = CorrectAngle(seedComp.horizontalDist, seedComp.diff.y,
                roundedPwr, exactPwr, idealAngle);
        }

        comp = BuildComponents(targetPos, originPos, angleParam);
    }
     
     
     
    else if (manualAngleMode)
    {
        auto [rounded, exact] = CalcVelocity(comp.horizontalDist,
            comp.spawnPos.y, targetPos.y,
            angleParam, type);
        power = rounded;

        if (autoCorrect)
        {
            angleParam = CorrectAngle(comp.horizontalDist, comp.diff.y,
                rounded, exact, angleParam);
            comp = BuildComponents(targetPos, originPos, angleParam);
        }
    }
     
     
     
    else
    {
        power = ((type == "Fit" || type == "Bullet") ? 95.f : manualPower);
        auto [low, high] = CalcAngle(comp.horizontalDist, comp.diff.y, power);
        angleParam = low;

        float rangeDiff = ProjectileRange(power, angleParam) - comp.horizontalDist;
        bool  noHighArc = (high == low);
        if (noHighArc || (rangeDiff < 7.f && movingAway))
        {
            for (int pw = (int)power; pw <= 95; ++pw)
            {
                auto [l, h] = CalcAngle(comp.horizontalDist, comp.diff.y, (float)pw);
                power = std::clamp((float)pw, 1.f, 95.f);
                if (h != l) { angleParam = l; comp = BuildComponents(targetPos, originPos, angleParam); break; }
            }
        }

        if (type == "Fit" || type == "Bullet")
        {
            power = 95.f;
            auto [l2, h2] = CalcAngle(comp.horizontalDist, comp.diff.y, power);
            angleParam = l2;
        }
    }

     
    if ((type == "Bullet" || type == "Fit") && manualAngleMode)
    {
        power = 95.f;
        auto [l, h] = CalcAngle(comp.horizontalDist, comp.diff.y, power);
        angleParam = l;
        comp = BuildComponents(targetPos, originPos, angleParam);
    }

     
    comp = BuildComponents(targetPos, originPos, angleParam);

    float hVel = cosf(angleParam) * power;
    float vVel = sinf(angleParam) * power;
    Vec3 velocityVec = {
        comp.horizontalDir.x * hVel,
        vVel,
        comp.horizontalDir.z * hVel,
    };

    float sinA = sinf(angleParam);
    float disc = power * power * sinA * sinA - 2.f * GRAVITY * comp.diff.y;
    float airtime;
    if (disc >= 0.f) {
        airtime = (power * sinA + sqrtf(disc)) / GRAVITY;
    }
    else {
         
        airtime = (power * sinA) / GRAVITY;
    }


    result.horizontalDir = comp.horizontalDir;
    result.spawnPos = comp.spawnPos;
    result.throwPosition = comp.spawnPos + velocityVec * airtime;
    result.power = std::clamp(power, 1.f, 95.f);
    result.airtime = airtime;
    result.velocityVector = velocityVec;
    result.angleParam = angleParam;
    return result;
}

 
 
 
 

struct LeadResult
{
    Vec3  newTarget;        
    Vec3  futurePosition;   
    ThrowResult throw_;
};

 
 
 
static LeadResult PredictLeadPosition(Vec3 targetHeadPos,
    Vec3 originPos,
    Vec3 targetVelocity,
    float angleParam,
    const std::string& type,
    bool movingAway, bool preferHighArc,
    bool autoCorrect, bool manualAngleMode,
    float manualPower, float pingSeconds)
{
    bool isMoving = targetVelocity.length() > 0.f;

    ThrowResult t0 = Calculate(targetHeadPos, originPos, angleParam, type,
        movingAway, preferHighArc, autoCorrect,
        manualAngleMode, manualPower);
    float time = t0.airtime;
    float convergedAngle = t0.angleParam;

    Vec3 predictedPos = targetHeadPos;
    for (int i = 0; i < 15; ++i)
    {
        predictedPos = {
            targetHeadPos.x + targetVelocity.x * (time + pingSeconds),
            targetHeadPos.y + targetVelocity.y * (time + pingSeconds),
            targetHeadPos.z + targetVelocity.z * (time + pingSeconds),
        };
        ThrowResult tNew = Calculate(predictedPos, originPos,
            convergedAngle, type,
            movingAway, preferHighArc, autoCorrect,
            manualAngleMode, manualPower);
        time = tNew.airtime;
        convergedAngle = tNew.angleParam;
    }

    Vec3 futurePos = predictedPos;
    Vec3 newTarget = futurePos;

     
    if (isMoving && qba::leads.count(type))
    {
        float xLead = qba::leads[type].x;
        Vec3  velDir = targetVelocity.normalized();
        newTarget.x += velDir.x * xLead;
        newTarget.z += velDir.z * xLead;
    }

     
    ThrowResult finalThrow = Calculate(newTarget, originPos,
        convergedAngle, type,
        movingAway, preferHighArc, autoCorrect,
        manualAngleMode, manualPower);

    return { newTarget, futurePos, finalThrow };
}

 
 
 
 
 
 
 
 
 
 
 
 
 

static float HorizontalDistSqr(Vec3 a, Vec3 b)
{
    float dx = a.x - b.x, dz = a.z - b.z;
    return dx * dx + dz * dz;
}

static float HorizontalDist(Vec3 a, Vec3 b)
{
    return sqrtf(HorizontalDistSqr(a, b));
}

static float MinDefenderDist(Vec3 p, const std::vector<Vec3>& defenders)
{
    float best = FLT_MAX;
    for (auto& d : defenders)
        best = min(best, HorizontalDist(p, d));
    return best;
}

 
 
 
 
static bool CanDefenderIntercept(Vec3 candidate, Vec3 defPos, float airtime)
{
    constexpr float kDefSpeed = 20.f;    
    constexpr float kReactionTime = 0.15f;   

    float usableTime = max(0.f, airtime - kReactionTime);
    float maxDefDist = kDefSpeed * usableTime;
    return HorizontalDist(candidate, defPos) <= maxDefDist;
}

struct CandidateScore
{
    Vec3  pos;
    bool  safe;          
    float minDefDist;    
};

static CandidateScore ScoreCandidate(Vec3 candidate, Vec3 futurePos,
    const std::vector<Vec3>& defenders,
    float catchRadius, float airtime)
{
     
    if (HorizontalDist(candidate, futurePos) > catchRadius)
        return { candidate, false, -FLT_MAX };

    bool safe = true;
    for (auto& d : defenders)
    {
        if (CanDefenderIntercept(candidate, d, airtime))
        {
            safe = false;
            break;
        }
    }

    float minDef = MinDefenderDist(candidate, defenders);
    return { candidate, safe, minDef };
}

 
 
static Vec3 FindBestThrowOffset(Vec3 futurePos,
    const std::vector<Vec3>& defenders,
    float catchRadius,
    float airtime)
{
    constexpr int   kRings = 7;
    constexpr int   kAngles = 32;
    constexpr int   kRefineIter = 60;
    constexpr float kRefineStep = 0.6f;
    constexpr float kStepDecay = 0.82f;
    constexpr float kMinStep = 0.04f;

     
    CandidateScore best = ScoreCandidate(futurePos, futurePos, defenders, catchRadius, airtime);

     
    for (int ring = 1; ring <= kRings; ++ring)
    {
        float r = catchRadius * ((float)ring / kRings);
        for (int a = 0; a < kAngles; ++a)
        {
            float theta = (2.f * 3.14159265f * a) / kAngles;
            Vec3 c = { futurePos.x + r * cosf(theta),
                       futurePos.y,
                       futurePos.z + r * sinf(theta) };

            CandidateScore s = ScoreCandidate(c, futurePos, defenders, catchRadius, airtime);
            if (s.minDefDist == -FLT_MAX) continue;  

             
            bool better = (!best.safe && s.safe)
                || (best.safe == s.safe && s.minDefDist > best.minDefDist);
            if (better) best = s;
        }
    }

     
    static const float kDirs[8][2] = {
        { 1,0},{-1,0},{ 0,1},{ 0,-1},
        { 0.707f, 0.707f},{-0.707f, 0.707f},
        { 0.707f,-0.707f},{-0.707f,-0.707f}
    };

    float step = kRefineStep;
    for (int iter = 0; iter < kRefineIter; ++iter)
    {
        bool improved = false;
        for (auto& d : kDirs)
        {
            Vec3 c = { best.pos.x + d[0] * step,
                       best.pos.y,
                       best.pos.z + d[1] * step };

            CandidateScore s = ScoreCandidate(c, futurePos, defenders, catchRadius, airtime);
            if (s.minDefDist == -FLT_MAX) continue;

            bool better = (!best.safe && s.safe)
                || (best.safe == s.safe && s.minDefDist > best.minDefDist);
            if (better) { best = s; improved = true; break; }
        }
        if (!improved) step *= kStepDecay;
        if (step < kMinStep) break;
    }

    return best.pos;
}

struct SmartPassResult { Vec3 bestPos; float clearance; bool isSafe; };

static SmartPassResult SmartPass(Vec3 targetHeadPos,
    Vec3 futurePos,
    Vec3 qbPos,
    float airtime)
{
     
     
     
    constexpr float kCatchRadius = 5.5f;

     
     
    constexpr float kScanRadius = 35.f;
    constexpr float kScanRadiusSq = kScanRadius * kScanRadius;

    std::vector<Vec3> nearbyDBs;
    for (auto& p : globals::Players.getPlayers())
    {
        if (p == globals::LocalPlayer || p.isDead()) continue;
        if (!globals::IsPractice && p.getTeam() == globals::LocalPlayer.getTeam()) continue;

        RBX::BasePart root = p.getCharacter()
            .findFirstChild("HumanoidRootPart")
            .as<RBX::BasePart>();
        if (root.isNil) continue;

        Vec3 defPos = root.getPosition();
         
        if (HorizontalDistSqr(defPos, futurePos) < kScanRadiusSq)
            nearbyDBs.push_back(defPos);
    }

     
    if (nearbyDBs.empty())
        return { futurePos, FLT_MAX, true };

     
    bool futureIsSafe = true;
    for (auto& d : nearbyDBs)
    {
        if (CanDefenderIntercept(futurePos, d, airtime))
        {
            futureIsSafe = false;
            break;
        }
    }
    float futureClearance = MinDefenderDist(futurePos, nearbyDBs);

    if (futureIsSafe && futureClearance >= 10.f)
        return { futurePos, futureClearance, true };

     
    Vec3  bestPos = FindBestThrowOffset(futurePos, nearbyDBs, kCatchRadius, airtime);
    float bestClear = MinDefenderDist(bestPos, nearbyDBs);

    bool bestIsSafe = true;
    for (auto& d : nearbyDBs)
    {
        if (CanDefenderIntercept(bestPos, d, airtime))
        {
            bestIsSafe = false;
            break;
        }
    }

     
    constexpr float kMinGain = 1.5f;
    bool worthRerouting = (!futureIsSafe && bestIsSafe)
        || (futureIsSafe == bestIsSafe && bestClear > futureClearance + kMinGain);

    if (worthRerouting)
        return { bestPos, bestClear, bestIsSafe };

    return { futurePos, futureClearance, futureIsSafe };
}

 
 
 

static int GetPower()
{
    RBX::Instance BallGui = globals::LocalPlayer.findFirstChild("PlayerGui")
        .findFirstChild("BallGui");
    if (BallGui.isNil)  return -1;

    RBX::Instance Frame0 = BallGui.findFirstChild("Frame0");
    if (Frame0.isNil)   return -2;

    RBX::Instance PowerLabel = Frame0.findFirstChild("Disp");
    std::string   str;
    for (int i = 0; i < 2; ++i)
    {
        char c = globals::Memory.read<uintptr_t>((PowerLabel + Offsets::GuiObject::Text) + i);
        if (c != '\0') str.push_back(c);
    }
    return std::stoi(str);
}

inline void PressKey(WORD vk)
{
    INPUT inputs[2]{};
    UINT  scan = MapVirtualKey(vk, MAPVK_VK_TO_VSC);

    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = vk;
    inputs[0].ki.wScan = scan;
    inputs[0].ki.dwFlags = KEYEVENTF_SCANCODE;

    std::this_thread::sleep_for(std::chrono::milliseconds(25));

    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = vk;
    inputs[1].ki.wScan = scan;
    inputs[1].ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;

    SendInput(2, inputs, sizeof(INPUT));
}

static bool ShouldRun();

static bool SetPower(int targetPwr)
{
    constexpr int kStep = 5;
    constexpr int kMaxAttempts = 40;
    constexpr auto kTapDelay = std::chrono::milliseconds(10);
    constexpr auto kHoldPoll = std::chrono::milliseconds(10);    
    int kHoldThresh = qba::QBAPlusMode ? 5 : 10;                               

    int target;
    if (qba::QBAPlusMode)
    {
        target = std::clamp(targetPwr, 0, 95);
    }
    else
    {
        target = (int)(std::round(targetPwr / (double)kStep) * kStep);
        target = std::clamp(target, 0, 95);
    }

    int current = GetPower();
    if (current == target) return true;

    for (int attempt = 0; attempt < kMaxAttempts; ++attempt)
    {
        if (current == target) break;
        if (!globals::Memory.isFocused() || !ShouldRun()) break;

        char key = (target > current) ? 'R' : 'F';
        int diff = std::abs(target - current);

        if (diff > kHoldThresh)
        {
             
            Util::HoldKey('R', false);
            Util::HoldKey('F', false);

            Util::HoldKey(key, true);
            int last = GetPower();      

            while (diff > kHoldThresh)
            {
                tt::sleep_for(kHoldPoll);
                current = GetPower();

                if (!globals::Memory.isFocused() || !ShouldRun() || current == last)
                {
                    Util::HoldKey('R', false);
                    Util::HoldKey('F', false);
                    return current == target;
                }

                last = current;              
                diff = std::abs(target - current);
            }

            Util::HoldKey('R', false);
            Util::HoldKey('F', false);
        }
        else
        {
            PressKey(key);
            tt::sleep_for(kTapDelay);
            current = GetPower();
        }
    }

    return current == target;
}

static void SetMousePos(float x, float y)
{
    SetCursorPos((int)x, (int)y);
    INPUT inputs[2] = {};
    inputs[0].type = INPUT_MOUSE; inputs[0].mi.dx = 1; inputs[0].mi.dwFlags = MOUSEEVENTF_MOVE;
    inputs[1].type = INPUT_MOUSE; inputs[1].mi.dx = -1; inputs[1].mi.dwFlags = MOUSEEVENTF_MOVE;
    SendInput(2, inputs, sizeof(INPUT));
}

 
 
 

static void DrawStatsCard(ImDrawList* DrawList, const Vec2& camSize)
{
    const ImU32 colBg = IM_COL32(15, 15, 20, 235);
    const ImU32 colBorder = IM_COL32(255, 255, 255, 15);
    const ImU32 colValue = IM_COL32(255, 255, 255, 255);
    const ImU32 colBlue = IM_COL32(120, 140, 255, 255);
    const ImU32 colPurple = IM_COL32(170, 120, 255, 255);
    const ImU32 colTarget = IM_COL32(140, 160, 255, 255);

    struct StatEntry { const char* label; std::string value; ImU32 labelColor; };
    std::vector<StatEntry> entries;

    entries.push_back({ "angle",  std::to_string((int)s_angle),  colBlue });
    entries.push_back({ "power",  std::to_string((int)s_power),  colBlue });
    entries.push_back({ "mode",   s_throwType,                    colPurple });
    entries.push_back({ "target", CurrentTarget.name,             colTarget });

    ImFont* font = ImGui::GetFont();
    const float labelFontSize = ImGui::GetFontSize() * 0.85f;
    const float valueFontSize = ImGui::GetFontSize() * 1.6f;
    const float paddingX = 22.0f;
    const float paddingY = 14.0f;
    const float colSpacing = 34.0f;
    const float rounding = 10.0f;

    std::vector<Vec2> labelSizes, valueSizes;
    float totalWidth = 0.f, maxColHeight = 0.f;

    for (auto& e : entries)
    {
        ImVec2 lSz = font->CalcTextSizeA(labelFontSize, FLT_MAX, 0, e.label);
        ImVec2 vSz = font->CalcTextSizeA(valueFontSize, FLT_MAX, 0, e.value.c_str());
        totalWidth += max(lSz.x, vSz.x);
        maxColHeight = max(maxColHeight, lSz.y + 4.f + vSz.y);
        labelSizes.push_back({ lSz.x, lSz.y });
        valueSizes.push_back({ vSz.x, vSz.y });
    }
    totalWidth += colSpacing * (entries.size() - 1);

    float  cardW = totalWidth + paddingX * 2.f;
    float  cardH = maxColHeight + paddingY * 2.f;
    ImVec2 cardMin = { (camSize.x - cardW) * 0.5f, camSize.y * 0.06f };
    ImVec2 cardMax = { cardMin.x + cardW, cardMin.y + cardH };

    DrawList->AddRectFilled(cardMin, cardMax, colBg, rounding);
    DrawList->AddRect(cardMin, cardMax, colBorder, rounding, 0, 1.5f);

    float curX = cardMin.x + paddingX;
    for (size_t i = 0; i < entries.size(); ++i)
    {
        auto& e = entries[i];
        float colW = max(labelSizes[i].x, valueSizes[i].x);
        ImVec2 lPos = { curX + (colW - labelSizes[i].x) * 0.5f, cardMin.y + paddingY };
        ImVec2 vPos = { curX + (colW - valueSizes[i].x) * 0.5f, lPos.y + labelSizes[i].y + 4.f };
        DrawList->AddText(font, labelFontSize, lPos, e.labelColor, e.label);
        DrawList->AddText(font, valueFontSize, vPos, colValue, e.value.c_str());
        curX += colW + colSpacing;
    }
}

 
 
 

static RBX::Instance GetTarget()
{
    if (qba::TargetLocked && !CurrentTarget.isNil)
        return CurrentTarget;

    RBX::Instance Best;
    Vec2  closest = { FLT_MAX, FLT_MAX };
    POINT pCursor; GetCursorPos(&pCursor);
    Vec2  vCursor = { (float)pCursor.x, (float)pCursor.y };

    std::vector<RBX::Instance> players;
    for (auto& p : globals::Players.getPlayers())
    {
        if (p == globals::LocalPlayer || p.isDead()) continue;
        if (!globals::IsPractice && p.getTeam() != globals::LocalPlayer.getTeam()) continue;
        players.push_back(p.getCharacter());
    }

    if (globals::IsPractice)
    {
        auto npcwr = globals::Workspace.findFirstChild("npcwr");
        if (!npcwr.isNil)
        {
            for (const char* name : { "bot 1", "bot 3" })
            {
                auto container = npcwr.findFirstChild((name[4] == '1') ? "a" : "b");
                if (!container.isNil)
                {
                    auto bot = container.findFirstChild(name);
                    if (!bot.isNil) players.push_back(bot);
                }
            }
        }
    }

    for (auto& p : players)
    {
        RBX::BasePart root = p.findFirstChild("HumanoidRootPart").as<RBX::BasePart>();
        if (root.isNil) continue;
         
        Vec2 screen;
        if (!WorldToScreen(root.getPosition(), screen,
            globals::Camera.getCFrame(),
            globals::Camera.getFieldOfView(),
            globals::Camera.getViewportSize(),
            globals::robloxOrigin)) continue;

        Vec2 diff = { screen.x - vCursor.x, screen.y - vCursor.y };
        if (diff.length() < closest.length()) { closest = diff; Best = p; }
    }
    return Best;
}

 
 
 
 

static bool ShouldRun()
{
    if (!qba::enabled)
    {
        return false;
    }
    if (globals::LocalPlayer.isDead()
        || globals::LocalPlayer.getCharacter().findFirstChild("Football").isNil)
    {
        return false;
    }
    if (CurrentTarget.isNil)
    {
        return false;
    }
    if (!globals::Memory.isFocused())
    {
        return false;
    }

    return true;
}

void qba::run()
{
    
    CurrentTarget = GetTarget();
    if (!ShouldRun())
    {
        pending = false;
        s_hasThrow = false;
        return;
    }

     
    RBX::Instance targetCharacter = CurrentTarget;

     
     
     
     

    RBX::BasePart targetRoot = targetCharacter.findFirstChild("HumanoidRootPart").as<RBX::BasePart>();
    RBX::BasePart targetHead = targetCharacter.findFirstChild("Head").as<RBX::BasePart>();
    RBX::BasePart qbRoot = globals::LocalPlayer.getRootPart();
    RBX::BasePart qbHead = globals::LocalPlayer.getCharacter().findFirstChild("Head").as<RBX::BasePart>();
    if (targetRoot.isNil || qbRoot.isNil || qbHead.isNil) return;

    Vec3 qbHeadPos = qbHead.getPosition();
    Vec3 tgtRootPos = targetRoot.getPosition();
    Vec3 tgtHeadPos = targetHead.getPosition();

     
    Vec3 assemblyVel = targetHead.getVelocity();
    Vec3 targetVelocity = { assemblyVel.x, 0.f, assemblyVel.z };

     
    if (targetCharacter.name == "bot 1" && assemblyVel.length() > 0.1f)
        targetVelocity = { 0.f, 0.f, 20.f };    
    else if (targetCharacter.name == "bot 3" && assemblyVel.length() > 0.1f)
        targetVelocity = { 0.f, 0.f, -20.f };

     
    std::string type = s_throwType;
     
    

    if (qba::AutoThrowType)
    {
        s_throwType = AutoType(qbHeadPos, tgtHeadPos, targetVelocity, "High Arc");

        if (qba::autoAngle)
        {
            s_angle = 45.f;
        }
    }



    if (s_throwType != "Bullet" && s_throwType != "Fit")
    {
        s_angle = wanted_angle;
    }

    


     
    auto  humanoid = targetCharacter.findFirstChild("Humanoid");
    int   floorMat = globals::Memory.read<int>(humanoid + Offsets::Humanoid::FloorMaterial);
    bool  inAir = (floorMat == 1792);

     
     

     
    float pingSeconds = 0.3f;   

     
     
    float velMag = targetVelocity.length();
    bool  movingAway = false;
    if (velMag > 0.f)
    {
        Vec3  toTarget = (tgtRootPos - qbRoot.getPosition()).normalized();
        float dot = (targetVelocity.x * toTarget.x
            + targetVelocity.z * toTarget.z) / velMag;
        movingAway = (dot > 0.7f);
    }

     
    float angleRad = s_angle * (3.14159265f / 180.f);

     
    Vec3  headToTarget = (tgtHeadPos - qbHeadPos).normalized();
    Vec3  originPos = {
        qbHeadPos.x - headToTarget.x * 3.f,
        qbHeadPos.y - headToTarget.y * 3.f,
        qbHeadPos.z - headToTarget.z * 3.f,
    };

     
    bool manualAngle = (qba::AimMode != "Power");   
    LeadResult lead = PredictLeadPosition(
        tgtHeadPos, originPos, targetVelocity,
        angleRad, type,
        movingAway,  qba::autoAngle,  qba::autoAngle,
        manualAngle,  (float)s_power,
        pingSeconds);

    Vec3      newTarget = lead.newTarget;
    ThrowResult throw_ = lead.throw_;

     
    if (qba::SmartPassing)
    {
        SmartPassResult sp = SmartPass(tgtHeadPos, newTarget, originPos, throw_.airtime);

        if (sp.bestPos.x != newTarget.x || sp.bestPos.z != newTarget.z)
        {
            newTarget = sp.bestPos;
            throw_ = Calculate(newTarget, originPos, throw_.angleParam, type,
                movingAway, qba::autoAngle, qba::autoAngle,
                manualAngle, (float)s_power);
        }
    }

    int roundedPwr = (int)(std::round(throw_.power / 5.0) * 5);
    roundedPwr = std::clamp(roundedPwr, 5, 95);

    float exactPwr = throw_.power;
    float pwr5 = (float)roundedPwr;

    Vec3 throwDir = throw_.velocityVector.normalized();
    Vec3 extendedPos = {
        originPos.x + throwDir.x * 10000.f,
        originPos.y + throwDir.y * 10000.f,
        originPos.z + throwDir.z * 10000.f,
    };


    s_power = (int)std::clamp(throw_.power, 0.f, 95.f);
    s_angle = std::clamp(throw_.angleParam * (180.f / 3.14159265f), 0.f, 95.f);
    s_direction = throwDir;
    s_pos = extendedPos;
    s_spawnPos = throw_.spawnPos;
    s_velVec = throw_.velocityVector;
    s_airtime = throw_.airtime;
    s_hasThrow = true;

     
    if (qba::pending && (!qba::EnsureAccuracy || GetPower() == s_power))
    {
        if ((!qba::RequireLock || qba::TargetLocked) && qba::AimMode == "Camera")
        {
            pending = false;

            CFrame savedCamera = globals::Camera.getCFrame();
            Util::HoldMouseButton(VK_RBUTTON, false);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));

            Vec2  viewport = globals::Camera.getViewportSize();
            POINT savedCursor; GetCursorPos(&savedCursor);
            SetMousePos(viewport.x / 2, viewport.y / 2);

            CFrame throwCamera = CFrame::lookAt(savedCamera.position, s_pos);

            for (int i = 0; i < 3; i++) 
                globals::Memory.write<CFrame>(globals::Camera + Offsets::Camera::Rotation, throwCamera);

            SetMousePos(viewport.x / 2, viewport.y / 2);

            Util::HoldMouseButton(VK_LBUTTON, true);
            SetMousePos(viewport.x / 2, viewport.y / 2);
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            Util::HoldMouseButton(VK_LBUTTON, false);
            SetMousePos(viewport.x / 2, viewport.y / 2);
            std::this_thread::sleep_for(std::chrono::milliseconds(210));
            SetMousePos(viewport.x / 2, viewport.y / 2);

            globals::Memory.write<CFrame>(globals::Camera + Offsets::Camera::Rotation, savedCamera);
            SetMousePos((float)savedCursor.x, (float)savedCursor.y);
            return;
        }

        if (qba::AimMode != "Camera")
        {
            Vec2 point;

            if (!WorldToScreen(s_pos, point, globals::Camera.getCFrame(), globals::Camera.getFieldOfView(), globals::Camera.getViewportSize(), globals::robloxOrigin))
            {
                return;
            }

            POINT mouse; GetCursorPos(&mouse);
            Vec2 v_mouse = { mouse.x, mouse.y };

             
            Vec2 delta = { v_mouse.x - point.x, v_mouse.y - point.y };
            float distance = delta.length();
            info(distance);
            if (distance > qba::mouse_threshold)
            {
                return;
            }

            pending = false;
            Util::HoldMouseButton(VK_LBUTTON, true);
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            Util::HoldMouseButton(VK_LBUTTON, false);
        }
    }
}

template<typename T>
static inline T ImClamp(T v, T mn, T mx)
{
    return (v < mn) ? mn : (v > mx) ? mx : v;
}

 
 
 

void qba::render(void* vDrawList)
{
    if (!ShouldRun() || !visualizer) return;

    ImGui::PushFont(globals::Overlay.CascadiaCode);

    ImDrawList* DrawList = (ImDrawList*)vDrawList;
    POINT mouse; GetCursorPos(&mouse);

    Vec2 viewport = globals::Camera.getViewportSize();
    CFrame camCF = globals::Camera.getCFrame();
    float  fov = globals::Camera.getFieldOfView();

     
    Vec2 pos;
    bool onScreen = WorldToScreen(
        CurrentTarget.findFirstChild("HumanoidRootPart").as<RBX::BasePart>().getPosition(),
        pos, camCF, fov, viewport, globals::robloxOrigin);

    if (onScreen)
    {
        ImColor color;
        if (pending && (!RequireLock || TargetLocked))  color = ImColor(212, 182, 146);
        else if (TargetLocked)                          color = ImColor(255, 90, 130);
        else                                            color = ImColor(0, 165, 255);
        DrawList->AddLine(ImVec2((float)mouse.x, (float)mouse.y),
            ImVec2(pos.x, pos.y), color);
    }

     
    if (qba::AimMode == "Manual")
    {
        Vec2 spot;
        bool spotOnScreen = WorldToScreen(s_pos, spot,
            camCF, fov, viewport, globals::robloxOrigin);
        if (spotOnScreen)
        {
             
            float dx = (float)mouse.x - spot.x;
            float dy = (float)mouse.y - spot.y;
            float dist = sqrtf(dx * dx + dy * dy);

            float scale = ImClamp(1.0f - (dist / 800.0f), 0.3f, 1.0f);
            float outerRadius = 32.f * scale;
            float innerRadius = outerRadius * 0.5f;
            float dotRadius = 3.f * scale;

            ImVec2 spotPos(spot.x, spot.y);
            ImVec2 mousePos((float)mouse.x, (float)mouse.y);

             
             
             

             
             

             
            DrawList->AddCircle(spotPos, innerRadius, IM_COL32(
                (int)(qba::maunal_mode_out_color[0] * 255.0f),
                (int)(qba::maunal_mode_out_color[1] * 255.0f),
                (int)(qba::maunal_mode_out_color[2] * 255.0f),
                (int)(qba::maunal_mode_out_color[3] * 255.0f)
            ), 64, 1.f);

             
            DrawList->AddCircleFilled(spotPos, dotRadius, IM_COL32(
                (int)(qba::manual_mode_dot_color[0] * 255.f),
                (int)(qba::manual_mode_dot_color[1] * 255.f),
                (int)(qba::manual_mode_dot_color[2] * 255.f),
                (int)(qba::manual_mode_dot_color[3] * 255.f)
            ));

            DrawList->AddCircle(spotPos, dotRadius, ImColor(255, 255, 255, 200), 12, 1.f);    

             
             
             
             
        }
    }

     
    if (s_hasThrow && s_airtime > 0.f)
    {
        constexpr int   kArcSteps = 48;     
        constexpr float kDotRadius = 3.5f;   
        constexpr float kLineThick = 2.0f;
        constexpr float kFadeStart = 0.55f;  

         
         
        ImU32 colLaunch = IM_COL32(255, 255, 255, 210);
        ImU32 colLand;
        if (s_throwType == "Bullet") colLand = IM_COL32(255, 80, 80, 220);  
        else if (s_throwType == "Dive")   colLand = IM_COL32(80, 200, 255, 220);  
        else if (s_throwType == "Dime")   colLand = IM_COL32(255, 210, 60, 220);  
        else if (s_throwType == "Jump")   colLand = IM_COL32(160, 255, 120, 220);  
        else                              colLand = IM_COL32(220, 160, 255, 220);  

         
        auto LerpColor = [](ImU32 a, ImU32 b, float t) -> ImU32 {
            auto Lc = [](ImU32 c, int shift) { return (float)((c >> shift) & 0xFF); };
            float r = Lc(a, 0) + (Lc(b, 0) - Lc(a, 0)) * t;
            float g = Lc(a, 8) + (Lc(b, 8) - Lc(a, 8)) * t;
            float bl = Lc(a, 16) + (Lc(b, 16) - Lc(a, 16)) * t;
            float al = Lc(a, 24) + (Lc(b, 24) - Lc(a, 24)) * t;
            return IM_COL32((int)r, (int)g, (int)bl, (int)al);
            };

        Vec2  prevScreen = {};
        bool  prevVisible = false;
        int   visibleSegs = 0;

        for (int i = 0; i <= kArcSteps; ++i)
        {
            float t = s_airtime * ((float)i / kArcSteps);
            float tFrac = (float)i / kArcSteps;       

             
            Vec3 worldPos = {
                s_spawnPos.x + s_velVec.x * t + 0.5f * kGravity.x * t * t,
                s_spawnPos.y + s_velVec.y * t + 0.5f * kGravity.y * t * t,
                s_spawnPos.z + s_velVec.z * t + 0.5f * kGravity.z * t * t,
            };

            Vec2 screen;
            bool visible = WorldToScreen(worldPos, screen,
                camCF, fov, viewport, globals::robloxOrigin);

             
            if (visible && prevVisible && visibleSegs > 0)
            {
                 
                float fadeAlpha = 1.f;
                if (tFrac > kFadeStart)
                    fadeAlpha = 1.f - ((tFrac - kFadeStart) / (1.f - kFadeStart)) * 0.45f;

                ImU32 segColor = LerpColor(colLaunch, colLand, tFrac);

                 
                ImU32 a = (ImU32)(((segColor >> 24) & 0xFF) * fadeAlpha);
                segColor = (segColor & 0x00FFFFFF) | (a << 24);

                DrawList->AddLine(ImVec2(prevScreen.x, prevScreen.y),
                    ImVec2(screen.x, screen.y),
                    segColor, kLineThick);
            }

            if (visible) visibleSegs++;
            prevScreen = screen;
            prevVisible = visible;
        }

         
        {
            Vec3 landWorld = {
                s_spawnPos.x + s_velVec.x * s_airtime + 0.5f * kGravity.x * s_airtime * s_airtime,
                s_spawnPos.y + s_velVec.y * s_airtime + 0.5f * kGravity.y * s_airtime * s_airtime,
                s_spawnPos.z + s_velVec.z * s_airtime + 0.5f * kGravity.z * s_airtime * s_airtime,
            };
            Vec2 landScreen;
            if (WorldToScreen(landWorld, landScreen, camCF, fov, viewport, globals::robloxOrigin))
            {
                 
                DrawList->AddCircleFilled(ImVec2(landScreen.x, landScreen.y),
                    kDotRadius + 2.f, colLand);
                DrawList->AddCircleFilled(ImVec2(landScreen.x, landScreen.y),
                    kDotRadius, IM_COL32(255, 255, 255, 230));
            }
        }

         
        {
            Vec2 spawnScreen;
            if (WorldToScreen(s_spawnPos, spawnScreen, camCF, fov, viewport, globals::robloxOrigin))
            {
                DrawList->AddCircle(ImVec2(spawnScreen.x, spawnScreen.y),
                    4.5f, IM_COL32(255, 255, 255, 160), 12, 1.5f);
            }
        }
    }

    DrawStatsCard(DrawList, viewport);

    ImGui::PopFont();
}

static HHOOK g_mouseHook = nullptr;

static LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode == HC_ACTION && wParam == WM_LBUTTONDOWN)
    {
        if (ShouldRun() && (!qba::RequireLock || qba::TargetLocked) && qba::AimMode == "Camera")
        {
            RBX::BasePart targetRoot = CurrentTarget.findFirstChild("HumanoidRootPart").as<RBX::BasePart>();
            RBX::BasePart qbHead = globals::LocalPlayer.getCharacter().findFirstChild("Head").as<RBX::BasePart>();

            if (!targetRoot.isNil && !qbHead.isNil)
            {
                CFrame savedCamera = globals::Camera.getCFrame();
                POINT  savedCursor; GetCursorPos(&savedCursor);

                std::thread([&]() {
                    Util::HoldMouseButton(VK_RBUTTON, false);
                    Vec2 viewport = globals::Camera.getViewportSize();
                    SetMousePos(viewport.x / 2, viewport.y / 2);
                    }).detach();

                CFrame throwCamera = CFrame::lookAt(savedCamera.position, s_pos);
                globals::Memory.write<CFrame>(globals::Camera + Offsets::Camera::Rotation, throwCamera);

                LRESULT result = CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
                std::this_thread::sleep_for(std::chrono::milliseconds(210));

                globals::Memory.write<CFrame>(globals::Camera + Offsets::Camera::Rotation, savedCamera);
                SetMousePos((float)savedCursor.x, (float)savedCursor.y);
                return result;
            }
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

void qba::next_mode()
{
    static const std::vector<std::string> modes = { "Dime", "Dive", "Bullet", "Jump", "Fit" };
    auto it = std::find(modes.begin(), modes.end(), s_throwType);
    s_throwType = (it == modes.end() || std::next(it) == modes.end())
        ? modes.front()
        : *std::next(it);

     
    if (s_throwType != "Bullet" && s_throwType != "Fit")
        s_angle = 45.f;
}

void qba::set_mode(string mode)
{
    s_throwType = mode;
}

void qba::setup()
{
    if (running) return;
    running = true;
    std::thread([&]() {
        while (running)
        {
            run();
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        }).detach();

    std::thread([&]()
    {
        while (running)
        {
            if (!s_hasThrow)
            {
                continue;
            }

            SetPower(s_power);
            tt::sleep_for(milliseconds(1));
        }
    }).detach();
}

void qba::destroy()
{
    running = false;

     
    CurrentTarget = RBX::Instance{};
    s_angle = 45.f;
    s_power = 65;
    s_direction = { 0.f, 1.f, 0.f };
    s_pos = {};
    s_spawnPos = {};
    s_velVec = {};
    s_airtime = 0.f;
    s_hasThrow = false;
    s_throwType = "Dime";

     
    pending = false;
    TargetLocked = false;
}