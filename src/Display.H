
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

#ifndef GUARD_DISPLAY_H
#define GUARD_DISPLAY_H

#include "SDL.h"

/**
 * Owns the window, renderer and the fixed-size offscreen surface the game
 * draws into.  present() uploads that surface to the window, scaled (with
 * letterboxing) to whatever size the window currently has.
 */
class Display {
	public:
		Display(int width, int height);
		~Display();

		SDL_Surface* surface() { return m_Surface; }
		void present();

	private:
		Display(const Display&);
		Display& operator=(const Display&);

		SDL_Window *m_Window;
		SDL_Renderer *m_Renderer;
		SDL_Texture *m_Texture;
		SDL_Surface *m_Surface;
};

/**
 * Frees `s` and returns a copy converted to the game's pixel format
 * (RGB888), preserving any color key.  Throws std::runtime_error if `s` is
 * null (e.g. the image failed to load).
 */
SDL_Surface* toGameFormat(SDL_Surface *s);

#endif
