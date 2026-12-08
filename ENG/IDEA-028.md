# A single mechanism for changing civilization control

A civilization can be controlled by a local human, standard AI or a network participant. Game creation, the editor, scripts and network messages now change the active type through a shared method.

## Behavior

An ordinary transfer to AI clears the research-selection wait and notifies network participants. Applying a received type, temporarily switching roles in the editor or loading a save only assigns the role without broadcasting it again.

The existing `Player::SetPlayerType` distinguishes an ordinary control change from `AssignOnly`. Direct external writes to the active type are blocked. Packet formats and saved role representation remain unchanged.

## Verification

The old version saved hotseat with humans in slots 1 and 2. The new version loaded it, preserved roles after editor use, then transferred slot 3 to a human and slot 2 to AI. The old version read the new save with the correct assignments.

Checks covered chat and console commands, SLIC changes, starting PBEM and the Alexander the Great scenario. Simple assignment preserved the research wait, while ordinary transfer to AI cleared it.

In LAN, local assignment was not broadcast. An ordinary transfer appeared on the other participant, and a received message made the client's own seat locally human.

Use of the shared method in [multiple-local-player mode](IDEA-027.md) preserves this distinction between assigning a role and transferring control.
