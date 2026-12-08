# Translucent improvement previews in the cheat editor

**This addition is outside the PR.** Selecting a terrain improvement on the cheat editor's City tab shows a translucent image over the tile under the pointer.

It follows the pointer, remains visible while the mouse is stationary, respects zoom and disappears over another window, when the tool is deselected or when the editor closes. Hovering builds nothing; clicking places a completed improvement normally.

## Preview behavior

The existing construction-preview mechanism is reused. The editor preview uses a neutral color and does not check cost or tile ownership. If the rules provide no image for that terrain, no preview appears. Ordinary construction retains its colored preview.

## Verification

The game interface was used to check Farm, Advanced Mine, Air Base, Fortification and Fishery. Checks covered moving between tiles, a stationary mouse, changing zoom, hovering over the editor, deselection and closing the window.

Pixel comparisons confirmed the image appearing and disappearing. Hovering left the map state unchanged; clicking created a completed farm. An open editor without a selected tool did not suppress the ordinary construction preview.

[Back to the task list](BUGS.md).
