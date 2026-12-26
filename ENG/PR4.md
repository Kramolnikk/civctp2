# Direct IP joins, lobby checks and save conversion between LAN and Hotseat

[Русский](../RU/PR4.md) · [Source branch](https://github.com/Kramolnikk/civctp2/tree/review/pr4-network) · [All 11 changes](https://github.com/Kramolnikk/civctp2/compare/cd60df8c35fad8c76e5abb2b38c60b28385bceac...f060c3509038fce4b4d9432c06604dc3d989e07f)

You can join a **TCP/IP LAN** game by address even if it is missing from the list. The lobby shows which game files differ between players. You can also move an ongoing game from LAN to Hotseat and back.

[![The English client shows the host address below the player list and identifies script.slc in the chat.](../assets/pr4/lobby-client.png)](../assets/pr4/lobby-client.png)

*The guest has joined the game. The host’s address appears above the chat, and the warning identifies a mismatch in `script.slc`.*

<details>
<summary>The same game on the host’s screen</summary>

The host plays in German. The warning identifies the guest and the same file, `script.slc`.

[![The German host sees the player name Vistula and the file script.slc in the chat.](../assets/pr4/lobby-host.png)](../assets/pr4/lobby-host.png)

</details>

## Joining by address

1. The host creates a game or loads a LAN save and shares the IPv4 address and port shown next to **Game Host** above the chat.
2. In the lobby, the guest clicks **IP...** and enters the address. If the players use different ports, the guest includes the host’s port, for example `192.168.0.152:23654`.
3. Joining works just as it does from the list. The game asks for a password if the host set one. LAN discovery remains available.

<details>
<summary>The IP field after restarting the game</summary>

The game remembers the address and port from the previous request. You can edit them before connecting.

[![The German LAN lobby with the host address and port already filled in.](../assets/pr4/join-by-ip.png)](../assets/pr4/join-by-ip.png)

</details>

## What players see before launch

**Different network protocols.** The game refuses the connection and explains why. This branch uses protocol `3`. Players can use different interface languages.

**Different game data.** The guest can still join. The chat tells both players which files to check. The host also sees which player has different data.

## Converting a save

In a turn-based LAN game, the host chooses **Save Hotseat Copy** on their turn. In Hotseat, **Save Network Copy** creates a LAN save. Both keep the turn order and AI slots intact. The original game stays available.

<details>
<summary>Both commands in the Options menu</summary>

**Quit** is now at the bottom center and **Cheat Mode** is just below **New Game**. Both screenshots use `HideButtonForNet=No`. Cheat Mode remains disabled in Hotseat.

**LAN → Hotseat.** The copy for play on one computer goes into `save/games`.

[![The host’s LAN Options menu with Save Hotseat Copy in the right column.](../assets/pr4/save-hotseat.png)](../assets/pr4/save-hotseat.png)

**Hotseat → LAN.** The network copy goes into `save/mp`.

[![The Hotseat Options menu with Save Network Copy in the right column.](../assets/pr4/save-network.png)](../assets/pr4/save-network.png)

</details>

## Changes by commit

The table follows the commit order from `cd60df8c3`. Direct IP joins depend on port selection. For save conversion, apply Hotseat → LAN before LAN → Hotseat. Profile settings live in `userprofile.txt`.

| Commit | Change |
| --- | --- |
| [`da7f570b3`](https://github.com/Kramolnikk/civctp2/commit/da7f570b397d908a69019655ce9359942cfbe466) | **LAN port.** `NetPort` sets the UDP port. The default is `21157`. Pass `-netport 23000` to override it for one launch. |
| [`4697cb326`](https://github.com/Kramolnikk/civctp2/commit/4697cb32650e50e3d8309814cdc085c89f3b57ce) | **Join by IPv4.** The **IP...** button works for new and resumed games. If the guest omits the port, the game uses the guest’s configured port. |
| [`24b8f517c`](https://github.com/Kramolnikk/civctp2/commit/24b8f517c3b06b5069fe01ec9a911667bbc0fbe6) | **Last address.** The game remembers the address once it sends the request. Canceling or entering an invalid address leaves the previous one intact. |
| [`bd64045a0`](https://github.com/Kramolnikk/civctp2/commit/bd64045a0db47330c0be17edfd307f43f7c4cb8e) | **Host address.** Everyone in the room sees the IPv4 address and port reported by the network driver. |
| [`0dc77e500`](https://github.com/Kramolnikk/civctp2/commit/0dc77e5002637848641dfa7afd719c8ce7289428) | **Connection errors.** The game distinguishes an invalid address, no reply within 10 seconds, a wrong password and a full room. Messages are available in nine languages. |
| [`01cc7f302`](https://github.com/Kramolnikk/civctp2/commit/01cc7f30269b362b3b6aed4c0ddc0ffbd3cbed2d) | **Protocol version.** The client checks the room’s version. The host rejects incompatible clients and reports each failed attempt once. |
| [`7e177358e`](https://github.com/Kramolnikk/civctp2/commit/7e177358ebe235e36a0ae96966b13f42987f7885) | **Game data.** The game compares checksums for 39 groups of rules and scripts. It excludes translations, graphics and sound. |
| [`ed1974e91`](https://github.com/Kramolnikk/civctp2/commit/ed1974e910bb312b64bf6ca05237591bbe32f468) | **Hotseat → LAN.** Human seats become network slots. The game supports 2–4 human players and up to 8 civilizations. |
| [`dfcdb7b6c`](https://github.com/Kramolnikk/civctp2/commit/dfcdb7b6c044562a24c6feb8cd646290d9c64609) | **LAN → Hotseat.** The host can save a copy of a turn-based game with at least two human players. |
| [`101c3fc17`](https://github.com/Kramolnikk/civctp2/commit/101c3fc17f16eaf82a6e2c92ed1ac858ef03b692) | **Chat length.** `ChatMaxLength` limits outgoing messages in bytes. The default is 1024, with a range of 1–4096. |
| [`f060c3509`](https://github.com/Kramolnikk/civctp2/commit/f060c3509038fce4b4d9432c06604dc3d989e07f) | **Saves and menus.** Both hosts and clients can save locally. Quit and Cheat Mode swap places in Options. `HideButtonForNet=No` also enables Load Game, Restart, New Game and Cheat Mode. |

These extra commands are handy for repeated manual tests in a regular build. They are off by default. They run locally and can interrupt a multiplayer game.

## Testing

- Players used Windows (DirectX and SDL) and Linux ARM64 (SDL) in actual LAN games.
- In a separate test, four players and one AI completed 20 full rounds on Windows SDL and Linux SDL (x86-64 and ARM64). The group resumed the game twice, once from a client’s save.
- Tests covered direct joins, rejection of incompatible protocols, warnings about different scripts and a round trip from LAN to Hotseat and back.
