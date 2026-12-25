#include "GameObject.h"

#include <raylib.h>

namespace page {
	namespace engine {
		void GameObject::update() {
			for (auto& f : update_actions) {
				if (f) ((GameObjectAction)f)(*this);
			}
			pos.x += vel.x * GetFrameTime();
			pos.y += vel.y * GetFrameTime();
		}
	}
}