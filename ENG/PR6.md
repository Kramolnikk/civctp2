# PR 6. Language fixes

[All reports](BUGS.md) · [Русский](../RU/PR6.md)

This follow-up builds on [cue4u’s #523](https://github.com/civctp2/civctp2/pull/523). That change maps the game’s Windows-1250 and Windows-1252 bytes to the right font glyphs. This PR shares those tables with text input, measurement, wrapping and drawing. The comparison starts at [the #523 commit](https://github.com/civctp2/civctp2/commit/45f1dff78cdcd9b8e048e2df0a9106893b3b6eee) so reviewers can see just the follow-up.

## Why a German leader could be called “Alexander der GroЯe”

Select the Greeks in the German DirectX game on a system using Windows-1251 for non-Unicode programs. The wrong letter could appear before the player typed anything.

| Before | After |
|---|---|
| ![The Cyrillic Я in the German name](../assets/AE-248/de-before.png) | ![Alexander der Große](../assets/AE-248/de-after.png) |

German text stores ß as `0xDF`. The Windows edit control used the system code page to interpret that byte. On a German system using Windows-1252 it meant ß, so the error could go unnoticed. On Windows-1251 it meant Я. Changing the font could not recover a letter Windows had already misread. The [DirectX fields](AE-248.md) now receive Unicode text and convert edits back using the language pack’s encoding.

## What changes in play

- [SDL fields](AE-246.md) preserve “Łódź” when typing, copying and pasting. [Selecting a word](AE-255.md) includes all of “Große” and [works without a preferred language list](AE-254.md).
- [Chat](AE-249.md) keeps the sender’s name separate from the message. Windows uses the system code page for player messages. Linux uses the active language pack. Network packets still carry no encoding identifier. Players using different code pages can see different letters for the same byte.
- [Saved games](AE-250.md) use native wide paths on Windows and UTF-8 for new names on Linux. Loading and deleting use the original directory entry even if a character cannot be shown in the current language. The save format is unchanged.
- [Diplomatic reports](AE-252.md) name both parties to a deal. [Trade alerts](AE-253.md) identify the city at its route limit. [Empty build queues](AE-257.md) read “Pusto” in Polish and “Prázdno” in Czech.
- [Scenario and pack titles and descriptions](IDEA-073.md) are included for five packs and six scenarios in English, German, French, Italian, Spanish, Polish and Czech. Each entry uses the selected language when both lines are available. Otherwise the game shows the original title and description. Saved games keep the original scenario names.

## Language packs and playtest builds

SDL now uses the same character boundaries for arrow keys, word selection, Backspace and Delete. The decoder handles movement in both directions. The game still uses single-byte text internally.

An optional [`Encoding` field in Language.txt](AE-237.md) replaces the directory-name check in #523. Czech and Polish use Windows-1250, the other five enabled languages use Windows-1252. The shared tables also cover Windows-1251 and Windows-1253. Packs without a recognized encoding retain the legacy mapping. Twelve Czech and Polish entries use spellings available in Windows-1250. No fonts or Russian translation are bundled.

[`FontCharset`](IDEA-026.md) is an optional Windows font setting in `userprofile.txt`. Its default is `auto`. It affects font selection. The language pack determines how game text is decoded.

[Playtest help and diagnostics](IDEA-072.md) add 287 strings to each of the nine language directories. Commands stay the same. SDL [draws the command buttons with its bitmap font](AE-247.md) and [keeps help legible over unexplored tiles](AE-256.md). The console stays disabled in Final builds.

## Verification

Win32 DirectX and SDL builds passed. In SDL on Windows 10, all twelve combinations of three save names (“Łódź”, “Томск”, “Große”) and four system code pages (1250–1253) preserved both folder and file names. The same German leader sent “Łódź”, “Привет”, “Grüße” and “Αθήνα” under the corresponding code pages.

On x86-64 and ARM64 Linux, in-game checks covered the seven enabled languages and a separate Russian pack. They included leader names, clipboard operations, Great Library search, credits, playtest help, local chat display and reopening Polish and Russian saves. The two Linux machines also exchanged Polish messages in both directions in the LAN lobby and during a game.

In a four-player LAN game on two Windows systems and two Linux systems (x86-64 and ARM64), each player received messages from all three peers using a common code page. A second game with German, Polish and Russian interfaces was saved and resumed from the lobby with the same cities and units.

## Input after #523

The font can already draw these Polish letters. SDL used to lose them during input, before drawing. Both screenshots show “Łódź” typed in the Polish game on Linux.

| #523 | With the input fix |
|---|---|
| ![Aódz](../assets/AE-246/input-523.png) | ![Łódź](../assets/AE-246/input-fixed.png) |

## Map and Great Library

This comparison uses the original master before #523. It illustrates the improvement from #523 preserved when the tables moved to the shared decoder.

[AE-237](AE-237.md) — map labels and Great Library articles now use the selected language’s encoding. For example, Czech “Elektøina” now reads “Elektřina”, Polish “narzêdzi” reads “narzędzi”, and French “œufs” displays the ligature œ in place of an empty box.

From top to bottom, the rows show Czech (CS), Polish (PL) and French (FR). The two columns show the same six excerpts from the Great Library.

| Before | After |
|---|---|
| ![Czech, Polish and French text (before)](../assets/AE-237/before.png) | ![Czech, Polish and French text (after)](../assets/AE-237/after.png) |
