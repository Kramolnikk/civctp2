# Barbarian Cities in single-player and multiplayer games

Players can now allow barbarians to found cities when setting up a game. Previously, enabling this feature required editing the difficulty data. The game ignored the `BarbarianCities` setting in the player profile.

## How to enable it

1. Open **New Game → Rules** and turn on **Barbarian Cities**. The option is off by default. Hover over the button to see how it works and the chance for each threat level.
2. Open **Difficulty**, choose a level under **Barbarian Threat**, and start the game.

In multiplayer, only the host can change the option. Guests can see the host’s choice and read the tooltip before the game starts. Loading a saved game restores the original setting and threat level, even if the player has since changed them in the menu.

## When a city can appear

At the start of the barbarian turn, each army with at least one entrenched unit gets **one chance** to found a city on its tile. Extra entrenched units in the same army do not increase the odds.

| Barbarian Threat | Chance to found a city per turn |
| --- | ---: |
| Ruins Only | 0% |
| Bandits | 5% |
| Raiders | 10% |
| Marauders | 15% |

On Marauders, the chance to found a city drops from 20% to 15%. The chance of barbarians spawning remains at 20%. **Barbarians Spawn Barbarians** remains a separate option.

If the tile already contains a city, the army skips the roll. A successful roll follows the same placement rules as a city found in ruins. A city cannot appear if its tile or any of the eight adjacent tiles lies within another city’s collection radius.

## For mod authors

The new optional `BarbarianCityChance` field in `risks.txt` lets mods set the chance of founding a city independently of the spawn rate. If the field is absent, the game uses `BarbarianChance` as before. The tooltip and the game use the same calculation.

Mods can still enable barbarian cities through the `BarbarianCities` flag in the difficulty record regardless of the menu setting.

## Verification

- Tests on Win32 SDL covered single-player setup, a multiplayer lobby with Russian and English interfaces, and eight saves. Two single-player games retained their original setting after the profile option was changed and the games were loaded and saved again. The host and guest saves agreed on the setting.
- A diagnostic build called the army handler directly. At 5%, 10%, and 15%, rolls of 499, 999, and 1499 out of 10,000 respectively produced cities. Rolls of 500, 1000, and 1500 did not. No city appeared with a zero chance, with the option off, or with no entrenched units.
- Two multiplayer games ran on one computer using two instances of a diagnostic build and a local test transport. After setting up an entrenched unit on the host, we used the normal end-turn command. We deliberately advanced the random number generators to different values. On Marauders, when the host rolled 1500 and the guest’s next number was 1499, neither saw a city. With the values reversed, the same city appeared for both. Only the host rolled. The guest received the city over the network.
- Over 13 rounds with the option on and 3 with it off, both instances agreed on city counts, IDs, owners, coordinates, and population. The random number generator counters matched after each full round. Neither instance requested a resync.
- Button labels and tooltip descriptions are available in ten languages. We checked the string keys and encodings. The tooltip uses the game’s existing threat level names. Chinese and Japanese are disabled in the default language list. Forcing Chinese causes the game to stop while loading a font. The Japanese language pack lacks several files, including `Great_Library.txt` and `gl_str.txt`, which supplies the threat level names.

[Back to the issue list](BUGS.md)
