# Scenario titles and descriptions in the selected language

A player could choose a Russian interface and still see an English scenario title and description. Replacing the shared file would change those labels for everyone. The game also uses the original scenario name to find the scenario when loading a saved game.

Both AE Mod entries are in German, including the description of the second scenario about religion.

![Both AE Mod titles and descriptions in German](../assets/IDEA-073/ae-de.png)

## How to reproduce

1. Install a language pack and open New Game → Select Scenario.
2. Open the Apolyton Edition Mod Pack and compare the titles and descriptions of its two scenarios.
3. Change the language and open the same list.

The original game reads both lines from the same file for every language. The scenario picker already worked this way in the source dated 28 October 2003. The same behavior is present in upstream master.

## Adding a translation

Create a file with the same name in the language directory next to the shared file. Use the language pack’s encoding. Put the title on the first line and the description on the second. For example, the Russian translation of the AE Mod pack uses these paths.

- `Scenarios/AE_Mod/russian/packlist.txt` for the pack.
- `Scenarios/AE_Mod/scen0000/russian/scenario.txt` for the first scenario.

The game uses the two translated lines together. If the file is missing or either line is empty or too long, it keeps both original lines. Only the shared `packlist.txt` determines the number of scenarios. The New Game screen also shows the translated title. Saved game lookup and editor writes keep the original names.

Five packs and six scenarios have labels in English, German, French, Italian, Spanish, Polish and Czech. The Russian translation supplies its own 11 pairs the same way. Dates in the descriptions follow the selected language. Labels for original game packs are used when those packs are installed.

## Verification

All 11 entries were checked in each of the eight languages on Windows SDL and ARM64 Linux. The rendered titles and descriptions matched across both systems.

In SDL on Windows and on x86-64 and ARM64 Linux, a translated scenario appeared next to a second scenario with its original labels. Switching languages restored both original entries. On Windows, an incomplete pack translation and an oversized scenario description also fell back to the original text.

In a Russian game, both the picker and the setup screen display “Александр Великий”. The save retains `Alexander the Great`. The game finds the scenario and loads the map.

[Русский](../RU/IDEA-073.md)
