# Switch a hotseat civilization between human and AI control

The built-in cheat editor can transfer an existing civilization to AI control and return it to a human. This allows an absent participant to be replaced temporarily. Hotseat must retain at least one human player, so transferring the last human to AI control is blocked.

## Usage

1. Create a hotseat game with multiple human participants.
2. Change one participant to AI in the editor and close it.
3. Return that participant to human control the same way when needed.

The role persists after closing the editor, saving and loading. If the current player is transferred to AI control, the AI completes that turn and the next human receives the usual Ready prompt.

## Verification

Gameplay checks covered switching to AI and back, retaining the role after loading and preventing transfer of the last human. Transferring the current player to AI completed that turn and opened Ready for the next participant.

The player's permanent role is stored separately from temporary control changes within the editor.
