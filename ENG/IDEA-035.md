# Remember list sorting after restarting the game

The game remembers the sort column and direction separately for 15 lists. For example, one tab can show the largest cities first while another shows the cheapest orders first.

| Window | Lists |
|---|---|
| Unit Manager | Unit Statistics, Tactical Info, advice |
| National Manager | Resources, Status, Specialists |
| Build Manager | Available units, buildings and wonders |
| Trade Manager | Market, exports, imports |
| Statistics, Science and Science Victory | Wonders, advances, cities with mainframes |

Sorting in the Build Manager changes the order of the available options. Orders already in the queue stay in place. When comparing empires, the game remembers the column position. After you scroll the flags, the table sorts by the empire now in that position.

## How to check

1. Open the National Manager (F2). Sort Resources by population in descending order and Status by rush price in ascending order.
2. Open Unit Statistics (F8) and sort by unit count, largest first.
3. Restart the game with the same profile. Reopen both city tables and Unit Statistics. Each retains its own order. Clicking the selected heading again reverses the order.

## Compatibility

Some lists used to revert to their default order when the window refreshed. The game now saves each change to the player profile immediately. The setting also applies to older games. The save format is unchanged.

`ListSort` stores 15 values in the order shown in the table. Column numbering starts at one. Positive values mean ascending order and negative values mean descending order. Zero or an unavailable column keeps the default order. Empty fields leave the other positions intact. The game fills missing fields with zeros the next time it saves the profile. If `ListSort` is absent, the game imports the earlier individual settings.

## Verification

We checked sorting in a network game between Windows and Linux. On Windows SDL, the visible rows in all three tables from the example matched pixel for pixel after a restart.

A separate check confirmed that all 15 lists recovered their settings. The Science Victory window retained its setting even with an empty list. We checked row order with 55 cities added to that list for the test in a diagnostic build.
