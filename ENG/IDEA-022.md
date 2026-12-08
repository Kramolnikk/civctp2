# Save chat history with the game

**Proposal; not yet implemented in the game.**

Chat history would be retained with the game so that missed messages can be read after loading or reconnecting without repeated notifications.

## Proposed behavior

The `ChatSaveMode` setting selects storage:

| Value | Storage |
|---|---|
| 0 | Do not save chat |
| 1 | History inside the game save |
| 2 | A text file named `<save-name>.chat` beside the save |

A message retains its turn, author and read status. Reloading does not create duplicates, and disconnecting an external reader does not destroy the archive.

One archive can correspond to several successive saves. Renaming a file should not lose its history association; restoration must confirm which game the history belongs to.

## Implementation conditions

Older saves must continue to load. A write failure or damaged archive must not corrupt the game itself. Storage before the first save and rules for private messages need to be defined.

Validation should cover every storage mode, renaming and overwriting files, duplicate-free reloading and retaining read status after restarting.
