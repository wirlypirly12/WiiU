#pragma once

namespace kicking {
	void setup();
	void run();
	void destroy();

	inline bool shouldRun = false;
	inline bool enabled = false;

	inline float power = 96.f;
	inline float accuracy = 99.f;
	inline int angle = 45;
}