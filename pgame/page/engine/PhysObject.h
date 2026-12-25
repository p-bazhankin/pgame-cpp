#pragma once

#include "GameObject.h"
#include "physics/Collider.h"

namespace page {
	namespace engine {
		class PhysObject : public GameObject {
		public:
			Vector2 size;
			physics::Collider collider;

			PhysObject(Vector2 position, Vector2 velocity, Vector2 size, physics::ColliderType type) :
				GameObject(position, velocity),
				size{ size },
				collider{ type } {
			}
		};
	}
}