#pragma once
#include <string>
#include <map>

static struct LeadOffsets {
	float x, y;
	float& operator[](int i) { return i == 0 ? x : y; }
	float  operator[](int i) const { return i == 0 ? x : y; }
};



namespace qba
{

	inline std::map<std::string, LeadOffsets> leads ={
		{ "Dime",   { 3.f,  1.0f } },   
		{ "Dive",   { 4.f, -0.5f } },   
		{ "Bullet", { 3.f,  0.f  } },   
		{ "Jump",   { 0.f,  2.5f } },   
		{ "Fit",    { 6.f,  1.0f } },   
	};

	inline bool running = false;
	inline bool TargetLocked = false;
	inline bool pending = false;
	inline bool RequireLock = false;
	inline bool EnsureAccuracy = false;
	inline float wanted_angle = 45.f;
	inline bool SmartPassing = false;
	inline bool AutoThrowType = false;
	inline bool AntiOOB = false;
	inline bool QBAPlusMode = false;
	inline float AntiOOBxTolerance = 10;
	inline float AntiOOBzTolerance = 10;

	inline bool enabled = false;
	inline bool visualizer = true;
	inline bool autoAngle = false;
	inline std::string AimMode = "Camera";
	inline float maunal_mode_out_color[4] = { 1.f, 1.f, 1.f, 1.f };
	inline float manual_mode_dot_color[4] = { 1.f, 0.f, 0.f, 1.f };
	inline float mouse_threshold = 10.f;

	void run();
	void destroy();
	void setup();
	void next_mode();
	void set_mode(std::string mode);
	void render(void* vDrawList);
}