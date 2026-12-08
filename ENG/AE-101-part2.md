# Cities cover raised improvements on nearer tiles

**Deferred; not included in the PR.** The implementation changes the draw order of mines, greenhouses, trading buildings, forts and ports. Road visibility must be resolved before inclusion: moving the entire mine image to a later layer lets it cover a road on the same tile.

## Reproduction steps

1. Find a large Industrial or Modern Age city.
2. Build a mine on an adjacent tile below the city on screen, with the two images overlapping.
3. Inspect the overlap at normal and reduced zoom.

With the original order, the large city sprite covers the foreground mine. The same overlap affects greenhouses, trading buildings, forts and ports in front of city walls. A nearer raised object should cover a more distant one, while flat fields should remain beneath units.

## Cause and proposed change

Mines and other improvements were drawn in the terrain layer before all cities. For mines, this order is already present in the Activision source of 28 October 2003.

In the deferred implementation, completed mines and raised improvements share the tile depth order of cities and resources. Greenhouses and trading buildings receive `DisplayLevel 1` in the base rules and AE_Mod; forts and ports also receive it in AlexanderTheGreat. Farms and Advanced Farms retain their flat layer. New construction markers draw over a completed raised improvement on the same tile.

`DisplayLevel` is an existing setting for ordering relative to roads. The save format does not change. The unresolved road overlap occurs because the entire mine, including its base, moves to the later layer.

## Verification

The same city was compared in the game: the foreground mine covers it at normal and reduced zoom. Greenhouses and trading buildings also received confirmation from manual testing.

In prepared scenes, construction markers remain visible over a fort at the start of work, during partial completion and after loading. For forts and ports, checks covered the rules records and shared draw order; this does not establish the appearance of every overlap in gameplay.
