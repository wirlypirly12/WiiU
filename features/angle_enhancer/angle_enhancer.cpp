#include "angle_enhancer.h"
#include "../globals.h"
#include "../../src/skeetkill_wav.h"
void angle::destroy()
{
	running = false;
}

void angle::setup()
{
	if (running)
	{
		return;
	}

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

inline void BeepBell()
{
	std::thread([]()
		{
			PlaySound(reinterpret_cast<LPCWSTR>(skeetkill_wav), nullptr, SND_MEMORY | SND_NODEFAULT | SND_SYNC);
		}).detach();
}

void angle::run()
{

	if (globals::LocalPlayer.isDead())
	{
		tt::sleep_for(milliseconds(500));
		return;
	}

	if (!should_angle || !enabled)
	{
		should_angle = false;
		return;
	}

	if (aircheck && globals::Memory.read<int>(globals::LocalPlayer.getHumanoid() + Offsets::Humanoid::FloorMaterial) == 1792)
	{
		should_angle = false;
		return;
	}

	should_angle = false;

	std::this_thread::sleep_for(std::chrono::milliseconds(4));

	RBX::BasePart root = globals::LocalPlayer.getRootPart();
	
	Vec3 vel = root.getVelocity();
	Vec3 newVel = Vec3(vel.x, 50 + height, vel.z);

	if (notify)
	{
		BeepBell();
	}
	

	std::this_thread::sleep_for(std::chrono::milliseconds(4));

	for (int i = 0; i < 6000; i++)
	{
		globals::Memory.write<Vec3>(root.getPrimitive() + Offsets::Primitive::AssemblyLinearVelocity, newVel);
	}
	
}

