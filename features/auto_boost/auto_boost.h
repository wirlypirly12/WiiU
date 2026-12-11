#pragma once
#include <atomic>

namespace autoboost
{
	inline bool enabled = false;
	inline float activation_distance = 10.f;
	inline std::atomic<bool> should_run = false;
	inline bool boost_pending = false;
	inline float boost_speed = 75.f;
	inline float boost_delay = 150.f;

	void run();
	void setup();
	void destroy();

}