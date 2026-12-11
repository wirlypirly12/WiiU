#include "walkspeed.h"
#include "../globals.h"

void walkspeed::setup() {
	shouldRun = true;
	std::thread([&]() {
		while (shouldRun) {
			run();
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}).detach();
}

void walkspeed::destroy() {

}

void walkspeed::run() {
    if (globals::LocalPlayer.isDead())
        return;

    RBX::BasePart rootPart = globals::LocalPlayer.getRootPart();
    if (rootPart.isNil)
        return;

    if (!GetAsyncKeyState(0x57))
        return;

    Vec3 currentVelocity = rootPart.getVelocity();

    float horizontalSpeed = Vec3(currentVelocity.x, 0, currentVelocity.z).length();
    if (horizontalSpeed < 0.1f)
        return;

    Vec3 horizontal = { currentVelocity.x, 0.f, currentVelocity.z };
    Vec3 normalized = horizontal.normalized();

    Vec3 newVelocity = {
        normalized.x * 200,
        currentVelocity.y,
        normalized.z * 200
    };

    info("writing");
    globals::Memory.write<Vec3>(
        rootPart.getPrimitive() + Offsets::Primitive::AssemblyLinearVelocity,
        newVelocity
    );
}