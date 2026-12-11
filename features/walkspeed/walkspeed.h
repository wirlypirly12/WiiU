#pragma once

namespace walkspeed {
	void run();
	void setup();
	void destroy();

	inline bool shouldRun;
	inline bool enabled = false;
	inline float maxSpeed = 100.f;
}