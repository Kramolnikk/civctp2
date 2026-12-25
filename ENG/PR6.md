# PR 6. Language fixes

[All reports](BUGS.md) · [Русский](../RU/PR6.md)

I started working on language support on 18 November, with a setting for Windows fonts. That grew into a shared way to handle text in DirectX and SDL, from reading a language pack to typing a leader’s name and saving a game.

Thank you, @cue4u, for opening [#523](https://github.com/civctp2/civctp2/pull/523). We independently took the same approach and wrote our code page tables by hand. The discussion on your PR made me realize that neither of us needed to maintain those tables. Following [Martin’s suggestion](https://github.com/civctp2/civctp2/pull/523#issuecomment-8032747070), I replaced my tables with calls to `MultiByteToWideChar` on Windows and `iconv` on Linux.

[This comparison](https://github.com/Kramolnikk/civctp2/compare/pr6-base-523...pr6-localization-on-523) starts at [cue4u’s original commit](https://github.com/civctp2/civctp2/commit/45f1dff78cdcd9b8e048e2df0a9106893b3b6eee). I’d like to keep #523 independent. If it’s merged, I’ll adapt this branch to the version that lands and leave out anything already covered.

## Why a German leader could be called “Alexander der GroЯe”

Select the Greeks in the German DirectX game on a system using Windows-1251 for non-Unicode programs. The wrong letter could appear before the player typed anything.

| Before | After |
|---|---|
| ![The Cyrillic Я in the German name](../assets/AE-248/de-before.png) | ![Alexander der Große](../assets/AE-248/de-after.png) |

German text stores ß as `0xDF`. The Windows edit control used the system code page to interpret that byte. On a German system using Windows-1252 it meant ß, so the error could go unnoticed. On Windows-1251 it meant Я. Changing the font could not recover a letter Windows had already misread. The [DirectX fields](AE-248.md) now receive Unicode text and convert edits back using the language pack’s encoding.

## What changes in play

- [SDL fields](AE-246.md) preserve “Łódź” when typing, copying and pasting. [Selecting a word](AE-255.md) includes all of “Große” and [works without a preferred language list](AE-254.md).
- [Chat](AE-249.md) keeps the sender’s name separate from the message. Windows uses the system code page for player messages. Linux uses the active language pack. Network packets still carry no encoding identifier. Players using different code pages can see different letters for the same byte.
- [Saved games](AE-250.md) use native wide paths on Windows and UTF-8 for new names on Linux. Loading, overwriting and deleting use the original directory entry even if a character cannot be shown in the current language. The save format is unchanged.
- [Diplomatic reports](AE-252.md) name both parties to a deal. [Trade alerts](AE-253.md) identify the city at its route limit. [Empty build queues](AE-257.md) read “Pusto” in Polish and “Prázdno” in Czech.
- [Scenario and pack titles and descriptions](IDEA-073.md) are included for five packs and six scenarios in English, German, French, Italian, Spanish, Polish and Czech. Each entry uses the selected language when both lines are available. Otherwise the game shows the original title and description. Saved games keep the original scenario names.

## Language packs and playtest builds

SDL now uses the same character boundaries for arrow keys, word selection, Backspace and Delete. The decoder handles movement in both directions. The game still uses single-byte text internally.

The game reads `Encoding` from the language database. When it initializes a decoder, it asks `MultiByteToWideChar` on Windows or `iconv` on Linux for the character corresponding to each high byte. It keeps the result for measuring, drawing and editing text. Undefined bytes retain their original values.

An optional [`Encoding` field in Language.txt](AE-237.md) replaces the directory-name check in #523. Czech and Polish use Windows-1250, the other five enabled languages use Windows-1252. The decoder also supports Windows-1251 and Windows-1253. Packs without a recognized encoding retain the legacy mapping. Twelve Czech and Polish entries use spellings available in Windows-1250. No fonts or Russian translation are bundled.

[`FontCharset`](IDEA-026.md) is an optional Windows font setting in `userprofile.txt`. Its default is `auto`. It affects font selection. The language pack determines how game text is decoded.

[Playtest help and diagnostics](IDEA-072.md) add 287 strings to each of the nine language directories. Commands stay the same. SDL [draws the command buttons with its bitmap font](AE-247.md) and [keeps help legible over unexplored tiles](AE-256.md). The console stays disabled in Final builds.

## Verification

I compared all 256 byte values in each of the four code pages with the previous mappings. All 1,024 matched in Win32 DirectX, Win32 SDL and Linux ARM64. I also checked typing in SDL on Windows and Linux ARM64 in the seven enabled languages and with a separate Russian pack.

### Earlier checks on this branch

Win32 DirectX and SDL builds passed. In SDL on Windows 10, all twelve combinations of three save names (“Łódź”, “Томск”, “Große”) and four system code pages (1250–1253) preserved both folder and file names. The same German leader sent “Łódź”, “Привет”, “Grüße” and “Αθήνα” under the corresponding code pages.

On x86-64 and ARM64 Linux, in-game checks covered the seven enabled languages and a separate Russian pack. They included leader names, clipboard operations, Great Library search, credits, playtest help, local chat display and reopening Polish and Russian saves. The two Linux machines also exchanged Polish messages in both directions in the LAN lobby and during a game.

In a four-player LAN game on two Windows systems and two Linux systems (x86-64 and ARM64), each player received messages from all three peers using a common code page. A second game with German, Polish and Russian interfaces was saved and resumed from the lobby with the same cities and units.

## Input after #523

The font can already draw these Polish letters. SDL used to lose them during input, before drawing. Both screenshots show “Łódź” typed in the Polish game on Linux.

| #523 | With the input fix |
|---|---|
| ![Aódz](../assets/AE-246/input-523.png) | ![Łódź](../assets/AE-246/input-fixed.png) |

## Map and Great Library

The left column shows the original master and the right column shows the same text with the shared decoder. The rendering work in #523 addresses the same problem.

[AE-237](AE-237.md) — map labels and Great Library articles now use the selected language’s encoding. For example, Czech “Elektøina” now reads “Elektřina”, Polish “narzêdzi” reads “narzędzi”, and French “œufs” displays the ligature œ in place of an empty box.

From top to bottom, the rows show Czech (CS), Polish (PL) and French (FR). The two columns show the same six excerpts from the Great Library.

| Before | After |
|---|---|
| ![Czech, Polish and French text (before)](../assets/AE-237/before.png) | ![Czech, Polish and French text (after)](../assets/AE-237/after.png) |
