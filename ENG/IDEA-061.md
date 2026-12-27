# Show the selected city when switching National Manager tabs

Each table has its own sorting order. A city near the top of one table can be near the end of another. The selection survived a tab change, but its row could be outside the visible area.

## Steps to reproduce

1. Open F2 with more cities than fit on one screen. Sort Resources and Status by city name in opposite directions.
2. On Resources, select one city near the top.
3. Switch to Status, then Specialists and back to Resources. Check whether the highlighted city is visible.

## Cause and verification

The tab handler dates back to the original Activision source. It updated buttons without scrolling to the selected row. With one city selected, the newly active table now moves just enough to show it. A group selection leaves the scroll position alone.

The screenshots show the highlighted row in the table. The lower panel can still show a different city.

| Before | After |
|---|---|
| ![Before](../assets/IDEA-061/cities-before.png) | ![After](../assets/IDEA-061/cities-after.png) |
