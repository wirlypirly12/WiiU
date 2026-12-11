#include "auto_rush.h"
#include "../globals.h"



 
 
 
 
 
 

bool isInputting = false;
Vec3 MoveToPoint;


void rushing::run() {

	if (!enabled) 
	{
		return;
	}

	RBX::Player carrier = globals::Players.getCarrier();
	if (carrier.isNil) 
	{
		return;
	}


	Vec3 carrierPos = carrier.getRootPart().getPosition();
	Vec3 carrierDirection = carrier.getMoveDirection();

	Vec3 moveTo = carrierPos;
	if (carrierDirection.length() > 1)
		 
	
	MoveToPoint = moveTo;

	if (globals::LocalPlayer.isMoving())
	{
		return;
	}

	info("moving");

	 
}



void rushing::setup() {
	if (shouldRun)
		return;

	shouldRun = true;
	std::thread([&]() {
		while (shouldRun) {
			run();
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}).detach();
}

void rushing::destroy() {
	if (!shouldRun)
		return;
	shouldRun = false;
}