#include "pullvector.h"
#include "../globals.h"
#include <algorithm>

void pull_vector::run()
{
	 
	if (!enabled || !catch_pending || !globals::Memory.isFocused())
	{
		catch_pending = false;
		return;
	}

	catch_pending = false;

	const auto root_part = globals::LocalPlayer.get_root_part();
	const auto client_position = root_part.get_position();

	const auto children = globals::Workspace.get_children();
	const auto best = std::ranges::min_element(children, std::less<float>{}, [&client_position](const RBX::Instance& data) {
		if (data.name != "Football")
			return FLT_MAX;

		const auto ball_position = data.as<RBX::BasePart>().get_position();
		const auto distance = ball_position.distance(client_position);

		return distance <= activation_distance ? distance : FLT_MAX;
		});



	const auto ball_position = best->as<RBX::BasePart>().get_position();
	if (ball_position.distance(client_position) > activation_distance)
		return;

	float distance = FLT_MAX;
	float attempts = 0;
	BallData d;

	for (auto& b : globals::gameBalls)
	{
		if (*best == b.ball)
		{
			d = b;
			break;
		}
	}

	do
	{
		attempts++;

		if (best->isNil)
			return;


		const auto ball_position = best->as<RBX::BasePart>().get_position();


		if (pull_vector::air_check && ball_position.y < 3.5f)
			return;

		float delta = std::chrono::duration<float>(
			std::chrono::steady_clock::now().time_since_epoch() - d.throwTime.time_since_epoch()
		).count() + (0.3f + pull_vector::air_speed) / 1000;

		Vec3 predicted_position = d.pos
			+ d.vel * delta
			+ Vec3(0, -28, 0) * 0.5f * delta * delta;

		const auto current_position = root_part.get_position();
		distance = predicted_position.distance(current_position);

		float diff = std::chrono::duration<float>(std::chrono::steady_clock::now().time_since_epoch() - d.throwTime.time_since_epoch()).count();

		if (diff <= 0.f)
		{
			return;
		}

		if (distance < 1.f)
			break;

		const float speed = std::clamp(distance * 8.f, air_speed * 0.5f, air_speed);
		const auto direction = (predicted_position - current_position).normalized();
		const Vec3 velocity = direction * speed;

		globals::Memory.write<Vec3>(root_part.get_primitive() + Offsets::Primitive::AssemblyLinearVelocity, velocity);
	} while (distance > 1.f && attempts < 10000);

}

void pull_vector::destroy()
{

}

void pull_vector::setup()
{
	if (should_run.exchange(true))
	{
		return;
	}

	std::thread([&]
	{
		while (should_run.load(std::memory_order_relaxed))
		{
			run();
			tt::sleep_for(milliseconds(1));
		}
	}).detach();
}