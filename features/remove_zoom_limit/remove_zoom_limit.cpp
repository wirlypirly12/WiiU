#include "remove_zoom_limit.h"
#include "../globals.h"


void noZoomLimit::setup() {
	if (shouldRun)
		return;

	shouldRun = true;
	std::thread([&]() {
		while (true) {
			run();
			std::this_thread::sleep_for(std::chrono::milliseconds(100));
		}
	}).detach();
}

void noZoomLimit::run() {
	if (globals::LocalPlayer.isDead())
		return;

	float zoomDistance = globals::Memory.read<float>(globals::LocalPlayer + Offsets::Player::MaxZoomDistance);
	info(zoomDistance);

	if (enabled) {
		if (zoomDistance != 500)
			globals::Memory.write<float>(globals::LocalPlayer + Offsets::Player::MaxZoomDistance, 500.f);
	}
	else {
		if (zoomDistance == 500)
			globals::Memory.write<float>(globals::LocalPlayer + Offsets::Player::MaxZoomDistance, 50.f);
	}
}


void noZoomLimit::destroy() {
	if (shouldRun)
		shouldRun = false;
}