# Modernize PNP: SDL2 port, web build, touch input

## Intent
PNP's Not Pong is a 2005 SDL 1.2 / Windows-only game. The goal is for people to play it
on whatever device they have (desktop or phone) without installing an old Windows binary.

## Goals
- Port from SDL 1.2 to SDL2 (SDL2_image, SDL2_ttf).
- CMake build for macOS, Windows and Linux.
- Emscripten build target producing a WebAssembly page playable in desktop and mobile browsers.
- Scale the fixed 800x600 game area to the window/device, keeping aspect ratio (SDL2 logical size).
- Touch and mouse input: drag to move the paddle, tap to start/pause/resume,
  on-screen buttons for difficulty and pause. Keyboard controls unchanged.
- Show the current difficulty on screen.
- Update README and build instructions.

## Non-goals
- Native iOS/Android apps (possible later; mostly packaging once SDL2 port exists).
- Gameplay, art or physics changes.
- Rewriting the game in another language.

## Anti-goals
- Breaking the existing keyboard play on desktop.
- Changing the game feel (ball speed-up, AI behaviour).

## Constraints
- Existing code: ~1,900 lines C++; SDL use concentrated in main.cpp and PNP.cpp;
  Sprite/Bitmask/MotionVector are mostly plain C++ (Bitmask collision may need surface-format care).
- Emscripten needs a non-blocking main loop (emscripten_set_main_loop) and assets
  preloaded into the virtual filesystem (data/ directory).
- Existing GPL v2+ licensing stays.

## Approaches considered
1. **SDL2 port + Emscripten web build (chosen):** one codebase, runs everywhere, shareable URL.
2. Native-only SDL2 port + iOS/Android apps: heavier packaging, app store overhead, no instant link.
3. Rewrite in JavaScript/canvas: lightest on phones but discards the existing code.

## Left to the builder
- Exact touch button layout and size.
- How to render difficulty indicator (using the existing Vera font).
- Whether the SDL surface blitting stays or moves to SDL_Renderer/textures (prefer the smaller
  change that keeps Bitmask collision working).
- Hosting the web build is out of scope.
