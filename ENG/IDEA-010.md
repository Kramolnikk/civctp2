# Actual gold losses from piracy on the empire screen

Below the economic summary, the empire window's Domestic Policy tab shows two values for the selected player:

- actual piracy losses from the end of the previous turn to the start of the current turn;
- total actual losses for the entire game.

These are losses already incurred. The trade window separately shows expected losses on active routes. Closing a plundered route does not erase its incurred losses from the totals.

## Usage

1. Open the empire window after income is collected.
2. Compare losses for the last interval and the entire game.
3. End the trade or piracy and complete the next interval without losses.

The last-interval total becomes zero while the overall total remains. Viewing the window does not change the values, and saving and loading preserve them. An older save without this data starts both values at zero.

## Accounting and display

In LAN, the host records losses and sends the resulting values to clients when losses accrue, the interval changes or the game is restored. The client does not count them again. Participants need matching updated builds.

The counters appear only on Domestic Policy and redraw correctly when switching tabs or hovering over them.

## Verification

In gameplay, a route losing one gold produced 1/1. These values survived loading; the next loss-free interval produced 0/1.

LAN checks covered both directions: the host plundering the client and the client plundering the host. Normal income processing produced matching values on both sides without doubling. Loading, resynchronization and route closure retained the overall total and correctly cleared the next interval.

In the empire window, counters remained readable after reopening, switching tabs and hovering. They did not appear on Government.
