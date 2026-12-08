# Edit accumulated global pollution

The cheat editor displays accumulated global pollution and allows adding to it, subtracting from it or setting an exact value. Civilizations' current emissions are preserved.

Accumulated pollution is one component of the overall level, which also includes current emissions and wonder effects. The editor changes the accumulated component directly.

## Verification

In a late hotseat game with nonzero emissions, the checks set 153, added 12, subtracted 7 and set zero. The display followed 153 → 165 → 158 → 0 exactly. Each civilization's emissions remained unchanged while the overall level changed with the accumulated component. Invalid input was also handled.
