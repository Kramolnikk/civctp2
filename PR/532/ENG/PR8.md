# Scenario startup and the Alexander campaign

[All reports](../../ENG/BUGS.md) · [Русский](../RU/PR8.md)

Six fixes cover Alexander’s data and the events in Sogdia. Three address problems with resuming a campaign. One more restores startup for three scenarios that use the shared AI build lists.

## Scenario titles and descriptions

The [scenario picker](IDEA-073.md) now shows five packs and six scenarios in the selected language. This includes English, German, French, Italian, Spanish, Polish and Czech. [#531](https://github.com/civctp2/civctp2/pull/531) supplies the Russian text.

Each language can supply its own `packlist.txt` for a pack and `scenario.txt` for a scenario. The first line holds the title and the second holds the description. If the file is missing or either line is empty or too long, the game shows both original lines. Saved games still use the original scenario name.

## Shared AI build lists

- [AE-263](AE-263.md) — AE Mod 0.03, The Magnificent Samurai and Nuclear Detente load without a missing unit error.

## Starting the Alexander campaign

- [AE-238](AE-238.md) — The shared AI strategies can find the scenario’s flanker list.
- [AE-239](AE-239.md) — Spanish and Italian use the scenario’s English files where a translation is missing.
- [AE-243](AE-243.md) — The diplomatic proposal window shows the emissary’s portrait.

## Sogdia

- [AE-242](AE-242.md) — The countdown to the revolt advances while Macedonia holds both Baktra and Marakanda.
- [AE-241](AE-241.md) — Marrying Roxane can bring peace or leave the option of bribing the leaders.
- [AE-240](AE-240.md) — The full bribe offer includes the price of 1,000 gold.

## Resuming a campaign

- [AE-244](AE-244.md) — The game restores the selected scenario’s databases when loading a save.
- [AE-245](AE-245.md) — After a reload the scenario recognizes Alexander’s first defeat and gives him a second chance.
- [AE-262](AE-262.md) — Loading a save from the map closes the old game before replacing the scenario databases.
