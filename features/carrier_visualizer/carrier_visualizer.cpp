#include "carrier_visualizer.h"
#include "../globals.h"

Vec3 FromPoint;
Vec3 ToPoint;
RBX::Player Target;


void cv::run()
{
	if (!enabled)
	{
		Target = {};
		return;
	}

	Target = globals::Players.getCarrier();
	if (Target.isNil || Target.getTeam() == globals::LocalPlayer.getTeam())
	{
		Target = {};
		return;
	}
	auto RootPart = Target.getRootPart();

	FromPoint = RootPart.getPosition();
	ToPoint = interpolatePos(FromPoint, Target.getMoveDirection(), RootPart.getVelocity());
}

void cv::setup()
{
	if (should_run)
	{
		return;
	}

	should_run = true;
	thread([&] {
		while (should_run)
		{
			run();
			tt::sleep_for(std::chrono::milliseconds(1));
		}
		}).detach();
}

void cv::render(void* DrawList)
{
	ImDrawList* DL = reinterpret_cast<ImDrawList*>(DrawList);

	if (Target.isNil)
	{
		return;
	}

	Vec2 From;
	Vec2 To;

	if (!WorldToScreen(FromPoint, From, globals::Camera.getCFrame(), globals::Camera.getFieldOfView(), globals::Camera.getViewportSize(), globals::robloxOrigin))
	{
		return;
	}

	if (!WorldToScreen(ToPoint, To, globals::Camera.getCFrame(), globals::Camera.getFieldOfView(), globals::Camera.getViewportSize(), globals::robloxOrigin))
	{
		return;
	}

	Vec3 CameraPos = globals::Camera.getCFrame().position;
	float Distance = (ToPoint - CameraPos).length();
	float Radius = std::clamp(500.f / Distance, 4.f, 20.f);

	DL->AddLine(ImVec2(From.x, From.y), ImVec2(To.x, To.y), IM_COL32(line_color[0] * 255, line_color[1] * 255, line_color[2] * 255, line_color[3] * 255));
	DL->AddCircleFilled(ImVec2(To.x, To.y), Radius, IM_COL32(dot_color[0] * 255, dot_color[1] * 255, dot_color[2] * 255, dot_color[3] * 255));
}

void cv::destroy()
{
	should_run = false;
}