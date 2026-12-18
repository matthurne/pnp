// Pure logic for the touch joystick (see shell.html for the UI wiring).
// Works under node (module.exports) and in the browser (window.PNPJoystick).
(function (root) {
	'use strict';

	var DEAD_ZONE = 0.15;  // fraction of the track half-height

	function clampKnob(offset, halfHeight) {
		return Math.max(-halfHeight, Math.min(halfHeight, offset));
	}

	// -1 = up (negative offset), +1 = down, 0 inside the dead zone
	function direction(offset, halfHeight) {
		if (Math.abs(offset) <= DEAD_ZONE * halfHeight) return 0;
		return offset < 0 ? -1 : 1;
	}

	// Turns directions into keydown/keyup calls, emitting only on change and
	// always lifting the old key before pressing the new one.
	function createKeyHolder(dispatch) {
		var held = null;
		function set(dir) {
			var next = dir < 0 ? 'ArrowUp' : dir > 0 ? 'ArrowDown' : null;
			if (next === held) return;
			if (held) dispatch('keyup', held);
			held = next;
			if (held) dispatch('keydown', held);
		}
		return { set: set, release: function () { set(0); } };
	}

	var api = { clampKnob: clampKnob, direction: direction, createKeyHolder: createKeyHolder };
	if (typeof module !== 'undefined' && module.exports) module.exports = api;
	else root.PNPJoystick = api;
})(typeof window !== 'undefined' ? window : this);
