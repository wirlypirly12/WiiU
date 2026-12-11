#pragma once
#include "../../ext/imgui.h"

namespace jumpPoint {
	void setup();
	void destroy();
	void run(ImDrawList* dl);

	inline float color[4] = { 0.f, 0.39f, 1.f, 1.f };
	inline bool outline = true;
	inline bool shouldRun = false;
	inline bool enabled = false;
}