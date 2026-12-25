#pragma once

#include <functional>
#include <vector>

#include <raylib.h>
#include <raymath.h>

namespace page {
	namespace engine {
		class GameObject {
		public:
			typedef std::function<void(GameObject&)> GameObjectAction;

			Vector2 pos;
			Vector2 vel;
			std::vector<GameObjectAction> update_actions;

			void update();

			GameObject(Vector2 position, Vector2 velocity) :
				pos{ position },
				vel{ velocity },
				update_actions{} {
			}
			GameObject() : GameObject({ 0, 0 }, { 0, 0 }) { }
			~GameObject() {
				update_actions.~vector();
			}
		};
	}
}