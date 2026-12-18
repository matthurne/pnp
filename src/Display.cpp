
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

#include <stdexcept>
#include <string>
#include "SDL_image.h"
#include "Display.H"

Display::Display(int width, int height)
:
m_Window(0),
m_Renderer(0),
m_Texture(0),
m_Surface(0)
{
	m_Window = SDL_CreateWindow("PNP's Not Pong",
								SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
								width, height,
								SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
	if(!m_Window) {
		throw std::runtime_error(std::string("Could not create window: ") + SDL_GetError());
	}
	m_Renderer = SDL_CreateRenderer(m_Window, -1, SDL_RENDERER_PRESENTVSYNC);
	if(!m_Renderer) {
		// Fall back to whatever renderer is available (e.g. headless drivers).
		m_Renderer = SDL_CreateRenderer(m_Window, -1, 0);
	}
	if(!m_Renderer) {
		SDL_DestroyWindow(m_Window);
		throw std::runtime_error(std::string("Could not create renderer: ") + SDL_GetError());
	}
	SDL_RenderSetLogicalSize(m_Renderer, width, height);
	m_Texture = SDL_CreateTexture(m_Renderer, SDL_PIXELFORMAT_RGB888,
								  SDL_TEXTUREACCESS_STREAMING, width, height);
	m_Surface = SDL_CreateRGBSurfaceWithFormat(0, width, height, 32, SDL_PIXELFORMAT_RGB888);
	if(!m_Texture || !m_Surface) {
		std::string msg = std::string("Could not create display buffers: ") + SDL_GetError();
		if(m_Texture) SDL_DestroyTexture(m_Texture);
		if(m_Surface) SDL_FreeSurface(m_Surface);
		SDL_DestroyRenderer(m_Renderer);
		SDL_DestroyWindow(m_Window);
		throw std::runtime_error(msg);
	}
}

Display::~Display() {
	SDL_FreeSurface(m_Surface);
	SDL_DestroyTexture(m_Texture);
	SDL_DestroyRenderer(m_Renderer);
	SDL_DestroyWindow(m_Window);
}

void Display::present() {
	SDL_UpdateTexture(m_Texture, 0, m_Surface->pixels, m_Surface->pitch);
	SDL_RenderClear(m_Renderer);
	SDL_RenderCopy(m_Renderer, m_Texture, 0, 0);
	SDL_RenderPresent(m_Renderer);
}

SDL_Surface* toGameFormat(SDL_Surface *s) {
	if(!s) {
		throw std::runtime_error(std::string("Could not load image: ") + IMG_GetError());
	}
	SDL_Surface *converted = SDL_ConvertSurfaceFormat(s, SDL_PIXELFORMAT_RGB888, 0);
	SDL_FreeSurface(s);
	if(!converted) {
		throw std::runtime_error(std::string("Could not convert image: ") + SDL_GetError());
	}
	return converted;
}
