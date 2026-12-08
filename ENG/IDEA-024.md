# Quick save to a separate slot in the current game's directory

Ctrl+1 writes `.quicksave/QUICKSAVE` inside the current game's directory; Ctrl+2 loads it. The separate subdirectory protects ordinary saves with any name. Repeated quick saving replaces the previous file only after the new save succeeds.

The directory follows the most recently saved or loaded file that completed successfully. A new game uses its leader name with [matching-prefix separation](IDEA-041.md).

Existing Ctrl+S and Ctrl+L retain their `QUICKSAVE-<leader>` files. The new shortcuts work in ordinary local games; Ironman, Steelman and network games retain their mode restrictions.

## Keys

Top-row Ctrl+0–9 combinations are distinguished from F1–F10. In the keymap, `Ctrl+N` means a digit combination, while the existing `^N` means a function key. Ctrl+1 and Ctrl+2 have new default assignments and also work with an older `userkeymap.txt`.

## Verification

Two games with identical leader names were saved in separate directories. Each received its own quick slot; repeated saving replaced the intended file, and loading restored the corresponding game.

After manually saving to a new folder, the quick slot followed it. An ordinary file named QUICKSAVE remained unchanged.

Keyboard input checks covered Ctrl+0–9 and the existing Ctrl+S, Ctrl+L, F1 and F2 with an older custom keymap.
