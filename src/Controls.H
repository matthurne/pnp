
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

#ifndef GUARD_CONTROLS_H
#define GUARD_CONTROLS_H

/**
 * Turns pointer (mouse/touch) and keyboard state into game actions.  It has no
 * SDL dependency; all coordinates are game pixels (0..800 x 0..600).
 */

struct ButtonRect {
	int x, y, w, h;
	bool contains(int px, int py) const {
		return px >= x && px < x + w && py >= y && py < y + h;
	}
};

enum Action {
	ActionNone,
	ActionResume,
	ActionTogglePause,
	ActionToggleDifficulty
};

class Controls {
	public:
		Controls();

		static ButtonRect difficultyButton();
		static ButtonRect pauseButton();

		/** A press: on a button returns its action (no drag); elsewhere starts
		 *  a drag and returns ActionResume if the game is paused. */
		Action pointerDown(int x, int y, bool paused);
		void pointerMove(int x, int y);
		void pointerUp();
		/** Abort a drag (touch cancel, focus loss, pointer left the window). */
		void cancel();
		bool dragging() const { return m_Dragging; }

		/** -1 = move up, +1 = move down, 0 = stop.  Keys win over the pointer. */
		int paddleDirection(double paddleY, bool upKey, bool downKey) const;

	private:
		bool m_Dragging;
		int m_TargetY;
};

#endif
