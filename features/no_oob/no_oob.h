#pragma once

namespace oob {
	void run();
	void setup();
	void destroy();

	inline bool shouldRun = false;
	inline bool enabled = false;
}