#pragma once
namespace bighead
{
	inline bool enabled = false;
	inline bool running = false;
	inline bool visualize = false;
	inline float Size = 30.f;
	inline bool outline = true;
	inline bool aircheck = true;

	inline float color[4] = { 1.f, 1.f, 1.f, 1.f };
	void run();
	void setup();
	void destroy();
	void render(void*);
}