#pragma once

namespace mags {
	void run();
	void setup();
	void destroy();
	void render(void* dl);

	inline bool shouldRun = false;
	inline bool visualize = true;
	inline bool enabled = false;

	inline bool ShouldCatch = false;
	inline float range = 10;
	inline bool outline = true;
	inline float color[4] = { 0.f, 0.39f, 1.f, 1.f };
}