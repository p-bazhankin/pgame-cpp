#include "input.h"

#include <map>

namespace page {
	namespace input {
		std::map<KeyboardKey, Keybind> keybinds;

		void bind(KeyboardKey key, Keybind bind) {
			keybinds[key] = bind;
		}
		void bindPress(KeyboardKey key, InputCallback bind) {
			keybinds[key].press = bind;
		}
		void bindHold(KeyboardKey key, InputCallback bind) {
			keybinds[key].hold = bind;
		}
		void bindRelease(KeyboardKey key, InputCallback bind) {
			keybinds[key].release = bind;
		}

		void execInput() {
			for (auto& kf : keybinds) {
				KeyboardKey k = kf.first;
				Keybind f = kf.second;
				if (f.press && IsKeyPressed(k)) f.press();
				else if (f.hold && IsKeyDown(k)) f.hold();
				else if (f.release && IsKeyReleased(k)) f.release();
			}
		}
	}
}