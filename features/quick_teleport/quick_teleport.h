#pragma once

namespace quicktp {
	void run();
	void setup();
	void destroy();

	inline bool running = false;
	inline bool shouldtp = false;
	inline bool enabled = false;
	inline float range = 5;
}