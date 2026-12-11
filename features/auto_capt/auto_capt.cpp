#include "auto_capt.h"
#include "../globals.h"

void callback(RBX::Instance inst)
{
	if (!auto_capt::enabled)
	{
		return;
	}
	
	RBX::BasePart instAsBP = inst.as<RBX::BasePart>();
	auto root = globals::LocalPlayer.getRootPart();
	long long start = std::chrono::duration_cast<std::chrono::milliseconds>(
		std::chrono::steady_clock::now().time_since_epoch()
	).count();

	while ((std::chrono::duration_cast<std::chrono::milliseconds>(
		std::chrono::steady_clock::now().time_since_epoch()
	).count() - start) < 3000)
	{
		globals::Memory.write<Vec3>(root.getPrimitive() + Offsets::Primitive::position,  instAsBP.getPosition());
		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
}


void auto_capt::setup()
{
	if (globals::IsPractice)
	{
		return;
	}


	auto models = globals::Workspace.findFirstChild("Models");
	if (models.isNil)
	{
		return;
	}

	auto lockers = models.findFirstChild("LockerRoomA");
	if (lockers.isNil)
	{
		return;
	}

	auto finishline = lockers.findFirstChild("FinishLine2");
	if (finishline.isNil)
	{
		lockers.onChildAdded([&](RBX::Instance child) 
		{
			if (child.name != "FinishLine2")
			{
				return;
			}
			child.onChildAdded(callback);
			child.listenForChildren();
		});
		lockers.listenForChildren();
	}
	else
	{
		finishline.onChildAdded(callback);
		finishline.listenForChildren();
	}
}

void auto_capt::destroy()
{

}