PNP's Not Pong
==============

Building and running
--------------------
PNP's Not Pong is written in C++ with SDL2, SDL2_image and SDL2_ttf, and is
built with CMake.

**Native (macOS, Linux, Windows)**

    # macOS: brew install cmake sdl2 sdl2_image sdl2_ttf
    cmake -S . -B build
    cmake --build build
    cd bin && ./pnp          # run from bin/ so the data/ folder is found
    ctest --test-dir build   # optional: run the tests

**In a web browser (desktop and mobile)**

Requires [Emscripten](https://emscripten.org) (macOS: `brew install emscripten`).

    emcmake cmake -S . -B build-web
    cmake --build build-web
    python3 -m http.server -d build-web 8000
    # then open http://localhost:8000/pnp.html

Copy the contents of `build-web/` (`pnp.html`, `pnp.js`, `pnp.wasm`,
`pnp.data`, `joystick.js`) to any static web host to share the game.

The old Dev-C++ files (`src/Makefile.win`, `src/*.dev`, `src/*.layout`,
`src/nsis/`) target the original SDL 1.2 Windows release and are no longer
maintained.

Video Setup
-----------
The game area is 800x600 and scales to fit the window (or the browser/phone
screen), keeping its aspect ratio.  The window can be resized.

Playing PNP's Not Pong
----------------------
When you first start PNP's Not Pong, it is by default on the Easy
difficulty setting and the screen is frozen.  To start the game,
press the SPACE BAR.  At any point during the game, pressing the
SPACE BAR will pause/unpause the game.  After a player scores, a new
round begins, and the screen is frozen again.  Pressing SPACE BAR
starts the round.

The longer the ball is in play, the faster it goes.  The ball's speed
is reset at the start of each new round.

The difficulty level may be changed at any point during play by
pressing the "d" key or the difficulty button at the top of the screen,
which shows the current level (Easy or Hard).

A game is won by a player reaching 5 points.  When a game is won, the
scores are reset and a new game begins.

Press ESCAPE at any time to quit the game.

Controls
--------
Keyboard:
* UP ARROW   - Move the player's paddle up the screen.
* DOWN ARROW - Move the player's paddle down the screen.
* SPACE BAR  - Start the round/Pause/Unpause.
* "d"        - Change the difficulty level from Easy to Hard and vice/versa.
* ESCAPE     - Quit the game (desktop only).

Mouse and touch:
* Press and drag on the playing field - the paddle follows your pointer
  (at its normal speed).
* Press the field while the game is paused - starts the round.
* Joystick (touch devices in the web version only; left of the field in
  landscape, below it in portrait) - hold the knob up or down to move the paddle.
* Pause/Play button (top center) - Pause or resume.
* Easy/Hard button (top center) - Change the difficulty level.
