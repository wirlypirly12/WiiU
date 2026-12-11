#pragma once

namespace autoswat
{
	inline bool running = false;
	inline bool enabled = false;

	inline float distance = 20;

	void setup();
	void run();
	void destroy();
}