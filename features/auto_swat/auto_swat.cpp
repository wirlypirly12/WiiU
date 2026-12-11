#include "auto_swat.h"
#include "../globals.h"

inline RBX::BasePart GetClosestBall(float max)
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
		if (float dist = root.getPosition().distance(bpchild.getPosition()); dist < closest && dist < max)
		{
			closest = dist;
			ball = bpchild;
		}
	}

	return ball;
}


void autoswat::run()
{
	if (!enabled)
	{
		tt::sleep_for(milliseconds(500));
		return;
	}

	auto ball = GetClosestBall(static_cast<float>(distance));
	if (ball.isNil || globals::LocalPlayer.isDead() || !globals::Memory.isFocused())
	{
		return;
	}

	Util::HoldKey(0x52, true);
	std::this_thread::sleep_for(milliseconds(100));
	Util::HoldKey(0x52, false);
}

void autoswat::destroy()
{
	running = false;
}

void autoswat::setup()
{
	if (running)
		return;

	running = true;

	thread([&] 
	{
		while (running)
		{
			run();
			std::this_thread::sleep_for(milliseconds(10));
		}
	}).detach();
}