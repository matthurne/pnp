
/***************************************************************************
 *   Copyright (C) 2005 Matthew R. Hurne                                   *
 *                                                                         *
 *   This file is part of PNP.                                             *
 *                                                                         *
 *   PNP is free software; you can redistribute it and/or modify it under  *
 *   the terms of the GNU General Public License as published by the Free  *
 *   Software Foundation; either version 2 of the License, or (at your     *
 *   option) any later version.                                            *
 *                                                                         *
 *   PNP is distributed in the hope that it will be useful, but WITHOUT    *
 *   ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or *
 *   FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License *
 *   for more details.                                                     *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with PNP; if not, write to the Free Software Foundation, Inc.,  *                                    *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.             *
 ***************************************************************************/

/**
 * @mainpage PNP's Not Pong!
 *
 * @section Introduction
 *   Welcome to the API documentation for PNP.
 */

#include <iostream>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include "SDL.h"
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif
#include "SDL_image.h"
#include "SDL_ttf.h"
#include "Display.H"
#include "PNP.H"

using std::cerr;
using std::endl;

int main(int argc, char *argv[]) {
	// Optional "--frames N": run N frames and exit (used by the tests)
	int maxFrames = -1;
	for(int i = 1; i + 1 < argc; ++i) {
		if(std::strcmp(argv[i], "--frames") == 0) {
			maxFrames = std::atoi(argv[i + 1]);
		}
	}

	if( SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) < 0 ) {
		cerr << "Could not initialize SDL: " << SDL_GetError() << endl;
		return 1;
	}
	if( IMG_Init(IMG_INIT_JPG) == 0 ) {
		cerr << "Could not initialize SDL_image: " << IMG_GetError() << endl;
		SDL_Quit();
		return 1;
	}
	if( TTF_Init() < 0 ) {
		cerr << "Could not initialize SDL_ttf: " << TTF_GetError() << endl;
		IMG_Quit();
		SDL_Quit();
		return 1;
	}

#ifdef __EMSCRIPTEN__
	// The browser owns the loop: create the game on the heap (it must outlive
	// main()) and let it call frame() once per animation frame.  Quitting makes
	// no sense in a web page, so frame()'s return value is ignored.
	try {
		Display *display = new Display(800, 600);
		PNP *pnp = new PNP(*display);
		emscripten_set_main_loop_arg(
			[](void *arg) { static_cast<PNP*>(arg)->frame(); }, pnp, 0, 1);
	} catch(const std::exception &e) {
		cerr << e.what() << endl;
		return 1;
	}
	return 0;
#else
	int status = 0;
	try {
		Display display(800, 600);
		PNP pnp(display);
		SDL_ShowCursor(0);
		status = pnp.run(maxFrames);
	} catch(const std::exception &e) {
		cerr << e.what() << endl;
		status = 1;
	}

	TTF_Quit();
	IMG_Quit();
	SDL_Quit();
	return status;
#endif
}
