# City buildings overlap the front wall

**The change is deferred and excluded from the bugfixes PR. The retained implementation is used in the combined game version.**

Large city buildings can cover the wall's front outline. In futuristic cities, parts of buildings protrude over the front panel that should stand in front of them.

## Reproduction steps

1. Build walls in a Greek Renaissance land city of about population 20 or a late-era city with futuristic buildings.
2. Inspect the front wall at full and reduced zoom.
3. To check neighboring terrain, place a mountain on a tile nearer to the viewer.

**Before:** buildings overlap the front wall outline.

**Result of the retained implementation:** the back stays behind the city and the front passes before the buildings. Nearer mountain terrain remains in front of the wall.

## Cause and implementation

The entire wall was drawn before the city. This order is present in the 2003 source code for the ordinary wall and since August 2004 for the special late-era wall.

The wall is split into two passes using the same artwork and coordinates. Its front accounts for opaque terrain in the three nearer tiles; forests and jungles do not cut sections out of it. Under fog, remembered terrain type and artwork are used.

Terrain masks are reused in a bounded cache cleared when the tileset changes. No additional traversal of all cities is introduced.

## Verification

Ordinary and late-era walls were checked in game with different city sizes at full and reduced zoom. The front panel stayed before the buildings. Prepared city memory was also checked under fog of war.

Clipping behind nearer mountains and excluding forests and jungles were checked through rendering functions with game assets, including current visibility and remembered terrain. This does not change individual city artwork's tile anchors.
