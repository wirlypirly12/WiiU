#include "../globals.h"
#include "auto_catch.h"

inline RBX::BasePart GetClosestBall(float max)
{
	float closest = FLT_MAX;
	RBX::BasePart ball;

	auto root = globals::LocalPlayer.getRootPart();
	float cmpvalue = root.getPosition().y - 2.f;

	for (auto& child : globals::Workspace.getChildren())
	{
		if (child.name != "Football")
		{
			continue;
		}

		RBX::BasePart bpchild = child.as<RBX::BasePart>();

		if (autocatch::aircheck && bpchild.getPosition().y < cmpvalue)
		{
			continue;
		}

		if (float dist = root.getPosition().distance(bpchild.getPosition()); dist < closest && dist < max)
		{
			closest = dist;
			ball = bpchild;
		}
	}

	return ball;
}


void autocatch::run()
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

	Util::HoldMouseButton(VK_LBUTTON, true);
	std::this_thread::sleep_for(milliseconds(100));
	Util::HoldMouseButton(VK_LBUTTON, false);
}

void autocatch::destroy()
{
	running = false;
}

void autocatch::setup()
{
	if (running)
		return;

	running = true;

	thread([&]
		{
			while (running)
			{
				run();
				std::this_thread::sleep_for(milliseconds(100));
			}
		}).detach();
}