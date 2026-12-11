#pragma once
#include "../../ext/imgui.h"

namespace ballpath {
	void setup();
	void run(ImDrawList* dl);
	void destroy();
	
	inline float color[4] = {0.f, 0.6f, 1.f, 1.f};
	inline bool shouldRun = false;
	inline bool enabled = false;
	inline bool outline = true;
}