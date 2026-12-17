# Modernize PNP (SDL2 port, web build, touch input) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Make PNP's Not Pong build and play on current desktops (macOS/Windows/Linux) and in desktop and mobile browsers, with touch/mouse controls.

**Architecture:** Keep the existing software-surface rendering (every sprite and `Bitmask` keeps using `SDL_Surface`). The game draws into one 800x600 offscreen `SDL_Surface`; a new `Display` class owns the window/renderer and uploads that surface to a texture each frame, scaled with SDL2 logical size. A new pure-logic `Controls` class turns pointer/keyboard state into paddle direction and button actions, so it is unit-testable. The blocking `run()` loop becomes a per-frame `frame()` so Emscripten can drive it.

**Tech Stack:** C++ (existing style: `.H`/`.cpp`), SDL2, SDL2_image, SDL2_ttf, CMake + CTest (plain `assert` tests, no framework), Emscripten for the web build.

**Spec:** `docs/superpowers/specs/2026-12-17-modernize-sdl2-web-design.md`

## Global Constraints

- Game area stays 800x600; scaled to window keeping aspect ratio (letterboxed).
- Keyboard controls unchanged: UP/DOWN arrows, SPACE start/pause, `d` difficulty, ESCAPE quit.
- No gameplay changes: paddle speed 200 px/s, ball speed 400 px/s +10 acceleration, first to 5 wins, AI code untouched.
- Keep GPL v2+ license headers on every new source file (copy the header from `src/main.cpp`).
- Game binary runs with `bin/` as working directory (assets load from relative `data/...`).
- Native iOS/Android apps, hosting, and art/physics changes are out of scope.
- Toolchain: this machine has `sdl2_image`, `sdl2-compat`, `sdl3` from Homebrew but no `cmake`, `emcc`, or `sdl2_ttf`. Task 1 starts by installing what is missing (`brew install cmake sdl2_ttf`; `brew install emscripten` in Task 4).

## Review Focus

1. Assets missing / wrong working directory: today `SDL_DisplayFormat(NULL)` crashes. Expect a clear error message and non-zero exit. (Task 1)
2. Pointer lost mid-drag (touch cancel, mouse released outside the window, window loses focus): paddle must stop, not drift forever. (Task 2, 3)
3. Pressing a button while paused must toggle only that button; it must not also resume the game or start a paddle drag. (Task 2)
4. Pointer dragged outside the game area (y < 0 or y > 600, or outside the letterbox): paddle clamps at the edges, no jitter or oscillation at the target. (Task 2)
5. Keyboard and pointer used together: keyboard wins while a key is held; no fighting. (Task 2)
6. Non-16:9 windows (portrait phone, ultrawide) and HiDPI: letterboxed, and a click on the paddle's pixels still lands on the paddle. (Task 3, manual)

---

### Task 1: SDL2 port, CMake build, per-frame loop

**Files:**
- Create: `CMakeLists.txt`, `.gitignore` (`build/`, `build-web/`, `bin/pnp`, `bin/pnp.exe`), `src/Display.H`, `src/Display.cpp`, `tests/CMakeLists.txt`, `tests/test_smoke.cpp`, `tests/test_collision.cpp`
- Modify: `src/main.cpp`, `src/PNP.H`, `src/PNP.cpp`, `src/Sprite.cpp`, `src/SpriteBase.cpp`, `src/Bitmask.cpp`

**Interfaces:**
- Produces (`Display.H`):
  - `class Display { public: Display(int width, int height); ~Display(); SDL_Surface* surface(); void present(); };` Owns an `SDL_Window` (title "PNP's Not Pong", `SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI`), an `SDL_Renderer` (`SDL_RENDERER_PRESENTVSYNC`, `SDL_RenderSetLogicalSize(width, height)`), a streaming `SDL_PIXELFORMAT_RGB888` texture, and the offscreen RGB888 `SDL_Surface`. Throws `std::runtime_error` (with `SDL_GetError()`) on failure.
  - `SDL_Surface* toGameFormat(SDL_Surface *s);` frees `s`, returns it converted to `SDL_PIXELFORMAT_RGB888`, preserving color key. Throws `std::runtime_error` if `s` is null (message includes `IMG_GetError()`/`SDL_GetError()`). Replaces every `SDL_DisplayFormat` call (PNP::imageLoad, PNP::initText, Sprite ctor, SpriteBase).
- Produces (`PNP.H`): `PNP(Display &display)`; `bool frame();` runs one iteration (events, update, redraw, present) and returns false once the player quits; `int run(int maxFrames = -1);` loops `frame()` (stops after `maxFrames` frames when >= 0); `bool isPaused() const; int difficultyLevel() const;`.
- Produces (`main.cpp`): optional `--frames N` argument passed to `run`. On `std::exception`: print message to stderr, return 1.

- [ ] **Step 1: Install tools** — `brew install cmake sdl2_ttf`. Verify `cmake --version` and that `find_package(SDL2 REQUIRED)`, `SDL2_image`, `SDL2_ttf` resolve in step 4; if `find_package(SDL2)` fails with only `sdl2-compat`, `brew install sdl2`.
- [ ] **Step 2: Write failing tests** (CTest, working directory `bin/`, env `SDL_VIDEODRIVER=dummy`):
  - `test_collision.cpp` / `ball_hits_paddle_only_when_overlapping`: create `Display`, `SpriteBase` for `data/paddle` and `data/ball`, `Sprite`s at the same position → `collision` true; ball at (400,300), paddle at (15,300) → false. This pins the color-key (`0xFF0000`) transparency handling after the format change.
  - `test_smoke.cpp` / `game_runs_60_frames`: build `Display(800,600)` and `PNP`, `run(60)` returns 0.
  - `test_smoke.cpp` / `missing_assets_throw`: with cwd set to a directory lacking `data/`, constructing `PNP` throws `std::runtime_error`.
- [ ] **Step 3: Run to verify failure** — configure and build fail (no CMakeLists/Display yet).
- [ ] **Step 4: Write `CMakeLists.txt`**: C++11, library `pnp_core` (all `src/*.cpp` except `main.cpp`), executable `pnp` (output dir `bin/`), links `SDL2::SDL2`, `SDL2_image::SDL2_image`, `SDL2_ttf::SDL2_ttf`; `enable_testing()` + `add_subdirectory(tests)`; each test executable registered with `add_test(... WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)` and `ENVIRONMENT SDL_VIDEODRIVER=dummy`.
- [ ] **Step 5: Port the code** per this mapping (decisions only):
  - `SDL_SetVideoMode`/`SDL_Flip` → `Display`. `PNP` keeps using `display.surface()` wherever it used `m_Screen`.
  - `SDL_DisplayFormat` → `toGameFormat`. `SDL_SRCCOLORKEY` → `SDL_SetColorKey(s, SDL_TRUE, key)`.
  - `SDL_CreateRGBSurface(SDL_HWSURFACE, ..., 16, masks)` for score backgrounds → `SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_RGB888)`.
  - `SDL_GetKeyState` + `keys[SDLK_UP]` → `SDL_GetKeyboardState(0)` + `SDL_SCANCODE_UP/DOWN`. `SDL_QUIT` and key events otherwise unchanged. Window-close still quits.
  - `Bitmask::getPixel` comparison against the key color must mask off the unused X byte of RGB888 (compare `pixel & (Rmask|Gmask|Bmask)`), otherwise nothing is ever transparent.
  - Split `PNP::run()` into `frame()` and `run()` (loop-local state `finished` becomes a member `m_Quit`; initial background blit + `newRound()` move to the constructor).
  - Add `TTF_Init`/`IMG_Init(IMG_INIT_JPG)` in `main` with matching quits; catch exceptions as specified above.
- [ ] **Step 6: Build and run tests** — `cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure`. Expect 3/3 pass.
- [ ] **Step 7: Manual check** — `cd bin && ./pnp`: window opens, SPACE starts, arrows move the paddle, `d` toggles difficulty, ESC quits; resize the window and confirm the 800x600 area scales with letterboxing.
- [ ] **Step 8: Commit** — "Port to SDL2 with CMake build".

### Task 2: Controls (pointer/keyboard logic)

**Files:**
- Create: `src/Controls.H`, `src/Controls.cpp`, `tests/test_controls.cpp`
- Modify: `CMakeLists.txt` (add `Controls.cpp` to `pnp_core`), `tests/CMakeLists.txt`

**Interfaces:**
- Produces (`Controls.H`, no SDL dependency, coordinates are game pixels 0..800 x 0..600):
  - `struct ButtonRect { int x, y, w, h; bool contains(int px, int py) const; };`
  - `enum Action { ActionNone, ActionResume, ActionTogglePause, ActionToggleDifficulty };`
  - `class Controls { public: static ButtonRect difficultyButton(); static ButtonRect pauseButton(); Action pointerDown(int x, int y, bool paused); void pointerMove(int x, int y); void pointerUp(); void cancel(); bool dragging() const; int paddleDirection(double paddleY, bool upKey, bool downKey) const; };`
  - Button rects: 110x48 at y=8; difficulty x=285, pause x=405 (total centered on the 800 px width, clear of the scores at x=25 and x=w-25-width).
  - `paddleDirection` returns -1 (up), +1 (down), 0 (stop). Keyboard wins (up key → -1, down key → +1, both → 0). Otherwise, while dragging, compare the clamped pointer y (clamp to 0..600) with `paddleY`: dead zone of 4 px → 0.
  - `pointerDown`: on a button → returns that button's action and does NOT start a drag; elsewhere → starts a drag and returns `ActionResume` if `paused`, else `ActionNone`.

- [ ] **Step 1: Write failing tests** in `test_controls.cpp` (all with plain `assert`):
  - `press_on_pause_button_toggles_pause_and_does_not_drag`: `pointerDown(450, 30, true) == ActionTogglePause && !dragging()`.
  - `press_on_difficulty_button_toggles_difficulty`: `pointerDown(340, 30, false) == ActionToggleDifficulty`.
  - `press_on_field_while_paused_resumes_and_drags`: `pointerDown(100, 300, true) == ActionResume && dragging()`; while playing → `ActionNone && dragging()`.
  - `drag_above_paddle_moves_up_below_moves_down_near_stops`: paddleY 300, pointer y 100 → -1; y 500 → +1; y 302 → 0.
  - `pointer_outside_field_is_clamped`: pointerMove(100, -50) with paddleY 0 → 0 and with paddleY 100 → -1; pointerMove(100, 900) with paddleY 600 → 0.
  - `pointer_up_and_cancel_stop_paddle`: after drag then `pointerUp()` (and separately `cancel()`) → `paddleDirection(300,false,false) == 0` and `!dragging()`.
  - `keyboard_wins_over_pointer`: dragging toward y 500 with `upKey` true → -1; both keys → 0.
- [ ] **Step 2: Run to verify failure** (build fails, `Controls.H` missing).
- [ ] **Step 3: Implement `Controls`** to the interfaces above.
- [ ] **Step 4: Run tests** — `cmake --build build && ctest --test-dir build --output-on-failure`. Expect all pass.
- [ ] **Step 5: Commit** — "Add Controls for pointer and keyboard input".

### Task 3: Wire controls and on-screen buttons into the game

**Files:**
- Modify: `src/PNP.H`, `src/PNP.cpp`, `tests/test_smoke.cpp`
- Add test: `tests/test_pointer.cpp` (register in `tests/CMakeLists.txt`)

**Interfaces:**
- Consumes: `Controls`, `ButtonRect`, `Action` (Task 2); `PNP::frame/isPaused/difficultyLevel` (Task 1).
- Produces: `PNP` owns a `Controls m_Controls`. Event handling in `frame()` adds `SDL_MOUSEBUTTONDOWN` (left button), `SDL_MOUSEMOTION` (only while dragging), `SDL_MOUSEBUTTONUP`, and `SDL_WINDOWEVENT_FOCUS_LOST` / `SDL_WINDOWEVENT_LEAVE` while dragging → `cancel()`. Call `SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0")` in `main` so a touch is handled only through its synthesized mouse events. Actions map to: `ActionResume` → unpause; `ActionTogglePause` → toggle pause; `ActionToggleDifficulty` → same toggle as the `d` key. The player paddle direction comes from `m_Controls.paddleDirection(m_LPaddle.getY(), upKey, downKey)` replacing the direct key checks.
- Each frame, after the sprites are drawn, `drawButtons()` fills both button rects (opaque dark fill, white 2 px border) and draws labels with the existing Vera font at 20 pt: difficulty button shows "Easy"/"Hard" (this is the difficulty indicator), pause button shows "Pause" while running and "Play" while paused. Cache the four label surfaces in `initText()`.

- [ ] **Step 1: Write failing tests** (`test_pointer.cpp`, using `SDL_PushEvent` with mouse events in game coordinates, then `frame()`):
  - `tapping_field_starts_game`: new game is paused; push down+up at (400, 300); `frame()`; `!isPaused()`.
  - `pause_button_pauses_and_play_resumes`: starts unpaused via the field tap; press pause button → `isPaused()`; press again → `!isPaused()`; the first button press must not leave the pointer dragging.
  - `difficulty_button_toggles_level`: `difficultyLevel()` 0 → 1 → 0.
  - `focus_loss_stops_drag`: begin drag toward the bottom, push `SDL_WINDOWEVENT_FOCUS_LOST`, run 30 frames; the left paddle's y does not change after the event (expose `double playerPaddleY() const` for the test).
- [ ] **Step 2: Run to verify failure**.
- [ ] **Step 3: Implement** per the Interfaces block.
- [ ] **Step 4: Run all tests** — expect pass.
- [ ] **Step 5: Manual check** (native, `bin/pnp`): tap the field to start; drag moves the paddle at paddle speed (not teleporting); buttons work and are readable; the ball passing behind the buttons leaves no trails; resize to a tall narrow window and click the paddle/buttons — they respond where drawn (SDL2 converts mouse coordinates to logical coordinates once logical size is set; if clicks are offset on HiDPI, convert with `SDL_RenderWindowToLogical` instead and say so in the commit message).
- [ ] **Step 6: Commit** — "Add pointer controls and on-screen buttons".

### Task 4: Emscripten web build

**Files:**
- Create: `web/shell.html`, `web/README.md` (or a section in the root README, see Task 5)
- Modify: `CMakeLists.txt`, `src/main.cpp`

**Interfaces:**
- Consumes: `PNP::frame()` (Task 1).
- Produces: `emcmake cmake -S . -B build-web && cmake --build build-web` yields `build-web/pnp.html` (+ `.js/.wasm/.data`).

- [ ] **Step 1: Install and verify toolchain** — `brew install emscripten`; `emcc --version`.
- [ ] **Step 2: Add Emscripten branch in `CMakeLists.txt`** (`if(EMSCRIPTEN)`): compile/link flags `-sUSE_SDL=2 -sUSE_SDL_IMAGE=2 -sSDL2_IMAGE_FORMATS=["gif","jpg"] -sUSE_SDL_TTF=2 -sALLOW_MEMORY_GROWTH=1`, `--preload-file ${CMAKE_SOURCE_DIR}/bin/data@/data`, `--shell-file web/shell.html`, output `pnp.html`; skip `find_package` and the tests in this branch.
- [ ] **Step 3: `main.cpp`**: under `#ifdef __EMSCRIPTEN__`, create `Display` and `PNP` on the heap (they must outlive `main`) and call `emscripten_set_main_loop_arg` with a callback that calls `frame()` (fps 0 = requestAnimationFrame, `simulate_infinite_loop` 1). Ignore `--frames`/ESC-quit handling on web (ESC must not call `emscripten_cancel_main_loop`; `frame()`'s quit flag is ignored there).
- [ ] **Step 4: `web/shell.html`**: Emscripten shell with `<meta name="viewport" content="width=device-width, initial-scale=1, user-scalable=no">`, black page, the `<canvas id="canvas">` centered and CSS-scaled to fit the viewport (`max-width:100vw; max-height:100vh; aspect-ratio:4/3`), `touch-action:none` and `user-select:none` on canvas/body so drags don't scroll or zoom, and the standard `{{{ SCRIPT }}}` placeholder.
- [ ] **Step 5: Build** — `emcmake cmake -S . -B build-web && cmake --build build-web`. Expect `build-web/pnp.html` created with no errors.
- [ ] **Step 6: Manual check** — `python3 -m http.server -d build-web 8000`, open `http://localhost:8000/pnp.html` in a desktop browser (keyboard and mouse both work, resizing the window scales the canvas) and in browser mobile emulation (touch drag moves the paddle, page does not scroll or zoom, buttons are tappable, no console errors). Also open it on a real phone on the same network if possible.
- [ ] **Step 7: Commit** — "Add Emscripten web build".

### Task 5: Documentation

**Files:**
- Modify: `README.md`, `docs/CHANGELOG.txt`

- [ ] **Step 1: Update `README.md`**: replace the Windows-only installation/video-setup text with build instructions for native (`cmake`, run from `bin/`) and web (Emscripten, serve `build-web/`); document the new touch/mouse controls and the on-screen buttons; note that `src/Makefile.win`, `.dev`, `.layout` and `src/nsis/` target the original SDL 1.2 Windows toolchain and are no longer maintained.
- [ ] **Step 2: Add a changelog entry** for SDL2 port, CMake, web build, touch input, difficulty indicator (version number: use `0.2`, my call).
- [ ] **Step 3: Verify** — follow the README native and web steps from a clean checkout of the branch (`git clone . /tmp/...` in the scratchpad directory) and confirm both build.
- [ ] **Step 4: Commit** — "Update README and changelog".
