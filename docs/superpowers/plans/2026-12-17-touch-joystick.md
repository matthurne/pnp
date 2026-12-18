# Touch Joystick Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add a thumb joystick, outside the playing field, to the web build for touch devices.

**Architecture:** A small dependency-free JS module (`web/joystick.js`) holds the pure logic (direction from knob offset, clamping, a key holder that turns directions into keydown/keyup calls) and is unit-tested with node. `web/shell.html` adds the markup, CSS and Pointer Event wiring, and dispatches synthetic `KeyboardEvent`s on `window` so the unchanged C++ game sees ArrowUp/ArrowDown.

**Tech Stack:** Plain JS/CSS in the Emscripten shell page, node (assert) for tests, CMake/CTest.

**Spec:** `docs/superpowers/specs/2026-12-17-touch-joystick-design.md`

## Global Constraints

- No C++ or native-build changes; paddle speed and all gameplay unchanged.
- Joystick shown only when `@media (pointer: coarse)`; desktop browsers look exactly as before.
- Landscape: joystick in a reserved column at the left, the canvas never overlapped. Portrait: joystick below the field, at the left (canvas aligned to the top).
- Canvas keeps 4:3 aspect; page must not scroll or zoom (`touch-action: none`).
- Keys emitted: `ArrowUp` / `ArrowDown` (`key`, `code`, `keyCode` 38/40), dispatched on `window` (SDL's Emscripten backend listens there).
- Existing tap-to-start, Pause and Easy/Hard buttons, and drag-on-field stay as they are.
- Dead zone: knob offset must exceed 25% of the track half-height to count as a direction.

## Review Focus

1. Touch cancelled, pointer capture lost, tab hidden or window blurred while held: the key is released (no stuck paddle). (Task 1 `release`, Task 2 wiring)
2. Dragging from up to down in one gesture: ArrowUp keyup is emitted before ArrowDown keydown (the game treats both held as "stop"). (Task 1)
3. Finger slides far past the track (any direction): the knob clamps and the direction stays +1/-1. (Task 1)
4. Second finger while holding the joystick (e.g. tapping Pause on the canvas, or a second touch on the knob): the joystick neither releases nor jumps; only the first pointer controls it. (Task 2)
5. Joystick absent and inert with a mouse on desktop; does not overlap the canvas on a 4:3 landscape tablet. (Task 2)

---

### Task 1: Joystick logic module

**Files:**
- Create: `web/joystick.js`, `tests/test_joystick.js`
- Modify: `tests/CMakeLists.txt` (register the node test when `node` is found)

**Interfaces:**
- Produces (`web/joystick.js`, UMD-style: `module.exports` under node, `window.PNPJoystick` in the browser):
  - `clampKnob(offset: number, halfHeight: number): number` — clamps to `[-halfHeight, halfHeight]`.
  - `direction(offset: number, halfHeight: number): -1 | 0 | 1` — -1 = up (negative offset), +1 = down; 0 while `|offset| <= 0.25 * halfHeight`.
  - `createKeyHolder(dispatch: (type: 'keydown' | 'keyup', key: 'ArrowUp' | 'ArrowDown') => void): { set(dir: -1|0|1): void, release(): void }` — `set` emits only on change: first `keyup` of the previously held key, then `keydown` of the new one; `release()` is `set(0)`.

- [ ] **Step 1: Write failing tests** in `tests/test_joystick.js` (node `assert`, require `../web/joystick.js`):
  - `direction_uses_dead_zone`: `direction(-50,100) === -1`, `direction(50,100) === 1`, `direction(10,100) === 0`, `direction(25,100) === 0`, `direction(26,100) === 1`.
  - `clamp_limits_to_track`: `clampKnob(250,100) === 100`, `clampKnob(-250,100) === -100`, `clampKnob(30,100) === 30`; and a far-off offset still gives `direction(clampKnob(9999,100),100) === 1`.
  - `key_holder_emits_only_on_change`: calls `set(-1); set(-1);` → exactly `[['keydown','ArrowUp']]`.
  - `key_holder_switches_without_overlap`: `set(-1); set(1);` → `[['keydown','ArrowUp'],['keyup','ArrowUp'],['keydown','ArrowDown']]`.
  - `release_lifts_held_key_and_is_idempotent`: `set(1); release(); release();` → `[['keydown','ArrowDown'],['keyup','ArrowDown']]`; `release()` on a fresh holder emits nothing.
- [ ] **Step 2: Run to verify failure** — `node tests/test_joystick.js`. Expected: fails with "Cannot find module '../web/joystick.js'".
- [ ] **Step 3: Implement the three functions** in `web/joystick.js` to the signatures above.
- [ ] **Step 4: Register in CTest** — in `tests/CMakeLists.txt`: `find_program(NODE_EXE node)`; if found, `add_test(NAME test_joystick COMMAND ${NODE_EXE} ${CMAKE_SOURCE_DIR}/tests/test_joystick.js)`.
- [ ] **Step 5: Run** — `node tests/test_joystick.js` prints a pass line and exits 0; `cmake -S . -B build && ctest --test-dir build --output-on-failure` passes all 5 tests.
- [ ] **Step 6: Commit** — "Add joystick logic with tests".

### Task 2: Joystick UI in the web page

**Files:**
- Modify: `web/shell.html`, `CMakeLists.txt` (Emscripten branch: copy `web/joystick.js` next to `pnp.html`, and make `pnp.html` depend on it), `README.md`, `docs/CHANGELOG.txt`

**Interfaces:**
- Consumes: `PNPJoystick.clampKnob`, `PNPJoystick.direction`, `PNPJoystick.createKeyHolder` (Task 1); `<script src="joystick.js">` loaded before the wiring script.
- Produces: DOM `#stick` (track) containing `#knob`; no JS API.

- [ ] **Step 1: Markup and CSS** in `web/shell.html`:
  - `#stick` (hidden by default; `display:block` under `@media (pointer: coarse)`), `position: fixed; left: 16px; bottom: 16px`, `touch-action: none`, track 64 px wide and `min(200px, 60dvh)` tall, rounded, translucent dark fill with a white 2 px border; `#knob` 56 px circle centred, translated by the current offset.
  - Under `@media (pointer: coarse) and (orientation: landscape)`: `body { padding-left: 160px; box-sizing: border-box; }` so the canvas area excludes the joystick column, and the canvas width becomes `min(100vw - 160px, 133.333dvh)`.
  - Under `@media (pointer: coarse) and (orientation: portrait)`: `body { align-items: flex-start; }`.
- [ ] **Step 2: Wiring** (inline script after `joystick.js`): Pointer Events on `#stick` — `pointerdown` (remember `pointerId`, `setPointerCapture`; ignore other pointers while one is active), `pointermove` (offset = `clientY` − track centre; `clampKnob`; move the knob; `holder.set(direction(...))`), `pointerup` / `pointercancel` / `lostpointercapture` (reset knob to centre, `holder.release()`). Also `holder.release()` on `window` `blur` and on `document` `visibilitychange` when hidden. `dispatch` builds `new KeyboardEvent(type, {key, code: key, keyCode, bubbles: true, cancelable: true})` and dispatches it on `window` (set `keyCode`/`which` via `Object.defineProperty` if the constructor ignores them).
- [ ] **Step 3: Build copy rule** — in the Emscripten branch of `CMakeLists.txt`, `configure_file(web/joystick.js ${CMAKE_BINARY_DIR}/joystick.js COPYONLY)`.
- [ ] **Step 4: Build** — `emcmake cmake -S . -B build-web && cmake --build build-web`. Expected: `build-web/pnp.html` and `build-web/joystick.js` exist.
- [ ] **Step 5: End-to-end check in headless Chrome** (throwaway script in the scratchpad, not committed): serve `build-web`, open `pnp.html` with mobile emulation (CDP `Emulation.setDeviceMetricsOverride` with `mobile: true`, landscape 844x390), start the game by tapping the field, send `Input.dispatchTouchEvent` start/move/end on `#knob`'s position, and compare screenshots before/after: the left paddle moved (down when dragged down) and stopped moving after touch end. Repeat with a `touchCancel`. Also screenshot at 1024x768 landscape and 390x844 portrait and confirm the joystick does not overlap the field. With a desktop (non-mobile) emulation confirm the joystick is not displayed.
- [ ] **Step 6: Docs** — README: one line in the mouse/touch controls list ("Joystick (left of the field, touch devices only) — hold up/down to move the paddle") and note that `joystick.js` must be copied alongside `pnp.html` when hosting. Changelog: add a "0.2" bullet.
- [ ] **Step 7: Commit** — "Add touch joystick to the web build".
