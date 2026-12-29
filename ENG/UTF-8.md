# Line wrapping, tab stops and glyph rendering in UTF-8

[experiment/utf8-master](https://github.com/Kramolnikk/civctp2/tree/experiment/utf8-master) · [Русский](../RU/UTF-8.md)

## [e1dd34b52](https://github.com/Kramolnikk/civctp2/commit/e1dd34b5227a0bd5f2a5dc12b178fd9e526b42a2) · Wrapping and shortening text

Text fields, line wrapping and truncation now share the same rules for character boundaries. A letter and a separately typed accent stay together. Wrapping only needs to scan up to the break. Tooltips and text fields can measure part of a string without copying it.

## [5698383cb](https://github.com/Kramolnikk/civctp2/commit/5698383cb9a9b67a400ebb517d74999c9332cef4) · Tab stops on first display

Start the game and open the Great Library. Search for Electricity, then Battleship, and repeat both searches. At 1024 × 768 the Modern Age label used to shift three pixels to the right on the second search for Electricity. In Russian, repeating the queries «Электричество» and «Линкор» shifted the «Плазменный эсминец» label one pixel to the right in the results for «Линкор». Both labels contain a tab between the words. The engine now uses the correct tab stop on the first measurement, so the labels stay in place.

## [5ed378294](https://github.com/Kramolnikk/civctp2/commit/5ed37829443f3e4f47fc4e2b9e1eb989649e1b77) · Tall glyphs and their neighbours

In 10-point Times the top of the Cyrillic letter Й needed one extra row of pixels. Depending on the loading order, neighbouring glyphs could also be distorted. The cache now accounts for the full glyph height and the width of the block FreeType writes. Line spacing stays the same.

## Testing

The [2003 source import](https://github.com/Kramolnikk/civctp2/commit/d614fbdf705db334a4b45037bbcc735142d22016) already checked the tab interval before initialising it and reserved space using the visible glyph width. Both issues were reproduced on the UTF-8 branch.

Text fitting was checked on 54,271 interface strings across nine languages. Editing was tested in all three save dialog fields on Linux ARM64. For eight font faces at sizes 3 through 48, loading glyphs in forward and reverse order produced the same pixels as rendering each glyph in isolation.
