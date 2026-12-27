# Keep the assigned research when dismissing the research window

When you acquire the technology you are researching, the game suggests the next one. Previously, you had to confirm the choice even if you wanted to keep the suggestion. Closing the window programmatically could leave the game paused.

## How to keep the suggested technology

1. Acquire the technology you are researching, for example from a ruin, while other technologies are available.
2. Note the suggested technology and highlight a different one.
3. Press Esc or click Cancel. You can also right-click if you have enabled that option for closing windows.

The assigned technology remains your research project. To accept the highlighted technology, click OK or double-click the entry. If technologies are available but the game could not assign one, you still need to choose one.

If you have already clicked End Turn, the game waits for the window to close and then continues processing the remaining orders. There is no need to click End Turn again.

## Why the game could stay paused

[#484](https://github.com/civctp2/civctp2/pull/484) made local games wait for the player’s decision. Assigning a technology could release that pause. Simply closing the window could not. The game now releases the research pause when the window closes. The rules for choosing a technology automatically are unchanged.

## Testing

On Windows SDL the single-player autotest in [#541](https://github.com/civctp2/civctp2/pull/541) stalled on turn 20 after a discovery. With the game fix, the same unmodified autotest completed 25 turns. A separate diagnostic build covered cancelling and confirming a choice, disabling right-click dismissal and continuing a pending turn after closing the window.
