// Unit tests for the joystick logic (run with node).
const assert = require('assert');
const J = require('../web/joystick.js');

function recorder() {
	const events = [];
	return { events, dispatch: (type, key) => events.push([type, key]) };
}

// direction_uses_dead_zone
assert.strictEqual(J.direction(-50, 100), -1);
assert.strictEqual(J.direction(50, 100), 1);
assert.strictEqual(J.direction(5, 100), 0);
assert.strictEqual(J.direction(10, 100), 0);
assert.strictEqual(J.direction(11, 100), 1);
assert.strictEqual(J.direction(-11, 100), -1);

// clamp_limits_to_track
assert.strictEqual(J.clampKnob(250, 100), 100);
assert.strictEqual(J.clampKnob(-250, 100), -100);
assert.strictEqual(J.clampKnob(30, 100), 30);
assert.strictEqual(J.direction(J.clampKnob(9999, 100), 100), 1);
assert.strictEqual(J.direction(J.clampKnob(-9999, 100), 100), -1);

// key_holder_emits_only_on_change
{
	const r = recorder();
	const h = J.createKeyHolder(r.dispatch);
	h.set(-1); h.set(-1);
	assert.deepStrictEqual(r.events, [['keydown', 'ArrowUp']]);
}

// key_holder_switches_without_overlap
{
	const r = recorder();
	const h = J.createKeyHolder(r.dispatch);
	h.set(-1); h.set(1);
	assert.deepStrictEqual(r.events, [['keydown', 'ArrowUp'], ['keyup', 'ArrowUp'], ['keydown', 'ArrowDown']]);
}

// release_lifts_held_key_and_is_idempotent
{
	const r = recorder();
	const h = J.createKeyHolder(r.dispatch);
	h.set(1); h.release(); h.release();
	assert.deepStrictEqual(r.events, [['keydown', 'ArrowDown'], ['keyup', 'ArrowDown']]);
	const r2 = recorder();
	J.createKeyHolder(r2.dispatch).release();
	assert.deepStrictEqual(r2.events, []);
}

console.log('test_joystick OK');
