# Keep the selected city visible after sorting

Changing the sort order could move the highlighted city out of view. The table now follows it when a single city was selected and visible before the click.

## Steps to reproduce

Press F2 to open the National Manager with more cities than fit on one screen.

1. Select a city near the top of the table. Reverse the sort order by city name so that the city moves near the end.
2. Repeat on Resources, Status and Specialists.
3. Scroll manually until the selected city is out of sight. Change the sort order again.

## Cause and verification

The original Activision sort handler reordered rows while keeping the previous scroll position. In all three city tables the highlighted city now stays visible in both sort directions. If the player has already scrolled away, the list keeps its position. A group selection does not give priority to any one row.
