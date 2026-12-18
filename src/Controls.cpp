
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

#include "Controls.H"

namespace {
	const int FIELD_HEIGHT = 600;
	const double DEAD_ZONE = 4.0;
}

Controls::Controls() : m_Dragging(false), m_TargetY(0) {
}

ButtonRect Controls::difficultyButton() {
	ButtonRect r = { 285, 8, 110, 48 };
	return r;
}

ButtonRect Controls::pauseButton() {
	ButtonRect r = { 405, 8, 110, 48 };
	return r;
}

Action Controls::pointerDown(int x, int y, bool paused) {
	if(difficultyButton().contains(x, y)) {
		return ActionToggleDifficulty;
	}
	if(pauseButton().contains(x, y)) {
		return ActionTogglePause;
	}
	m_Dragging = true;
	pointerMove(x, y);
	return paused ? ActionResume : ActionNone;
}

void Controls::pointerMove(int, int y) {
	if(!m_Dragging) {
		return;
	}
	if(y < 0) y = 0;
	if(y > FIELD_HEIGHT) y = FIELD_HEIGHT;
	m_TargetY = y;
}

void Controls::pointerUp() {
	m_Dragging = false;
}

void Controls::cancel() {
	m_Dragging = false;
}

int Controls::paddleDirection(double paddleY, bool upKey, bool downKey) const {
	if(upKey || downKey) {
		if(upKey && downKey) return 0;
		return upKey ? -1 : 1;
	}
	if(!m_Dragging) {
		return 0;
	}
	double diff = m_TargetY - paddleY;
	if(diff > DEAD_ZONE) return 1;
	if(diff < -DEAD_ZONE) return -1;
	return 0;
}
