# Diplomacy, rankings, city and unit management

Twelve interface changes, each in a separate commit.

| Change | How it works |
|---|---|
| Tone selection | Click any of the five tone labels on the first step of a proposal. Hover over the label to highlight its selector. |
| Obsolete wonders | Once a civilisation discovers Cavalry Tactics, the Great Wall appears in grey in the city window. Its row remains selectable. |
| City limit | On the Domestic Policy tab of the Empire Manager (F1), the city count turns red when it causes a happiness penalty. Under Tyranny, the limit is 10 populated cities. The penalty starts with the 11th. |
| Ruin discoveries | You can keep playing with a report open. It minimises at the end of the turn. Reopen it from the Messages tab next turn. |
| Queue removal | Remove the last order in a long queue. The previous order stays selected and visible. |
| Changing tabs | In the National Manager (F2), the selected city stays in view even when tabs use different sort orders. |
| Ranking graph | Click a legend entry to hide or restore an empire. Each turn, the visible empires share 100% of the Zero Sum Graph in proportion to their weights. The line graph keeps its scale. Keep selection remembers the visible empires when you close the window. You can show new ones manually. The Original nations filter limits the list and both graphs to the starting empires. Loading a game resets both buttons. |
| Insufficient gold | A rush price turns red if funds fall short. This also applies to the total below the table. |
| Price comparison | On the Status tab (F2), click the coin to sort cities by the cost of rushing the first order. Rows without a price always come last. |
| Sorting | The list follows a single selected city if it was in view. The scroll position stays put for a group or if you scrolled away from the selection. |
| Remembering sort order | The game remembers the sort column and direction for each of 15 lists, even after a restart. |
| Finding units | Double-click a row in Unit Statistics (F8) to locate a unit on the map. Double-click again to select the next unit of the same type. |

## Compatibility

Game rules, price calculations, the save format and the network protocol are unchanged. The player profile stores the sort order. Update the interface layouts and translations with the game for the new buttons and price column. Original nations is disabled in older games without the starting roster marker.

## In-game checks

We tested the changes on Windows (SDL and DirectX), on Linux (SDL on x86-64 and ARM64) and in network games between Windows and Linux.

The game no longer refreshes a closed Statistics window at the start of a turn. Rankings load only once when you first open the window. All tabs refresh each time you open it.

On turn 517, the ranking listed 31 empires, including three that had been eliminated. We hid two empires and checked all 13 categories. The Zero Sum Graph showed no gaps. Once all empires were visible again, both graphs matched the originals pixel for pixel. The score stayed at 15,770.

**We noticed no slowdown when using the graphs.** The table shows median times from 123 measurements per operation on Windows Final-SDL.

| Operation | Zero Sum Graph | Line graph |
|---|---:|---:|
| Hide or restore one empire | 0.56 ms | 1.02 ms |
| Update the graph | 1.35 ms | 1.86 ms |
| Populate the Ranking tab | 5.45 ms | 5.69 ms |
