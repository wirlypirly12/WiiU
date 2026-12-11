#include "quick_teleport.h"

#include "../globals.h"

void quicktp::run()
{
	if (!enabled || globals::LocalPlayer.isDead())
	{
		
		tt::sleep_for(milliseconds(500));
		return;
	}

	if (!shouldtp)
		return;

	RBX::BasePart Root = globals::LocalPlayer.getRootPart();
	CFrame RootCF = Root.getCFrame();
	
	Vec3 forward{ -RootCF.r02, -RootCF.r12, -RootCF.r22 };
	Vec3 offset = (forward * range) + RootCF.position;

	shouldtp = false;
	for (int i = 1; i < 1000; i++)
		Root.writePos(offset);
}

void quicktp::setup()
{
	if (running)
		return;

	running = true;

	std::thread([&]
	{
		while (running)
		{
			run();
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}).detach();
}

void quicktp::destroy()
{
	running = false;
}