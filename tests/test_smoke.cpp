// Smoke tests: the game runs headless, and missing assets fail cleanly.
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <unistd.h>
#include "SDL.h"
#include "SDL_image.h"
#include "SDL_ttf.h"
#include "Display.H"
#include "PNP.H"

int main() {
	SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER);
	IMG_Init(IMG_INIT_JPG);
	TTF_Init();

	// game_runs_60_frames
	{
		Display display(800, 600);
		PNP pnp(display);
		assert(pnp.run(60) == 0);
	}

	// missing_assets_throw
	{
		char cwd[4096];
		assert(getcwd(cwd, sizeof cwd));
		assert(chdir("/tmp") == 0);
		bool threw = false;
		try {
			Display display(800, 600);
			PNP pnp(display);
		} catch (const std::runtime_error &e) {
			threw = true;
			std::cerr << "expected error: " << e.what() << std::endl;
		}
		assert(chdir(cwd) == 0);
		assert(threw);
	}

	std::cout << "test_smoke OK" << std::endl;
	TTF_Quit();
	IMG_Quit();
	SDL_Quit();
	return 0;
}
