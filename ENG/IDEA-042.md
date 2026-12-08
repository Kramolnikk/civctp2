# Surrender to a selected player

During their own turn, a player opens **Options → Surrender**, selects another living civilization and chooses what happens to all their cities:

1. Transfer them to the selected player.
2. Transfer them to the barbarians.
3. Destroy them.

In every case, the surrendering player's units are disbanded and their civilization is eliminated. The beneficiary may be human or AI. If one ordinary civilization remains, it receives the standard conquest victory. Barbarians do not count; with two or more surviving civilizations, the game continues.

## Confirmation and restrictions

The button is also available in Options opened with Esc. Confirmation names the beneficiary, city policy and loss of units. It cannot be disabled with “don't show again.” Cancellation preserves the world.

Surrender is unavailable outside the player's turn, in the editor, after victory or defeat, or without an eligible beneficiary. No automatic AI surrender decision was added. New labels currently use English in every language set.

The existing surrender function previously performed no action. The addition uses standard city transfers, disbanding and game completion. Defeat is applied after all cities and units are processed so that losing the last city does not interrupt the operation.

## LAN and saves

The client sends its selected terms; the host validates them and changes the world. Participants receive the same result. New network commands require matching updated builds on every participant. The save format is unchanged.

## Verification

All three city policies were checked through the game handler in prepared two- and three-player games with human and AI beneficiaries. Checks covered cities, removal of units and the correct victory or continuation outcome.

Interface checks covered cancellation of every option, mandatory confirmation, reopening and confirmed city destruction.

In LAN with a Windows host and Linux ARM64 client, transferring cities to barbarians with two sides awarded victory to the host. Transferring them to the host with three sides kept the game running; after the defeated client left, the host continued its turn. The network save restored the transferred city and excluded the surrendered side from participants.

[Back to the task list](BUGS.md).
