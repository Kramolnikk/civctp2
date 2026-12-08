# Steelman: no ordinary saves, with a map chronicle

Steelman is an additional single-player mode. It restricts turn reloading and keeps a sequence of world images that can be viewed after the game.

## Mode rules

Steelman is selected during single-player setup. As in [Ironman](IDEA-017.md), manual saves, quick saves and the cheat editor are unavailable. Ordinary autosaves are not created.

After each completed turn, a PNG map is written to a separate `save/games/Steelman-<...>` directory. Frames are ordered by turn. Images remain after defeat; victory creates a final save that can be continued with ordinary saving enabled.

The main menu selects layers: map and units, city names and figures, unit figures, and trade routes. Images can show the entire world or only the player's information, respecting explored territory, current sight and fog-of-war memory.

These are schematic maps in radar colors. Stack figures come from the first visible unit, without listing every army member separately.

## Crash recovery

The mode keeps one checkpoint from the last completed turn, hidden from the ordinary load list. After abnormal termination, the next launch offers recovery. Settings and the existing image series are retained; the next turn adds the next frame without duplicates.

A normal exit through the menu, window close or Alt+F4 removes the checkpoint. Victory and defeat also disable crash recovery. This is an emergency reserve rather than a choice of earlier turns.

## Verification

Gameplay checks covered layer settings, sequential images and save restrictions. After forced process termination, the same game was recovered, and the next turn continued the existing image series.

Checks covered normal menu exit and window closure, retaining images after defeat and ordinary saving after victory. Window closure was exercised through system close commands.

An active trade route in a prepared position appeared in the PNG.

## Image sizes

Opening turns of random maps with city figures and routes enabled produced the following sizes:

| Map | Image dimensions | Player visibility | Entire world |
|---|---|---:|---:|
| Small | 624×1248 | 2.9–3.1 KB | 23–27 KB |
| Medium | 1152×2304 | 8.8 KB | 85–88 KB |
| Gigantic | 1680×3360 | 17.6 KB | 180 KB |

Size depends on layers and world density; these values describe the start of a game.
