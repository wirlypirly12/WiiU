#include "auto_boost.h"
#include "../globals.h"
#include <algorithm>
bool slept = false;

void autoboost::run()
{
    if (!enabled || !boost_pending || globals::LocalPlayer.is_dead())
    {
        boost_pending = false;
        slept = false;
        return;
    }

    if (!slept)
    {
        tt::sleep_for(milliseconds((int)boost_delay));
        slept = true;
    }

    const auto root_part = globals::LocalPlayer.get_root_part();
    const auto client_position = root_part.get_position();
    const auto players = globals::Players.getPlayers();

    const auto best = std::ranges::min_element(players, {}, [&client_position](const RBX::Player& player)
        {
            if (player.is_dead() || player == globals::LocalPlayer)
                return FLT_MAX;

            const float distance = player.get_root_part().get_position().distance(client_position);
            return distance <= activation_distance ? distance : FLT_MAX;
        });

    if (best == players.end() || best->is_dead() || *best == globals::LocalPlayer)
    {
        boost_pending = false;
        return;
    }

    float distance = FLT_MAX;
    do
    {
        const auto player_head = best->get_character().find_first_child("Head").as<RBX::BasePart>();

        if (player_head.isNil)
        {
            boost_pending = false;
            return;
        }

        const auto current_position = root_part.get_position();
        const auto head_position = player_head.get_position() + Vec3(0.f, 3.f, 0.f);
        const auto direction = (head_position - current_position).normalized();
        distance = head_position.distance(current_position);

        if (distance < 1.f)
            break;

        const float speed = std::clamp(distance * 8.f, boost_speed * 0.5f, boost_speed);
        const Vec3 velocity = direction * speed;

        globals::Memory.write<Vec3>(root_part.get_primitive() + Offsets::Primitive::AssemblyLinearVelocity, velocity);
    } while (distance > 1.f);

    boost_pending = false;
    slept = false;
}
void autoboost::setup()
{
    if (should_run.exchange(true))
        return;

    std::thread([]{
        while (should_run.load(std::memory_order_relaxed))
        {
            run();
            tt::sleep_for(std::chrono::milliseconds(1));
        }
        }).detach();
}

void autoboost::destroy()
{
    should_run.store(false);
}
