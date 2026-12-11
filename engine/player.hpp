#pragma once
#include "instance.hpp"
 


namespace RBX {
	class Player : public Instance {
		bool IsMovingb = false;

	public:
		Player() = default;

		Player(uintptr_t address, mem* memory) : Instance(address, memory) {}

		int64_t getUserId() const {
			return memory->read<int64_t>(address + Offsets::Player::UserId);
		}

		Vec3 getMoveDirection() const {
			Instance humanoid = getHumanoid();
			return memory->read<Vec3>(humanoid + Offsets::Humanoid::MoveDirection);
		}

		float getWalkSpeed() const {
			Instance humanoid = getHumanoid();
			if (humanoid.isNil)
				return FLT_MAX;

			return memory->read<float>(humanoid + Offsets::Humanoid::Walkspeed);
		}

		bool setWalkSpeed(float ws) const {
			Instance humanoid = getHumanoid();
			if (humanoid.isNil)
				return false;

			memory->write<float>(humanoid + Offsets::Humanoid::Walkspeed, ws);
			memory->write<float>(humanoid + Offsets::Humanoid::WalkspeedCheck, ws);

			return true;
		}


		 



		bool isDead() const {
			Instance humanoid = getHumanoid();
			if (humanoid.isNil)
				return true;

			float health = memory->read<float>(humanoid + Offsets::Humanoid::Health);
			return health <= 0.f;
		}

		bool is_dead() const
		{
			return isDead();
		}

		bool isMoving() const
		{
			return this->IsMovingb;
		}

        void moveTo(Vec3* position) 
		{
			uintptr_t Address = address;
			Instance Character = getCharacter();
			RBX::Instance Humanoid = getHumanoid();

			auto ExecuteMove = [this, Humanoid, position]()
				{
					
					while (true)
					{
						this->IsMovingb = true;
						Vec3 CurrentPos = getRootPart().getPosition();
						if (abs(CurrentPos.x - position->x) <= 1.f && abs(CurrentPos.z - position->z) <= 1.f)
						{
							info("brake");
							this->IsMovingb = false;
							break;
						}
						memory->write<Vec3>(Humanoid + Offsets::Humanoid::MoveToPoint, *position);
						memory->write<bool>(Humanoid + Offsets::Humanoid::IsWalking, true);
					}
				};
			
			std::thread(ExecuteMove).detach();
        }


		Instance getPlayerGui() const {
			Instance playerGui = findFirstChild("PlayerGui");
			return playerGui;
		}

		Instance getHumanoid() const {
			Instance pChar = getCharacter();
			if (pChar.isNil)
				return {};

			return pChar.findFirstChildOfClass("Humanoid");
		}

		bool inAir() const
		{
			return memory->read<int>(getHumanoid() + Offsets::Humanoid::FloorMaterial) == 1792;
		}

		Instance getTeam() const {
			uintptr_t team = memory->read<uintptr_t>(address + Offsets::Player::Team);
			return Instance(team, memory);
		}

		Instance getCharacter() const {
			uintptr_t model = memory->read<uintptr_t>(address + Offsets::Player::ModelInstance);
			return Instance(model, memory);
		}

		Instance get_character() const
		{
			return getCharacter();
		}

		BasePart getRootPart() const {
			Instance humanoid = getHumanoid();
			uintptr_t rootPart = memory->read<uintptr_t>(humanoid + Offsets::Humanoid::HumanoidRootPart);

			return BasePart(rootPart, memory);
		}

		BasePart get_root_part() const
		{
			return getRootPart();
		}
	};
}
