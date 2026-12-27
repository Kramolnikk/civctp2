# Finding the cause of a LAN resync

The regular game build records which check triggered a resync. If the client requested it, look for details in the client log. If the host initiated it, start with the host log.

## Reading the log

1. Set `EnableLogs=Yes` in `userprofile.txt`. The default `LogFormat=TXT` writes to `logs/logfile.log`. For a table, set `LogFormat=CSV` and open `logs/logfile.csv`.
2. After a rollback, find the [game ID](IDEA-080.md) in Options. Match the game, player and their turn on both machines. In TXT, `5AA01986/F1A857BE H T38 P2` identifies the game and original save, the host and player 2’s turn 38. A client is marked `C`.
3. Find `resync`. The `local` field shows the value before the check. The `received` field shows the value sent over the network.

For example, the host received a request with code 5, which covers city statistics. The client recorded the specific difference.

```text
happy.stats city=10000017 happiness local=77.2 received=78.2
```

The peers can diverge earlier. In a replay without the [army movement and grouping fix](https://github.com/civctp2/civctp2/pull/542), an archer left the garrison only on the client. The preceding entries help explain cases like this.

| Search for | What happened |
| --- | --- |
| `withdraw` | `signed` marks the start of a troop withdrawal agreement, `ended` its end. `player` owns the troops and `border` owns the territory. |
| `via` | `confirm` means the player agreed to break the agreement. `auto` means the game recorded a violation automatically. With `notice` or `delta` the client received a host update. Check the host log for the reason. |
| `held army=` | The agreement stopped the army on the tile shown in `at`. The `target` field identifies the tile the game checked. With the fix, movement checks the next step. |
| `position army=` | The expected tile (`expected`) and the unit’s position (`actual`) differed during grouping. Without the fix the host logs `group`. With the fix, it starts a `resync` with reason `group-request.position` (G key) or `group.position`. |
| `code=1 reason=change-army.mismatch` | The unit’s army on the client matches neither the previous nor the new army. Compare `current`, `old` and `new` in the client log. |
| `move.no-direction` | The game could not determine a direction. `orderPoint` is the tile stored in the order, sometimes the start of the path. `step` is the step index, or −1 for a direct order without a path. |

## Rejected special orders

If a red circle with a slash appears, look for `refused` in your own log. This also works in single-player games. For example, `BombardOrder out-of-range` means the target was beyond bombardment range. The entry `gold=100/210` means the player had 100 gold and needed 210.

The `at` and `target` fields show the army’s position and the order’s target. The `mp` field gives the lowest remaining movement in the army, `used` counts units that have already used a special action and `queue` counts queued orders. Bombardment, inciting a revolution and inciting a slave uprising report the specific reason. Other orders may report the generic code `illegal`.

## Format and size

Timestamps use UTC. `start` records the platform and build. New and loaded games record their mode. Single-player games use `single`, hotseat games use `hotseat`, play by email uses `email` and network games use `multiplayer`. The `exit` event marks shutdown. Resyncing does not log another game start.

CSV has eight fields and no header. Empty values keep their place in each row.

```text
time;game;from;side;turn;player;event;details
```

`LogSizeKB` sets a separate limit for each format. The range is 1–1024 KiB, and zero disables the log. The current file and its archive each get half the limit. The default is 64 KiB, or 32 KiB per file. When the next entry would exceed that limit, the game replaces the archive (`logfile.old.log` or `logfile.old.csv`) with the current file and starts a new one. Diagnostics add no network messages.

## Testing

Replaying a failed grouping on Windows SDL produced five host events and three client events in three turns. The five host events take 532 bytes in TXT or 522 bytes in CSV. We checked both formats when loading a single-player save, a hotseat save and a play-by-email test save.

We tested TXT and CSV logging on Windows, Linux AMD64 and Linux ARM64. On all three platforms, the game loaded a save and exited normally without write access to `logs`.

Just for fun, I also queried the CSV as a foreign table in PostgreSQL.
