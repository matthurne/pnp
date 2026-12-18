// Tests for sprite collision and color-key transparency after the SDL2 port.
#include <cassert>
#include <iostream>
#include "SDL.h"
#include "Display.H"
#include "Sprite.H"
#include "SpriteBase.H"

int main() {
	SDL_Init(SDL_INIT_VIDEO);
	Display display(800, 600);
	SpriteBase paddleBase("data/paddle");
	SpriteBase ballBase("data/ball");
	Sprite paddle(&paddleBase, display.surface());
	Sprite ball(&ballBase, display.surface());

	// ball_and_paddle_collide_only_when_overlapping
	paddle.setPosition(15, 300);
	ball.setPosition(15, 300);
	assert(ball.collision(paddle));
	ball.setPosition(400, 300);
	assert(!ball.collision(paddle));

	// bitmask_treats_color_keyed_pixels_as_transparent
	// ball.gif is 16x16 with a red (255,0,0) transparent background: the corner
	// is transparent, the center is solid.
	Bitmask &mask = const_cast<Bitmask&>(ballBase.getFrame(0).getBitmask());
	assert(!mask.getBit(0, 0));
	assert(mask.getBit(8, 8));

	std::cout << "test_collision OK" << std::endl;
	SDL_Quit();
	return 0;
}
