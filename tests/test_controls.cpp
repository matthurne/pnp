// Tests for pointer/keyboard control logic (no SDL needed).
#include <cassert>
#include <iostream>
#include "Controls.H"

static void press_on_pause_button_toggles_pause_and_does_not_drag() {
	Controls c;
	assert(c.pointerDown(450, 30, true) == ActionTogglePause);
	assert(!c.dragging());
}

static void press_on_difficulty_button_toggles_difficulty() {
	Controls c;
	assert(c.pointerDown(340, 30, false) == ActionToggleDifficulty);
	assert(!c.dragging());
}

static void press_on_field_while_paused_resumes_and_drags() {
	Controls c;
	assert(c.pointerDown(100, 300, true) == ActionResume);
	assert(c.dragging());
	Controls d;
	assert(d.pointerDown(100, 300, false) == ActionNone);
	assert(d.dragging());
}

static void drag_above_paddle_moves_up_below_moves_down_near_stops() {
	Controls c;
	c.pointerDown(100, 100, false);
	assert(c.paddleDirection(300, false, false) == -1);
	c.pointerMove(100, 500);
	assert(c.paddleDirection(300, false, false) == +1);
	c.pointerMove(100, 302);
	assert(c.paddleDirection(300, false, false) == 0);
}

static void pointer_outside_field_is_clamped() {
	Controls c;
	c.pointerDown(100, 300, false);
	c.pointerMove(100, -50);
	assert(c.paddleDirection(0, false, false) == 0);
	assert(c.paddleDirection(100, false, false) == -1);
	c.pointerMove(100, 900);
	assert(c.paddleDirection(600, false, false) == 0);
	assert(c.paddleDirection(500, false, false) == +1);
}

static void pointer_up_and_cancel_stop_paddle() {
	Controls c;
	c.pointerDown(100, 100, false);
	c.pointerUp();
	assert(!c.dragging());
	assert(c.paddleDirection(300, false, false) == 0);
	Controls d;
	d.pointerDown(100, 100, false);
	d.cancel();
	assert(!d.dragging());
	assert(d.paddleDirection(300, false, false) == 0);
}

static void pointer_move_without_drag_is_ignored() {
	Controls c;
	c.pointerMove(100, 100);
	assert(!c.dragging());
	assert(c.paddleDirection(300, false, false) == 0);
}

static void keyboard_wins_over_pointer() {
	Controls c;
	c.pointerDown(100, 500, false);
	assert(c.paddleDirection(300, true, false) == -1);
	assert(c.paddleDirection(300, false, true) == +1);
	assert(c.paddleDirection(300, true, true) == 0);
	assert(c.paddleDirection(300, false, false) == +1);
}

int main() {
	press_on_pause_button_toggles_pause_and_does_not_drag();
	press_on_difficulty_button_toggles_difficulty();
	press_on_field_while_paused_resumes_and_drags();
	drag_above_paddle_moves_up_below_moves_down_near_stops();
	pointer_outside_field_is_clamped();
	pointer_up_and_cancel_stop_paddle();
	pointer_move_without_drag_is_ignored();
	keyboard_wins_over_pointer();
	std::cout << "test_controls OK" << std::endl;
	return 0;
}
