# Center city labels on the map

Short city names such as Sioux appeared too far to the left. The game drew the name starting at the left edge of the tile. The [2007 code](https://github.com/civctp2/civctp2/commit/ddb99bd4254fa3376aa559d1d7e9071a3e9de039) used this anchor, and the [2020 revision](https://github.com/civctp2/civctp2/commit/a123264bdcb5c5d9ca2f5ea2fd22794f931d284f) kept it.

## What changed

For your own cities, the game centers the wider of the two rows over the tile. The name and production rows share a left edge. The calculation includes population, turns to growth, turns to completion and icons inside the frame.

Foreign cities hide the growth estimate. To balance the population on the left, the calculation allows the same space on the right. For example, in “20 Bordeaux” without icons inside the frame, the word Bordeaux sits over the center of the tile.

## Verification

Compare your own and foreign cities at different zoom levels with populations of 9 and 10. Toggle the production display for your own cities.

Across 48,000 combinations of dimensions, the center of a foreign city name and its internal icons was within half a pixel of the tile center.
