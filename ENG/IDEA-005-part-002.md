# Support for 1024 sprite IDs

Mod authors can use IDs **0–1023** for cities, units, goods and effects. Each of the four sprite categories has its own table. Images load on demand. The [Balkan and African city styles](IDEA-005.md) also fit in the original range.

## Where the sprite ID was lost

The table had 255 slots, numbered 0 through 254. Even `GC255` fell outside that range. Saving imposed a second limit. The game used one byte each for the sprite ID and the unit database index. With a larger table alone, saving 256 would still have written 0, and 257 would have become 1.

The game also remembers how a foreign city looked the last time the player saw it. The tile snapshot has a two-byte field for the sprite ID. When loading a game, the engine uses this ID before requesting the image. If the city grows or changes style out of sight, the observer keeps the last known view until the next visit.

The network packet already carries the ID in two bytes. The client created the city with the received image, then tried to select it again without a valid city ID. That second lookup could replace the image with `GC000`. The client now keeps the received sprite. The packet layout and field widths are unchanged.

## Save compatibility

New saves default to **CTP0067** and use four bytes for each index. The engine can still read CTP0066 saves. Builds without format 67 support cannot open the new saves. Multiplayer participants need compatible builds and matching game data.

[The shared `USE_FORMAT_67` switch](https://github.com/civctp2/civctp2/commit/ec268f391ac8f559c8edaec04a2b9e8e83a708fc) enables AE’s existing writers for [map and vision planes](https://github.com/civctp2/civctp2/commit/b842df4220265eacbf8c0c2eb97ce76d253a2e2a), starting positions and [player state](https://github.com/civctp2/civctp2/commit/571f2391e6ed8a4be1415c3762bd9ae5c78299c9). Standalone maps use the `CTPMAP67` header. Building with `USE_FORMAT_67=0` retains the previous write format and the 254 limit.

## How to check

1. In a test mod, assign sprite IDs 255, 256, 257 and 1023 to units and cities. Supply the corresponding sprite files.
2. Scout another player’s city, then move the scouts away. Change the city’s appearance for the owner while it remains under fog of war for the observer.
3. Save and reload. Check the unit sprite, the owner’s current city image and the observer’s last known view.
4. In multiplayer, compare the city’s appearance on the first snapshot and after a refresh.

In a diagnostic Win32 SDL build, all four tables loaded IDs 255, 256, 257 and 1023. The loader rejected 1024. The game’s packet writer and client reader preserved all four IDs in a single process. Repeating the old lookup as a control returned 0 every time.

Across two reloads, the owner kept `GC255`, the observer kept `GC1023`, and both settlers kept `GU1023`. The test values in the player’s resource state also survived. Separate checks covered saving and loading a CTPMAP67 map and opening a CTP0066 game, saving it as CTP0067 and reloading it. In a deliberately inconsistent format 66 fixture, the actor held 0 and the tile snapshot held 220. The game recovered `GC220`.

In an earlier Hotseat test, the observer also retained the last known city image after the owner’s view changed.

## History

[Martin Gühmann prepared format 67 on July 24, 2009](https://github.com/civctp2/civctp2/commit/7cb504bd635f12ae611a6d77f982524a2cd5d3d9) for larger sprite IDs. The default build still wrote the older format. The extra lookup on the client is already present in the [2003 source import](https://github.com/civctp2/civctp2/blob/d614fbdf705db334a4b45037bbcc735142d22016/ctp2_code/net/general/net_vision.cpp).
