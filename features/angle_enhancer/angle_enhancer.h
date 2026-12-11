#pragma once

namespace angle
{
	void run();
	void setup();
	void destroy();

	inline float height = 30;
	inline bool enabled = false;
	inline bool aircheck = false;
	inline bool should_angle = false;
	inline long long last_shift_ms = 0;
	inline long long angle_time = 150;
	inline bool running = false;
	inline bool notify = true;
}