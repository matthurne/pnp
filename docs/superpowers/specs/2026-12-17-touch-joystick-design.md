# Touch joystick for the web build

## Intent
On a phone, dragging on the playing field puts the player's finger over the paddle and ball,
which makes the game hard to play. Give touch players a thumb joystick outside the field.

## Goals
- A vertical joystick (track + round knob) in the web page, bottom-left of the screen.
- Landscape: in the left bar beside the field. Portrait: below the field, at the left.
- Shown only on touch devices (`@media (pointer: coarse)`); desktop browsers unchanged.
- Dragging the knob up/down past a small dead zone holds ArrowUp/ArrowDown (synthetic keyboard
  events the game already handles); the knob springs back to centre on release.
- Key released on touch end, touch cancel, page blur/hidden, so the paddle never sticks.
- Keep tap-to-start, Pause/Easy-Hard buttons and drag-on-field.

## Non-goals
- Changing paddle speed or any gameplay; changing C++ code or the native build.
- Analog speed control; a joystick on desktop browsers.

## Anti-goals
- Joystick covering the playing field; page scrolling/zooming when using it.

## Constraints
- Lives in `web/shell.html` (plain JS/CSS, no dependencies). SDL's Emscripten backend listens for
  keyboard events on the page, so dispatching KeyboardEvents (`key`, `code`, `keyCode` set for
  ArrowUp/ArrowDown) must reach it.
- The canvas must keep its 4:3 aspect and must not be covered by the joystick.

## Approaches considered
1. **HTML/JS overlay generating arrow-key events (chosen):** tiny, no C++ change, native multi-touch.
2. Widen the SDL surface and draw the joystick in C++: consistent with the rest of the UI, but invasive
   (field offset, new Controls logic) and the game would still need touch-vs-mouse detection.

## Left to the builder
- Exact sizes, colors, dead-zone size; how to unit-test the joystick math (a pure function in a small
  JS module checked with node).
