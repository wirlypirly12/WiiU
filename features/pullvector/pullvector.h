#pragma once
#include <atomic>
namespace pull_vector
{
	inline std::atomic<bool> should_run = false;
	inline bool enabled = false;
	inline float activation_distance = 40.f;
	inline bool air_check = true;
	inline float air_speed = 150.f;  
	inline bool catch_pending = false;

	void run();
	void destroy();
	void setup();
}