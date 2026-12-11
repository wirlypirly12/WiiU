#pragma once

namespace mag_enhancer
{
	void setup();
	void run();
	void destroy();
	void render(void* vDrawList);

	inline bool visualize = false;
	inline float activation_angle = 90.f;
	inline bool enabled = false;
	inline float color[4] = { 1.f, 0.f, 0.f, 0.25f };
	inline bool should_run = false;
	inline float activation_distance = 20.f;
}