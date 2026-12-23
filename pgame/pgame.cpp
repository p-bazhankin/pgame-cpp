#include <raylib.h>
#include <raymath.h>
#include <vector>
#include <map>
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
		inline void bind(KeyboardKey key, InputCallback press, InputCallback hold, InputCallback release) {
			bind(key, { press, hold, release });
		}
		inline void unbind(KeyboardKey key) {
			bind(key, { nullptr, nullptr, nullptr });
		}

		void execInput() {
			for (auto &kf : keybinds) {
				KeyboardKey k = kf.first;
				Keybind f = kf.second;
				if (f.press && IsKeyPressed(k)) f.press();
				else if (f.hold && IsKeyDown(k)) f.hold();
				else if (f.release && IsKeyReleased(k)) f.release();
			}
		}
	}
	namespace engine {
		class GameObject
		{
		public:
			typedef std::function<void(GameObject&)> GameObjectAction;

			Vector2 pos;
			Vector2 vel;
			std::vector<GameObjectAction> update_actions;
			
			void update() {
				for (auto& f : update_actions) {
					if (f) ((GameObjectAction)f)(*this);
				}
				pos.x += vel.x * GetFrameTime();
				pos.y += vel.y * GetFrameTime();
			}

			GameObject(Vector2 position, Vector2 velocity) :
				pos { position },
				vel { velocity },
				update_actions { } { }
			GameObject() : GameObject({ 0, 0 }, { 0, 0 }) { }
			~GameObject() {
				update_actions.~vector();
			}
		};

		class PhysObject : public GameObject {
		public:
			Vector2 size;
			
			using GameObject::GameObject;
			PhysObject(Vector2 position, Vector2 velocity, Vector2 size) :
				GameObject(position, velocity),
				size { size } { }
			PhysObject() : PhysObject({ 0, 0 }, { 0, 0 }, { 0, 0 }) { }
		};
	}
}

using namespace std;
using namespace page;

enum MoveInput : uint8_t {
	STILL  = 0b0000,
	UP    = 0b0001,
	DOWN  = 0b0010,
	LEFT  = 0b0100,
	RIGHT = 0b1000,
};

int main()
{
	InitWindow(640, 480, "PGame");
	uint8_t move = STILL;
	float speed = 64;
	input::bind(KEY_W, [&move]() { move |= UP; }, nullptr, [&move]() { move &= (~UP); });
	input::bind(KEY_A, [&move]() { move |= LEFT; }, nullptr, [&move]() { move &= (~LEFT); });
	input::bind(KEY_S, [&move]() { move |= DOWN; }, nullptr, [&move]() { move &= (~DOWN); });
	input::bind(KEY_D, [&move]() { move |= RIGHT; }, nullptr, [&move]() { move &= (~RIGHT); });
	engine::PhysObject plr({ 320, 200 }, { 0, 0 }, { 16, 16 });
	plr.update_actions.push_back([&move, &speed](engine::GameObject& plr) { 
		plr.vel = { 0, 0 };
		if (move & UP) plr.vel.y -= speed;
		if (move & DOWN) plr.vel.y += speed;
		if (move & LEFT) plr.vel.x -= speed;
		if (move & RIGHT) plr.vel.x += speed;
	});
	while (!WindowShouldClose()) {
		input::execInput();
		plr.update();
		BeginDrawing(); {
			ClearBackground(BLACK);
			DrawRectangle((int)(plr.pos.x - (plr.size.x / 2.f)), (int)(plr.pos.y - (plr.size.y / 2.f)), (int)(plr.size.x), (int)(plr.size.y), RAYWHITE);
		} EndDrawing();
	}
	CloseWindow();
	return 0;
}
