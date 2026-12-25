#pragma once 

#include "PhysObject.h"

#include <raylib.h>

namespace page {
	namespace engine {
		class Entity : public PhysObject {
		public:
			Color color;

			Entity(Vector2 position, Vector2 velocity, Vector2 size, physics::ColliderType type, Color color) :
				PhysObject(position, velocity, size, type),
				color{ color } {
			}
		};
	}
}