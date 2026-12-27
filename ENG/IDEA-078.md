# Keep playing with a ruin report open

A unit exploring ruins reports the result immediately. You can keep moving, select another unit or end the turn. If you leave the window open, it minimizes at the end of the turn. You can reopen the entry from the Messages tab next turn.

## Steps to reproduce

1. Move a unit onto ruins. Finding gold is a simple example.
2. Leave the report open and click End Turn.
3. On the next turn, open Messages, find the discovery and reopen the report.

Originally the window required confirmation even though the game had already determined the outcome. You can now leave it open until the end of the turn. You can still dismiss a report, and the normal message history limits apply. Returning to the site requires a separate navigation change.

## Cause and change

The original scripts define all seven ruin outcomes as modal alerts. Saved games contain their own scripts, so the message handler recognizes the reports in games already in progress. This covers gold, an advance, a new city, nomads, mercenaries, barbarians and empty ruins. The separate choice of what to research next and prompts with multiple answers keep their usual behaviour.

## Verification

In a diagnostic Windows SDL build we invoked the ruin handler for six outcomes and the scripted report for barbarians. All seven reports allowed play to continue. In a saved game with an embedded script, we left the gold report open, ended the turn and reopened it from the message log.
