// Tests pointer events driving the game, using synthetic SDL events.
#include <cassert>
#include <iostream>
#include "SDL.h"
#include "SDL_image.h"
#include "SDL_ttf.h"
#include "Display.H"
#include "PNP.H"
#include "Controls.H"

static void push_window_event(int what) {
	SDL_Event e;
	SDL_zero(e);
	e.type = SDL_WINDOWEVENT;
	e.window.event = what;
	SDL_PushEvent(&e);
}

static void push_mouse(Uint32 type, int x, int y, Uint32 motionState = SDL_BUTTON_LMASK) {
	SDL_Event e;
	SDL_zero(e);
	e.type = type;
	if(type == SDL_MOUSEMOTION) {
		e.motion.x = x; e.motion.y = y; e.motion.state = motionState;
	} else {
		e.button.button = SDL_BUTTON_LEFT;
		e.button.state = (type == SDL_MOUSEBUTTONDOWN) ? SDL_PRESSED : SDL_RELEASED;
		e.button.x = x; e.button.y = y;
	}
	SDL_PushEvent(&e);
}

static void tap(PNP &pnp, int x, int y) {
	push_mouse(SDL_MOUSEBUTTONDOWN, x, y);
	push_mouse(SDL_MOUSEBUTTONUP, x, y);
	pnp.frame();
}

static void run_frames(PNP &pnp, int n) {
	for(int i = 0; i < n; ++i) {
		SDL_Delay(10);
		pnp.frame();
	}
}

static void center(const ButtonRect &r, int &x, int &y) {
	x = r.x + r.w / 2;
	y = r.y + r.h / 2;
}

int main() {
	SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER);
	IMG_Init(IMG_INIT_JPG);
	TTF_Init();
	Display display(800, 600);
	int bx, by;

	{ // tapping_field_starts_game
		PNP pnp(display);
		assert(pnp.isPaused());
		tap(pnp, 400, 300);
		assert(!pnp.isPaused());
	}
	{ // pause_button_pauses_and_play_resumes
		PNP pnp(display);
		tap(pnp, 400, 300);
		center(Controls::pauseButton(), bx, by);
		tap(pnp, bx, by);
		assert(pnp.isPaused());
		tap(pnp, bx, by);
		assert(!pnp.isPaused());
	}
	{ // difficulty_button_toggles_level
		PNP pnp(display);
		center(Controls::difficultyButton(), bx, by);
		assert(pnp.difficultyLevel() == 0);
		tap(pnp, bx, by);
		assert(pnp.difficultyLevel() == 1);
		tap(pnp, bx, by);
		assert(pnp.difficultyLevel() == 0);
	}
	{ // button_press_does_not_start_a_drag
		PNP pnp(display);
		tap(pnp, 400, 300);                       // start playing
		double y0 = pnp.playerPaddleY();
		center(Controls::difficultyButton(), bx, by);
		push_mouse(SDL_MOUSEBUTTONDOWN, bx, by);  // held, never released
		run_frames(pnp, 10);
		assert(pnp.playerPaddleY() == y0);
	}
	{ // dragging_moves_paddle_and_focus_loss_stops_it
		PNP pnp(display);
		double y0 = pnp.playerPaddleY();
		push_mouse(SDL_MOUSEBUTTONDOWN, 100, 590);
		run_frames(pnp, 10);
		double y1 = pnp.playerPaddleY();
		assert(y1 > y0);
		SDL_Event e;
		SDL_zero(e);
		e.type = SDL_WINDOWEVENT;
		e.window.event = SDL_WINDOWEVENT_FOCUS_LOST;
		SDL_PushEvent(&e);
		pnp.frame();
		double y2 = pnp.playerPaddleY();
		run_frames(pnp, 10);
		assert(pnp.playerPaddleY() == y2);
	}

	{ // focus_loss_and_hidden_pause_a_running_game
		PNP pnp(display);
		tap(pnp, 400, 300);
		assert(!pnp.isPaused());
		push_window_event(SDL_WINDOWEVENT_FOCUS_LOST);
		pnp.frame();
		assert(pnp.isPaused());
		tap(pnp, 400, 300);
		assert(!pnp.isPaused());
		push_window_event(SDL_WINDOWEVENT_HIDDEN);
		pnp.frame();
		assert(pnp.isPaused());
	}
	{ // leave_does_not_cancel_a_drag
		PNP pnp(display);
		push_mouse(SDL_MOUSEBUTTONDOWN, 100, 590);
		run_frames(pnp, 5);
		push_window_event(SDL_WINDOWEVENT_LEAVE);
		pnp.frame();
		double y = pnp.playerPaddleY();
		run_frames(pnp, 10);
		assert(pnp.playerPaddleY() > y);
	}
	{ // motion_without_button_cancels_a_missed_release
		PNP pnp(display);
		push_mouse(SDL_MOUSEBUTTONDOWN, 100, 590);
		run_frames(pnp, 5);
		push_mouse(SDL_MOUSEMOTION, 100, 590, 0);
		pnp.frame();
		double y = pnp.playerPaddleY();
		run_frames(pnp, 10);
		assert(pnp.playerPaddleY() == y);
	}

	std::cout << "test_pointer OK" << std::endl;
	TTF_Quit();
	IMG_Quit();
	SDL_Quit();
	return 0;
}
