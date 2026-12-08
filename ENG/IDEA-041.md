# Separate autosaves and quick saves for similar leader names

Autosaves and quick saves for leaders whose names share the same first six bytes receive different filenames. Short names retain their previous spelling. Identical full leader names still share a slot.

## Behavior

A stable suffix calculated from the full name is appended to the old prefix for long names. Quick loading first looks for the new file, then the legacy file without a suffix. Existing files are not deleted.

In LAN, the current and previous autosaves use the empire's default manual-save folder, retaining the suffix in their filenames.

The former six-byte truncation is present in the Activision source import of **28 October 2003**.

## Verification

Games named TesterAlpha and TesterBeta created separate quick saves; writing the second did not change the first. After advancing a turn, Ctrl+L restored the correct saved game for each leader.

In LAN with a human and AI players, the current and previous autosaves appeared beside the manual save. The network load screen opened the current autosave from that folder.
