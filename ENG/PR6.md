# Language support in DirectX and SDL

[Details and screenshots](BUGS.md) · [Русский](../RU/PR6.md)

I started with a Windows font setting on 18 November. @cue4u and I independently took the same approach and both wrote code page tables by hand. Thank you, Martin, for [suggesting](https://github.com/civctp2/civctp2/pull/523#issuecomment-8032747070) that we let the system do the conversion and put the choice in the language database. And a special thanks to @cue4u for [#523](https://github.com/civctp2/civctp2/pull/523). Using a numeric `CodePage` field and building names such as `CP1254` from that number let me remove the last fixed list of code pages from #529.

This version builds on [cue4u’s change](https://github.com/civctp2/civctp2/commit/b977fd76e667d0f0ed98fcf7ab9df26833eb1680). In #523 the bitmap font already reads letters in the game’s language. Here the same choice applies to measuring and wrapping lines, entering text and converting it back.

## What players will see

Select the Greeks in German **DirectX** on Windows with system page 1251. Before you type anything, you see “Alexander der GroЯe”. In the German file `DF` means ß. The Windows field read it as Я. Changing the font could no longer recover the letter. The field now receives Unicode text and the game reads it back in 1252.

In the Polish **SDL** game, type `Łódź`. Keeping only the low byte of each character gave “Aódz”. The input and clipboard fix in #529 preserves all four letters.

| With #523 | With #523 and this revision of #529 |
|---|---|
| ![DirectX · Alexander der GroЯe](../assets/AE-248/de-before.png) | ![DirectX · Alexander der Große](../assets/AE-248/de-after.png) |
| ![SDL · Aódz](../assets/AE-246/pl-before.png) | ![SDL · Łódź](../assets/AE-246/pl-after.png) |

## One choice for the language pack

`CivPaths` passes the number from the loaded language record to `TextEncoding`. It builds a table once using `MultiByteToWideChar` on Windows or `iconv` on Linux. To use another ASCII-compatible single-byte page, put its number in `Language.txt` (e.g. `CodePage 1254`) and supply matching resources. The system must support the page and the font must have the glyphs. If the page is missing or unsuitable, the game uses the value of each byte as its character code.

In [two test packs](AE-237.md), the same byte `D0` gave Ğ in 1254 and Š in 1257 without a rebuild. The previous #529 stopped at 1253. Both samples use English resources and are excluded from this PR.

Inside the game ß still takes one byte `DF`. On the SDL clipboard it takes two, `C3 9F`. `Next` and `Previous` locate character boundaries for the field. A future move to UTF-8 could change text traversal in one place. Save and network formats stay the same.

## One change per commit

| Area | What changes |
|---|---|
| [Console help](IDEA-072.md) | Only `_PLAYTEST` builds load the 287 strings, after the regular strings receive their IDs. |
| [Windows fonts](IDEA-026.md) | `FontCharset` selects the GDI character set independently. |
| [Game language](AE-237.md) | Fonts, measurement and input share a decoder. Corrects 12 Czech and Polish entries. |
| [SDL fields](AE-246.md) | Typing, copying and cutting preserve letters. An invalid paste leaves the selection intact. |
| [SDL labels](AE-247.md) | Centered labels in the command window use the game’s bitmap font. |
| [DirectX fields](AE-248.md) | Names and search queries pass through Unicode Windows controls. |
| [Chat](AE-249.md) | The name and message are drawn separately in the history and above the map. |
| [Save names](AE-250.md) | Loading, overwriting and deleting use the selected entry’s exact path even when two labels look alike. |
| [Diplomacy](AE-252.md) | Tribute and technology sale reports name both parties. |
| [Trade](AE-253.md) | The alert names the city at its route limit. |
| [System language](AE-254.md) | Word selection works even when SDL returns no preferred languages. |
| [Word boundaries](AE-255.md) | Caret movement and selection recognize the letters inside `Große`. |
| [Help background](AE-256.md) | SDL console text stays legible over unexplored tiles. |
| [Build queue](AE-257.md) | The map reads “Pusto” in Polish and “Prázdno” in Czech. |
| [Scenarios](IDEA-073.md) | Five packs and six scenarios have localized titles and descriptions. Loading still uses the original names. |
| [Great Library search](AE-268.md) | Search uses the language’s case mapping and handles “Электричество” without closing the game. |

## Checks and compatibility

I checked all seven enabled languages and the separate [Russian translation](https://github.com/civctp2/civctp2/pull/531) in Win32 DirectX, Win32 SDL and Linux SDL on x86-64 and ARM64. On each platform all 1,024 values for pages 1250–1253 matched an independent conversion in both directions.

In a four-machine game with page 1251 on all four, everyone could read names and messages. For chat on the map, Windows uses the system code page and Linux uses the game’s language page. With different pages the same bytes can produce different letters. Network packets still carry no code page identifier.
