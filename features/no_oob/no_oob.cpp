#include "../globals.h"
#include "no_oob.h"

RBX::BasePart getBoundaries() {
    if (globals::Workspace.isNil)
        return {};

	RBX::Instance models = globals::Workspace.findFirstChild("Models");
	if (models.isNil)
		return {};

	RBX::BasePart boundaries = models.findFirstChild("Boundaries").as<RBX::BasePart>();
	return boundaries;
}

std::unordered_map<uintptr_t, Vec3> oldBounds;

void oob::run() {
    auto boundaries = getBoundaries();
    if (boundaries.isNil)
    {
        tt::sleep_for(milliseconds(500));
        return;
    }

    for (auto& c : boundaries.getChildren()) {
        RBX::BasePart basePartChild = c.as<RBX::BasePart>();
        uintptr_t inst = basePartChild.getInstance();

        if (enabled) {
            if (oldBounds.find(inst) == oldBounds.end()) {
                Vec3 size = basePartChild.getSize();
                if (size != Vec3(0, 0, 0)) {
                    oldBounds[inst] = size;
                    basePartChild.setSize(Vec3(0, 0, 0));
                }
            }
        }
        else {
            auto it = oldBounds.find(inst);
            if (it != oldBounds.end()) {
                basePartChild.setSize(it->second);
                oldBounds.erase(it);
            }
        }
    }
}

void oob::setup() {
	if (shouldRun)
		return;

	shouldRun = true;
	std::thread([&]() {
		while (true) {
			run();
			std::this_thread::sleep_for(std::chrono::microseconds(100));
		}
	}).detach();
}

void oob::destroy() {
	if (!shouldRun)
		return;
	shouldRun = false;
}