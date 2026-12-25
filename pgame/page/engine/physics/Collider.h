#pragma once

#include <functional>
#include <vector>

namespace page {
	namespace engine {
		namespace physics {
			enum ColliderType {
				COLLIDER_PHYSICS,
				COLLIDER_TRIGGER,
				COLLIDER_STATIC,
			};
			enum ColliderShape {
				COLLIDER_RECT,
				COLLIDER_CIRLE
			};

			class Collider {
			public:
				ColliderType type;
				ColliderShape shape;

				void on_collide(Collider& other);

				Collider(ColliderType type) :
					type{ type } {
				}
			};
		}
	}
}