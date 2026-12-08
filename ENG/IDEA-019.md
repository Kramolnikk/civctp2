# Diagonal mouse scrolling at screen corners

When the pointer enters both horizontal and vertical scrolling zones, the map moves diagonally. At the middle of an edge, movement remains limited to one axis.

Both directions are calculated independently and passed to the normal scrolling handler. World-edge limits and the [configured interval](IDEA-009.md) are preserved.

## Verification

In the running game, the pointer was placed in each of the four corners and at the middle of each edge, then the normal scrolling handler was called. Corners moved the camera along both axes in the appropriate direction; edges changed only the corresponding axis.
