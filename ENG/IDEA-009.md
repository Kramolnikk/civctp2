# Map scrolling speed settings

**This addition is retained separately and is included in neither the PR nor the integration branch.** The settings are available through `userprofile.txt`; the addition exposes them in Advanced.

## Added controls

Advanced gains two fields:

- the interval between mouse edge-scrolling steps in milliseconds, defaulting to 20;
- the number of arrow-key steps before redrawing, from 1 to 8, defaulting to 5.

They use the existing `MouseScrollIntervalMs` and `KeyboardScrollSteps` settings. The separate `ScrollDelay` parameter controls the delay before scrolling begins.

## Verification

The normal Advanced window was used to set 31 ms and 1 step. These values persisted after restarting. The upper limit of 8 was accepted; the invalid value 9 was replaced with the default 5 steps.

Scrolling behavior itself is described in the [related fix](AE-011.md).
