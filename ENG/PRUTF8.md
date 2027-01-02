# Use UTF-8 for game text and translations

Moving to UTF-8 lays the groundwork for **supporting any language**, including Chinese and Japanese. The project already includes translation files for both languages, but both remain disabled in the game.

Using a single encoding **simplifies the code and makes it easier to maintain**. The engine handles text the same way across translations, so adding a language no longer requires configuring a separate code page.

## Changes

- The engine, translations for ten languages and text in the bundled scenarios use UTF-8. Text input, search, sorting and line wrapping handle Unicode characters. An optional GNU Unifont installation supplies glyphs missing from the primary fonts.
- Chat and player names can mix writing systems. A save named `Český — город 上海.sav` can be opened after switching languages. The file path and the label shown in the menu remain separate, as introduced in #529.

**One example of simpler, more reliable translation** comes from [PR #541](https://github.com/civctp2/civctp2/pull/541), where Martin had to restore diacritics in the [Czech](https://github.com/civctp2/civctp2/commit/48283531f00440d29790b4cc82813198e1c043d4) (`Začátečník`) and [Polish](https://github.com/civctp2/civctp2/commit/6534618748d210fd38d9ec6151911b58a0c1c451) (`Początkujący`) New Game tooltips. With UTF-8, translators no longer need to [simplify spelling](https://github.com/civctp2/civctp2/commit/3e44dd242ea8c496c9a94a4f8179699e73262c61) to work around the limits of single-byte text rendering.

## Compatibility

- This branch uses its own save format. It cannot open saves from `master`.
- The network protocol version has been changed to `4`.

## Verification

Tested on Windows and Linux.

## Additional multiplayer changes

- [`6bc6e4b23`](https://github.com/Kramolnikk/civctp2/commit/6bc6e4b23ad1116c4514ee2b0f65ca689cfd4859) — Each player sees default civilization and AI leader names in their own language. Names chosen by players are preserved exactly as entered.
- [`d5d6deb66`](https://github.com/Kramolnikk/civctp2/commit/d5d6deb66482b741d28bba091cfaf3d214eb7149) — The game sends a translation key alongside each automatically assigned city name so scripts can recognize the city across languages.
- [`c6c5174f1`](https://github.com/Kramolnikk/civctp2/commit/c6c5174f1ef4aab1a3bb2789b866ce1161dc20a2) — The host receives army names from their owner and restores them when the owner reconnects.
- [`87d3908e6`](https://github.com/Kramolnikk/civctp2/commit/87d3908e6d58da36d82eeab43e1583dd5ff0e428) — Diplomacy synchronization sends translation keys instead of numeric string IDs.

The switch to UTF-8 does not require these four changes. We included them in this PR to avoid implementing and testing each change twice, first for the single-byte version and then for UTF-8.
