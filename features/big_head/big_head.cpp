#include "big_head.h"
#include "../globals.h"

void bighead::setup()
{
	if (running)
	{
		return;
	}

	running = true;
	thread([&] {
		while (running)
		{
			run();
			tt::sleep_for(milliseconds(1));
		}
		}).detach();
}

void bighead::destroy()
{
	running = false;
}

const Vec3 Normal{2, 1, 1};
std::vector<std::pair<RBX::Player, Vec3>> RenderSpots;
 
 
bool should_run()
{
	int floor_material = globals::Memory.read<int>(globals::LocalPlayer.getHumanoid() + Offsets::Humanoid::FloorMaterial);
	return floor_material == 256 || floor_material == 1792;
}

void bighead::run()
{
	std::vector<std::pair<RBX::Player, Vec3>> tRenderSpots;

	if (!enabled)
	{
		tRenderSpots.clear();
	}

	for (auto& player : globals::Players.getPlayers())
	{
		if (player == globals::LocalPlayer)
		{
			continue;
		}
		

		if (player.isDead())
		{
			continue;
		}

		auto Character = player.getCharacter();
		auto Head = Character.findFirstChild("Head").as<RBX::BasePart>(); 
		auto Mesh = Head.findFirstChild("Mesh");
		if (Head.isNil || Mesh.isNil)
		{
			continue;
		}



		if (enabled && (!aircheck || should_run()))
		{
			Head.setSize(Vec3(Size, 1, Size));
			globals::Memory.write<Vec3>(Mesh + Offsets::SpecialMesh::Scale, Vec3(0, 0, 0));
		}
		else
		{
			Head.setSize(Normal);
			globals::Memory.write<Vec3>(Mesh + Offsets::SpecialMesh::Scale, Vec3(1, 1, 1));
		}

		tRenderSpots.emplace_back(player, Head.getPosition());
	}
	RenderSpots = tRenderSpots;
}

void bighead::render(void* DrawList)
{
	if (!visualize || !enabled)
		return;
	ImDrawList* dl = (ImDrawList*)DrawList;
	RBX::Camera cam = globals::Camera;
	CFrame camCF = cam.getCFrame();
	Vec2 viewportSize = cam.getViewportSize();
	float fov = cam.getFieldOfView();
	int segments = 64;

	for (auto& [p, center] : RenderSpots)
	{
		float radius = Size * 0.5f;
		Vec2 prev;
		bool hasPrev = false;

		for (int i = 0; i <= segments; i++)
		{
			float theta = (float)i / segments * (2.0f * PI);
			Vec3 worldPoint = {
				center.x + cosf(theta) * radius,
				center.y,
				center.z + sinf(theta) * radius
			};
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
	}
}