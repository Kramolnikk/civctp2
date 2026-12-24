# Redraw after one arrow key step by default in SDL

With no explicit profile setting, holding an arrow key could move the map five steps before the next redraw. SDL is the target build, so the lower default lets the map redraw after each step.

## Setting

If `KeyboardScrollSteps` is missing from `userprofile.txt` or its value falls outside 1–8, the game uses 1 instead of 5. The default applies to both SDL and DirectX. DirectX users can raise it manually, for example by setting `KeyboardScrollSteps=8` with the game closed.

Explicit values from 1 to 8 are preserved. If a profile already specifies 5, set `KeyboardScrollSteps=1` to use one step. Mouse settings are unchanged.

## Verification

When an arrow key is held, the SDL and DirectX handlers apply the configured number of steps before each redraw. A value outside 1–8 falls back to one step.
