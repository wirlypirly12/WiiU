#include "jump_point.h"
#include "../globals.h"
#include "../mags/mags.h"

void jumpPoint::setup() {
	if (shouldRun)
		return;
	shouldRun = true;
}

void jumpPoint::destroy() {
	if (!shouldRun)
		return;
	shouldRun = false;
}

Vec3 findJumpPoint(const BallData& ball, Vec3 originPos, float yValue, float walkSpeed = 20, float jumpReach = 7.2f) {
	Vec3 best{ };
	float highestY = -FLT_MAX;

	float t = 0.f;
	constexpr float dt = 0.015f;
	
	for (const auto& point : ball.pathPoints) {
		Vec3 flatPoint = point;
		flatPoint.y = originPos.y;

		 
		 
		 
		 
		 
		if (t < 0.3f)
		{
			t += dt;
			continue;
		}

		if (point.y > originPos.y + jumpReach) {
			t += dt;
			continue;
		}

		if (point.y > highestY) {
			highestY = point.y;
			best = flatPoint;
		}

		t += dt;
	}


	best.y = yValue;
	return best;
}


void renderJumpSpot(
	ImDrawList* dl,
	const Vec3& center,
	float radius,
	int segments,
	const CFrame& cam,
	float fov,
	const Vec2& viewport)
{
	Vec2 prev;
	bool hasPrev = false;

	for (int i = 0; i <= segments; i++) {
		float theta = (float)i / segments * (2.0f * PI);
		Vec3 worldPoint{
			center.x + cosf(theta) * radius,
			center.y,
			center.z + sinf(theta) * radius
		};

		Vec2 screen;
		if (!WorldToScreen(worldPoint, screen, cam, fov, viewport, globals::robloxOrigin)) {
			hasPrev = false;
			continue;
		}


		if (hasPrev) {
			if (jumpPoint::outline)
				dl->AddLine(ImVec2(prev.x, prev.y), ImVec2(screen.x, screen.y), IM_COL32(
					static_cast<int>(jumpPoint::color[0] * 255.0f * 0.4f),
					static_cast<int>(jumpPoint::color[1] * 255.0f * 0.4f),
					static_cast<int>(jumpPoint::color[2] * 255.0f * 0.4f),
					static_cast<int>(jumpPoint::color[3] * 255.0f * 0.7f)
				), 3.0f);

			dl->AddLine(
				ImVec2(prev.x, prev.y),
				ImVec2(screen.x, screen.y),
				IM_COL32(
					static_cast<int>(jumpPoint::color[0] * 255.0f),
					static_cast<int>(jumpPoint::color[1] * 255.0f),
					static_cast<int>(jumpPoint::color[2] * 255.0f),
					static_cast<int>(jumpPoint::color[3] * 255.0f)
				),
				2.0f
			);
		}
		prev = screen;
		hasPrev = true;
	}
}

void jumpPoint::run(ImDrawList* dl) {
	if (!shouldRun || !enabled || globals::LocalPlayer.isDead())
	{
		return;
	}

	RBX::Instance character = globals::LocalPlayer.getCharacter();
	if (character.isNil)
		return;

	RBX::BasePart head = character.findFirstChild("Head").as<RBX::BasePart>();
	if (head.isNil)
		return;


	Vec3 playerPos = head.getPosition() + Vec3(0, 2.5f, 0);
	CFrame camCF = globals::Camera.getCFrame();
	float fov = globals::Camera.getFieldOfView();
	Vec2 vpSize = globals::Camera.getViewportSize();

	for (auto& ball : globals::gameBalls) {

		auto elapsed = std::chrono::duration<float>(std::chrono::steady_clock::now() - ball.throwTime).count();
		if (elapsed >= ball.flightTime) 
			continue;

		if (ball.bestJumpSpot != Vec3(0,0,0)) {
			renderJumpSpot(dl, ball.bestJumpSpot, 2.0f, 32, camCF, fov, vpSize);
			continue;
		}

		Vec3 jp = findJumpPoint(ball, playerPos, 2.989f);
		if (jp.length() <= 0)
			continue; 

		ball.bestJumpSpot = jp;
		renderJumpSpot(dl, jp, 2.0f, 64, camCF, fov, vpSize);
	}
}