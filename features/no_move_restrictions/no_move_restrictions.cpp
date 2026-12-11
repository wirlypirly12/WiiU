#include "no_move_restrictions.h"
#include "../globals.h"

void noRestrictions::run() {
	if (!enabled || globals::LocalPlayer.isDead())
	{
		tt::sleep_for(milliseconds(500));
		return;
	}

	RBX::Player localPlayer = globals::LocalPlayer;

	if (localPlayer.getWalkSpeed() == 0)
		localPlayer.setWalkSpeed(20.f);
	
}

void noRestrictions::setup() {
	if (shouldRun)
		return;

	shouldRun = true;
	std::thread([&]() {
		while (true) {
			run();
			std::this_thread::sleep_for(std::chrono::milliseconds(500));
		}
	}).detach();
}

void noRestrictions::destroy() {
	if (shouldRun)
		shouldRun = false;
}