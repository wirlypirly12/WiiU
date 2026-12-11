#include "jp.h"
#include "../globals.h"

void jumppower::setup()
{

	if (running)
	{
		return;
	}

	running = true;
	thread([&]() 
	{
		while (running)
		{
			run();
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}).detach();
}

void jumppower::destroy()
{
	running = false;
}

void jumppower::run()
{
	if (!enabled || !pending)
	{
		return;
	}

	pending = false;

	if (globals::LocalPlayer.isDead())
	{
		return;
	}

	pending = false;

	if (globals::LocalPlayer.inAir())
	{
		return;
	}

	auto Root = globals::LocalPlayer.getRootPart();
	Vec3 Velocity = Vec3(0, 50, 0);
	Velocity.y += strength;

	auto Primitive = Root.getPrimitive();
	for (int i = 0; i < 3000; i++)
	{
		globals::Memory.write<Vec3>(Primitive + Offsets::Primitive::AssemblyLinearVelocity, Velocity);
		if (Root.getVelocity().y >= Velocity.y)
		{
			continue;
		}
	}
}