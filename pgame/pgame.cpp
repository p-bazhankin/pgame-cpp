#include <raylib.h>
#include <raymath.h>
#include "page/input.h"
#include "page/engine/Entity.h"

using namespace std;
using namespace page;

enum MoveInput : uint8_t {
	STILL = 0b0000,
	UP = 0b0001,
	DOWN = 0b0010,
	LEFT = 0b0100,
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
	engine::Entity plr({ 320, 200 }, { 0, 0 }, { 16, 16 }, engine::physics::COLLIDER_PHYSICS, RAYWHITE);
	plr.update_actions.push_back([&move, &speed](engine::GameObject& plr) { 
		plr.vel = { 0, 0 };
		if (move & UP) plr.vel.y -= speed;
		if (move & DOWN) plr.vel.y += speed;
		if (move & LEFT) plr.vel.x -= speed;
		if (move & RIGHT) plr.vel.x += speed;
		engine::Entity& plr_ent = (engine::Entity&)plr;
		if (plr.vel.x > 0) plr_ent.color = RED;
		else if (plr.vel.x < 0) plr_ent.color = BLUE;
		else plr_ent.color = RAYWHITE;
	});
	while (!WindowShouldClose()) {
		input::execInput();
		plr.update();
		BeginDrawing(); {
			ClearBackground(BLACK);
			DrawRectangle((int)(plr.pos.x - (plr.size.x / 2.f)), (int)(plr.pos.y - (plr.size.y / 2.f)), (int)(plr.size.x), (int)(plr.size.y), plr.color);
		} EndDrawing();
	}
	CloseWindow();
	return 0;
}
