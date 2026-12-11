#include "mags.h"

#include "../globals.h"

void mags::setup() {
	if (shouldRun)
		return;

	shouldRun = true;
	
	std::thread([&]{
		while (shouldRun) {
			run();
			std::this_thread::sleep_for(std::chrono::nanoseconds(1));
		}
	}).detach();
}

void mags::destroy() {
	if (shouldRun)
		shouldRun = false;  
}

void mags::render(void* voidDrawList) {
	if (!visualize || !enabled)
		return;
	ImDrawList* dl = (ImDrawList*)voidDrawList;
	RBX::Camera cam = globals::Camera;
	CFrame camCF = cam.getCFrame();
	Vec2 viewportSize = cam.getViewportSize();
	float fov = cam.getFieldOfView();
	for (auto& child : globals::Workspace.getChildren()) {
		if (child.name != "Football")
			continue;
		RBX::BasePart ball = child.as<RBX::BasePart>();
		Vec3 center = ball.getPosition();
		static int segments = 20;
		float radius = mags::range / 2;

		 
		auto drawCircle = [&](auto getPoint) {
			Vec2 prev;
			bool hasPrev = false;
			for (int i = 0; i <= segments; i++) {
				float theta = (float)i / segments * (2.0f * PI);
				Vec3 worldPoint = getPoint(theta);
				Vec2 screen;
				if (!WorldToScreen(worldPoint, screen, camCF, fov, viewportSize, globals::robloxOrigin)) {
					hasPrev = false;
					continue;
				}
				if (hasPrev) {
					if (outline)
						dl->AddLine(ImVec2(prev.x, prev.y), ImVec2(screen.x, screen.y), IM_COL32(
							static_cast<int>(color[0] * 255.0f * 0.4f),
							static_cast<int>(color[1] * 255.0f * 0.4f),
							static_cast<int>(color[2] * 255.0f * 0.4f),
							static_cast<int>(color[3] * 255.0f * 0.7f)
						), 3.0f);
					dl->AddLine(
						ImVec2(prev.x, prev.y),
						ImVec2(screen.x, screen.y),
						IM_COL32(
							static_cast<int>(color[0] * 255.0f),
							static_cast<int>(color[1] * 255.0f),
							static_cast<int>(color[2] * 255.0f),
							static_cast<int>(color[3] * 255.0f)
						),
						2.0f
					);
				}
				prev = screen;
				hasPrev = true;
			}
			};

		 
		drawCircle([&](float theta) -> Vec3 {
			return { center.x + cosf(theta) * radius, center.y, center.z + sinf(theta) * radius };
			});


	}
}


RBX::Weld GetWeld(RBX::BasePart Arm)
{
	for (auto& child : Arm.getChildren())
	{
		if (child.className == "Weld" && child.name == "Weld")
		{
			return child.as<RBX::Weld>();
		}
	}
	return RBX::Weld();
}



void mags::run() {
	if (!enabled || globals::LocalPlayer.isDead())
	{
		tt::sleep_for(milliseconds(500));
		return;
	}


	if (!ShouldCatch)
	{
		return;
	}



	auto character = globals::LocalPlayer.getCharacter();

	if (character.isNil || !character.findFirstChild("Football").isNil)
	{
		ShouldCatch = false;
		return;
	}

	RBX::BasePart leftArm = character.findFirstChild("Left Arm").as<RBX::BasePart>();
	RBX::BasePart rightArm = character.findFirstChild("Right Arm").as<RBX::BasePart>();

	RBX::BasePart CatchLeft = GetCatchPart(leftArm);
	RBX::BasePart CatchRight = GetCatchPart(rightArm);

	if (CatchLeft.isNil || CatchRight.isNil)
	{
		info("Catch Parts nil");
		return;
	}


	RBX::BasePart Football = GetClosestBallMags(range);

	if (Football.isNil)
	{
		return;
	}

	const auto FootballPOS = Football.getPosition();
	
	for (int i = 0; i < 3000; i++)
	{
		globals::Memory.write<Vec3>(CatchLeft.getPrimitive() + Offsets::Primitive::position, FootballPOS);
		globals::Memory.write<Vec3>(CatchRight.getPrimitive() + Offsets::Primitive::position, FootballPOS);
	}

	leftArm.setSize(Vec3(1, 2, 1));
	rightArm.setSize(Vec3(1, 2, 1));
}