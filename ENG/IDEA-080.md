# Identifying a game and its source save

Options shows two identifiers. They help match player reports even when the save has a different name on each machine.

| Field | Meaning |
| --- | --- |
| `game` | Game ID based on the initial random seed. LAN players see the same value after synchronization. |
| `from` | ID of the loaded file. A new game shows `new`. A client joining a restored LAN game sees `host`. |

## How to check

1. Save the game and open Options. Saving under another name leaves `from` unchanged.
2. Select a file in the load window and note its `ID`. After loading, `from` shows that ID and `game` stays the same.
3. In LAN, compare `game` on both machines. Check the file ID on the host.

The game uses the CRC32 of the file contents. Renaming a file preserves the ID. If the game cannot read the entire file, it shows `?`. Restarting on the same map can reuse the game ID. The save format stays the same.

Verified in single player and with two Windows SDL instances, including reloading without restarting. The [LAN log](IDEA-079.md) uses the same IDs.
