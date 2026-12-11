#pragma once

namespace autocatch
{
	inline bool running = false;
	inline bool enabled = false;
	inline bool aircheck = true;

	inline float distance = 20;

	void setup();
	void run();
	void destroy();
}