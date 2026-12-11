#pragma once

#include "../mem/mem.h"

#include "../engine/basepart.hpp"
#include "../engine/players.hpp"
#include "../engine/datamodel.hpp"
#include "../engine/camera.hpp"
#include "../engine/weld.hpp"
#include "../overlay/renderer.h"

#include <functional>

using thread = std::thread;
using string = std::string;
using milliseconds = std::chrono::milliseconds;
namespace tt = std::this_thread;



#define PI 3.14159265358979323846f

struct BallData {
	RBX::BasePart ball;
	float flightTime;
	std::chrono::steady_clock::time_point throwTime;
	Vec3 pos;
	Vec3 vel;
	std::vector<Vec3> pathPoints;
	Vec3 bestJumpSpot;
};

namespace globals {

	inline POINT robloxOrigin{ 0, 0 };
	inline mem Memory;
	inline Renderer Overlay;
	inline DrawQueue Draw;

	inline bool IsPractice = false;
	inline std::vector<BallData> gameBalls;

	inline RBX::DataModel DataModel;
	inline RBX::Players Players;
	inline RBX::Instance Workspace;
	inline RBX::Camera Camera;
	inline RBX::Player LocalPlayer;

	inline std::function<void()> SetupCallback;
	inline std::function<void()> DestroyCallback;

	inline bool isSetup = false;
	inline bool hideDrawings = true;

	bool destroy();
	bool setup();

}

inline RBX::BasePart GetCatchPart(RBX::BasePart Arm)
{
	for (auto& child : Arm.getChildren())
	{
		if (child.className == "Weld" && child.name == "Weld")
		{
			return child.as<RBX::Weld>().getPart1();
		}
	}
	return RBX::BasePart();
}

inline RBX::BasePart GetClosestBallMags(float max)
{
	float closest = FLT_MAX;
	RBX::BasePart ball;

	auto root = globals::LocalPlayer.getRootPart();

	for (auto& child : globals::Workspace.getChildren())
	{
		if (child.name != "Football")
		{
			continue;
		}

		RBX::BasePart bpchild = child.as<RBX::BasePart>();
		Vec3 bpchildpos = bpchild.getPosition();

		Vec3 sqPos = bpchildpos * bpchildpos;

		float dist = root.getPosition().distance(bpchildpos);

		 
		if (dist < closest && dist < max)
		{

			closest = dist;
			ball = bpchild;
		}
	}
	 
	return ball;
}

inline Vec3 interpolatePos(Vec3 pos, Vec3 move_dir, Vec3 vel) {
	return pos + vel;
}