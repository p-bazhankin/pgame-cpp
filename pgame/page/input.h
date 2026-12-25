#pragma once

#include <raylib.h>
#include <functional>

namespace page {
	namespace input {
		typedef std::function<void()> InputCallback;

		struct Keybind
		{
			InputCallback
				press = nullptr,
				hold = nullptr,
				release = nullptr;
		};

		void bind(KeyboardKey key, Keybind bind);
		void bindPress(KeyboardKey key, InputCallback bind);
		void bindHold(KeyboardKey key, InputCallback bind);
		void bindRelease(KeyboardKey key, InputCallback bind);
		inline void bind(KeyboardKey key, InputCallback press, InputCallback hold, InputCallback release) {
			bind(key, { press, hold, release });
		}
		inline void unbind(KeyboardKey key) {
			bind(key, { nullptr, nullptr, nullptr });
		}

		void execInput();
	}
}