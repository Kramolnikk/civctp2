# Console help and messages in the selected language

In a build with the `_PLAYTEST` console, `help` shows English descriptions even when another language is selected. Players have to translate them themselves. Commands, abbreviations and arguments still need to be typed as before.

## How to see the change

1. Select French, for example, and open a game in a build with `_PLAYTEST`. Assign a key to `ENTER_COMMAND_ALTERNATE` if it has no binding.
2. Open the console with that key and enter `help`. Page 0 contains 15 lines by default. The clear command still starts with `clear -`, now followed by `Effacer le texte de débogage à l'écran`.
3. Enter `helplines 5`, then run `help` again. The screen shows five descriptions. The page hint retains `[~help 1]`. Enter `help 1` to open the next page.

## Where the text comes from

The source imported on 28 October 2003 already contained English text in the command table and the help display in `c3cmdline.cpp`. The console now looks up each message in the active string database when displaying it.

Each of the nine language directories has a separate `gamedata/console_str.txt` with 261 descriptions, a heading, the next page hint and 24 further messages about visibility, SLIC variables, diplomacy, trade and memory. Only `_PLAYTEST` builds load this file, after the regular strings receive their IDs. This keeps the original IDs, including those for button labels in saved messages. The separate Russian pack follows the same rule.

The program supplies the command syntax, table order and page numbers. Missing or empty translations and incompatible format conversions fall back to English. The build conditions for `dumpcallstack` and `dumpastar` are unchanged. The console still requires `_PLAYTEST`.

## Verification

### String IDs

Every existing key and its ID was checked in all seven enabled languages. They matched the original Windows game on Windows and the original Linux game on Linux. In eight languages including Russian, the console build added exactly 287 keys at the end. The original game itself assigns different IDs on Windows and Linux.

[French help in Linux SDL](../assets/IDEA-072/help.png)

### Earlier checks with the strings in `add_str.txt`

Debug Win32 DirectX built successfully. `ContinentsGen.cpp` used `_ITERATOR_DEBUG_LEVEL=0` to match the rest of the project.

A harness using the game’s parser and string database checked 287 entries per language. It loaded the complete English, Czech, French, German, Italian, Polish, Spanish and Chinese sets. The Japanese `add_str.txt` was tested with the rest of the English set. The existing Japanese `ldl_str.txt` stops loading at line 874. Chinese and Japanese remain disabled by default.

The harness captured text before rendering. It checked 4,160 lines per language across page sizes of 1, 15, 37 and 300 descriptions and all four combinations of `WIN32` and `DUMP_ASTAR`. Separate tests covered format conversions and fallback to English for missing keys, empty strings and incompatible formats. On-screen glyphs depend on the font and encoding in the build.

Debug-SDL checks covered the first help page in all seven enabled languages and two pages with a separate Russian language pack. The game displays both the [command window labels](AE-247.md) and the [help text](AE-237.md).
