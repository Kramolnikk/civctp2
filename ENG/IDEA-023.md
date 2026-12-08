# Order a settler to travel to a tile and found a city

**Go Found City** combines movement and subsequent city founding in one order. The button uses the standard founding icon and appears immediately to the right of Move in the top row. A left click selects a suitable tile; a right click cancels target selection.

On arrival, the normal founding action checks whether the tile is valid. If it must wait for the next turn, the order remains queued. Saving and loading preserve the route and task.

## Verification

A settler received a distant target, then the game was saved and loaded. The settler reached the selected tile and founded a city.

Right-click cancelled selection without queuing an order. A tile already containing a city was rejected, and the button was unavailable for a combat unit.

For comparison, ordinary [joining a city with a settler](GF-014.md) from a distance was checked: population increased from 1 to 2 on arrival.
