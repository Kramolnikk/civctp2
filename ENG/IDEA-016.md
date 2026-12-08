# Immediate and deferred diplomacy in hotseat

Hotseat can choose when another human answers a diplomatic proposal: immediately or on their next turn. The mode is saved with the game.

## Behavior

With immediate diplomacy, the screen is blanked and the recipient receives control of the dialog. They can accept, reject or counteroffer; the number of counteroffers is unlimited. Once the conversation ends, control returns to the initiator on the same turn.

With deferred diplomacy, the recipient answers on their own turn after Ready. Deferred mode is off by default.

Deferred Diplomacy is available in hotseat participant setup and in Settings → Gameplay. Both controls share one value. Changing it during a game affects subsequent negotiations without passing the turn; changing it during an active immediate conversation is blocked.

A new game uses the selected preference. Loading restores the saved game's mode even if the general preference has since changed.

## Verification

Gameplay checks covered an immediate conversation with screen blanking, successive counteroffers, acceptance and rejection. Control returned to the initiator without advancing the turn. In deferred mode, the recipient received the proposal after Ready on their own turn.

Checks also covered agreement between the two controls, retaining the preference after restart, creating games in both modes, switching an ongoing game and loading a save with the opposite general preference.
