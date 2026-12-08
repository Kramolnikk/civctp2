# Start a LAN game with a single connection

Starting a network room previously required a second connection even when playing on one computer. The host can now start a LAN game alone.

## Configuration

In `ctp2_program/ctp/userprofile.txt`:

```ini
AllowSinglePlayerLAN=Yes
```

It is enabled by default, including when an older profile lacks the line. `No` restores the previous minimum connection count. Changes apply after restarting the game.

The setting belongs to ordinary LAN and is also used by [multiple-local-player mode](IDEA-027.md). It does not waive connected participants' readiness or replace absent owners from a saved game.

## Verification

With `No`, the game blocked starting a room with one connection. After changing to `Yes` and restarting, the game began without a second connection. A new profile received the default value.
