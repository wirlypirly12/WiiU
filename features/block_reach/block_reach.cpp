#include "block_reach.h"
#include "../globals.h"

void blocking::setup() {
	if (shouldRun)
		return;

	shouldRun = true;

	std::thread([&]() {
		while (shouldRun) {
			blocking::run();
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}).detach();
}

void blocking::destroy() {
	if (!shouldRun)
		return;

	shouldRun = false;
}

RBX::Weld getBlockWeld(RBX::Instance character) {
	if (character.isNil)
		return {};

	RBX::BasePart torso = character.findFirstChild("Torso").as<RBX::BasePart>();
	if (torso.isNil)
		return {};

	RBX::Weld weld = torso.findFirstChildOfClass("Weld").as<RBX::Weld>();
	if (weld.isNil)
		return {};


	if (weld.getPart1().name.find("Arm") != std::string::npos)
	{
		return {};
	}

	return weld;
}

RBX::BasePart getBlockPart(RBX::Weld blockWeld) {
	if (blockWeld.isNil)
		return {};

	RBX::BasePart blockPart = blockWeld.getPart1();
	if (!blockPart.isNil)
		return blockPart;

	return {};
}

void blocking::run() {
	if (globals::LocalPlayer.isDead())
	{
		tt::sleep_for(milliseconds(500));
		return;
	}

	RBX::Weld blockWeld = getBlockWeld(globals::LocalPlayer.getCharacter());
	RBX::BasePart blockPart = getBlockPart(blockWeld);
	if (blockPart.isNil)
		return;

	

	static Vec3 defaultBlockSize = Vec3(0.75, 5, 1.5);
	if (enabled) 
	{
		Vec3 size(blockRange, 5, blockRange);

		if (blocking::blockMode == "Legit")
		{
			size = Vec3(blockRange, 5, 1.5);
		}

		if (blockPart.getSize() != size)
		{
			blockPart.setSize(size);
		}
	}
	else {
		if (blockPart.getSize() != defaultBlockSize)
			blockPart.setSize(defaultBlockSize);
	}
}