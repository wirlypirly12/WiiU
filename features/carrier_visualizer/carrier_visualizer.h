#pragma once

namespace cv
{
	inline bool enabled = false;
	inline bool should_run = false;

	inline float line_color[4] = { 1.f, 0.f, 0.f, 1.f };
	inline float dot_color[4] = { 1.f, 0.f, 0.f, 1.f };


	void run();
	void setup();
	void render(void*);
	void destroy();
}