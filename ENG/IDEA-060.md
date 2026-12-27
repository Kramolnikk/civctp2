# Keep the adjacent order visible after removing a queue entry

Removing the last order from a long build queue scrolled back to the top. The previous order was selected below the visible rows. Removing another order meant scrolling down again.

## Steps to reproduce

Use a city with a build queue longer than the visible list.

1. Open the Build Manager and scroll to the end of the queue.
2. Select the last order and remove it. Check the selection.
3. Remove a middle entry, then all remaining entries. Reopen the window.

## Cause and verification

The original Activision editor already supported removing orders. In 2021 the editor started selecting an adjacent order after removal. Rebuilding the list still reset its scroll position. The editor now restores the previous position within the shorter queue and scrolls just enough to show the selected order.

Removing the last order keeps the previous one visible. Removing a middle entry selects its successor. An empty queue stays empty after reopening, with Remove and Clear disabled. Cancelling Clear preserves the queue and selection.
