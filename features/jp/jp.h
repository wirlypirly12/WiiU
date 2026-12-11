#pragma once

namespace jumppower
{
	void setup();
	void destroy();
	void run();

	inline float strength = 25;
	inline bool enabled = false;
	inline bool running = false;
	inline bool pending = false;
	inline bool ignorejpc = false;
}