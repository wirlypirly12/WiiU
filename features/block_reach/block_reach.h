#pragma once
#include <string>

namespace blocking {
	void run();
	void setup();
	void destroy();

	inline bool shouldRun;
	inline float blockRange = 20;
	inline std::string blockMode = "Blatant";
	inline bool enabled = false;
}