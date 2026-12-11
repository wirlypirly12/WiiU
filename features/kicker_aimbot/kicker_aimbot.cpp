#include "kicker_aimbot.h"
#include "../globals.h"

#include <algorithm>

int NumClicks = 0;

inline void PressKey(WORD vk)
{
	INPUT inputs[2]{};

	UINT scan = MapVirtualKey(vk, MAPVK_VK_TO_VSC);

	inputs[0].type = INPUT_KEYBOARD;
	inputs[0].ki.wVk = vk;
	inputs[0].ki.wScan = scan;
	inputs[0].ki.dwFlags = KEYEVENTF_SCANCODE;

	std::this_thread::sleep_for(
		std::chrono::milliseconds(25)
	);
	inputs[1].type = INPUT_KEYBOARD;
	inputs[1].ki.wVk = vk;
	inputs[1].ki.wScan = scan;
	inputs[1].ki.dwFlags =
		KEYEVENTF_SCANCODE |
		KEYEVENTF_KEYUP;

	SendInput(2, inputs, sizeof(INPUT));
}

void click() {
	INPUT inputs[2] = {};

	inputs[0].type = INPUT_MOUSE;
	inputs[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;

	inputs[1].type = INPUT_MOUSE;
	inputs[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;

	SendInput(2, inputs, sizeof(INPUT));

	std::this_thread::sleep_for(std::chrono::milliseconds(250));
}

int getAngle(RBX::Instance& playerGui) {
	RBX::Instance kickerCompanion = playerGui.findFirstChild("KickerCompanion");
	RBX::Instance AngleBtns = kickerCompanion.findFirstChild("AngleBtns");

	RBX::Instance angleText = AngleBtns.findFirstChild("TextLabel");

	std::string angleStr;
	for (int i = 0; i < 2; ++i) {
		char c = globals::Memory.read<uintptr_t>((angleText+Offsets::GuiObject::Text) + i);
		if (c == '\0')
			continue;
		angleStr.push_back(c);
	}

	return std::stof(angleStr);
}

float powerToScale(float power) {
	power = std::clamp(power, 69.f, 96.f);
	float t = (power - 69.f) / (96.f - 69.f);
	return 0.10f + (0.50f - 0.10f) * t;
}

float accuracyToScale(float accuracy) {
	accuracy = std::clamp(accuracy, 1.f, 100.f);
	float normalized = 1.f - (accuracy / 100.f);
	float offset = normalized * 0.051f;

	return 0.5f + offset;
}

void kicking::setup() {
	if (shouldRun)
		return;

	shouldRun = true;

	std::thread([&]() {
		while (shouldRun) {
			kicking::run();
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}).detach();
}

void kicking::destroy() {
	if (!shouldRun)
		return;

	shouldRun = false;
}

void kicking::run() {
	if (!globals::Memory.isFocused() || !enabled)
	{
		tt::sleep_for(milliseconds(500));
		return;
	}

	RBX::Instance playerGui = globals::LocalPlayer.getPlayerGui();
	if (playerGui.isNil)
		return;


	RBX::Instance KickerGui = playerGui.findFirstChild("KickerGui");
	if (KickerGui.isNil)
		return;

	RBX::Instance frame = KickerGui.findFirstChild("Frame");
	if (frame.isNil)
		return;

	RBX::Instance cursor = frame.findFirstChild("Cursor");
	if (cursor.isNil)
		return;

	UDim2 cursorPos = globals::Memory.read<UDim2>(cursor + Offsets::GuiObject::position);

	while (true) {
		int currAngle = getAngle(playerGui);

		if (currAngle == angle)
			break;

		if (currAngle < angle)
			PressKey('R');
		else
			PressKey('F');

		std::this_thread::sleep_for(std::chrono::milliseconds(25));
	}

	float xScale = cursorPos.XScale;
	if (NumClicks == 0 && xScale >= powerToScale(power)) {
		click();
		NumClicks++;
	}

	static float lastXScale = 0.f;

	float target = accuracyToScale(accuracy);
	info("acc: " << accuracy << " scale: " << target);
	info("power: " << power << " scale: " << powerToScale(power));
	if (NumClicks == 1 && lastXScale > target && xScale <= target) {
		click();
		NumClicks = 0;
	}

	lastXScale = xScale;
}