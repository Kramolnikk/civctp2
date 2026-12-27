# Hide individual empires on the ranking graph

Overlapping lines make it hard to compare two empires. Click a name or square in the legend to hide an empire. Click again to bring it back. A grey name and an empty square mark a hidden empire.

The line graph keeps its scale. On the Zero Sum Graph, the combined weight of the visible empires represents 100% on each turn. Their bands fill the graph in the same relative proportions. A single visible empire fills the entire plot. Hide all empires and only the frame and axes remain.

The Keep selection button below the legend retains your choice of empires when you reopen Statistics. It is off by default. A green light shows that it is on. With Keep selection on, a new empire appears unchecked in the legend. You can turn it on manually. Even an empty selection is preserved.

In the bottom row, the Original nations button sits between the graph switch and Keep selection. It limits the legend and both graphs to empires present at the start of the game, including those later eliminated. Turn the filter off to bring back later empires with their previous check marks. The filter stays on when you close the window. Keep selection controls whether individual choices persist. Loading a game clears both buttons and resets the selection.

If the only empire shown on the Zero Sum Graph joined the game later, its band also covers the turns before it appeared.

| Overall ranking for four empires | Second empire hidden |
|---|---|
| ![All four bands visible](../assets/IDEA-062/shares-all.png) | ![The blue, green and pink bands fill the graph](../assets/IDEA-062/shares-middle.png) |

## Steps to reproduce

1. After several turns, open Statistics (F9), select the Ranking tab and choose Overall.
2. Switch to the Zero Sum Graph. Hide an empire in the middle of the list and compare the remaining bands.
3. Change the category and switch back to lines. Both graph styles retain your choices in the legend.
4. Return to the Zero Sum Graph, leave one empire visible and then hide it. Restore the empires one at a time and select Overall again.
5. With Keep selection off, hide an empire and reopen Statistics. All empires are visible.
6. Hide two empires, turn on Keep selection, close the window and reopen Ranking. Both empires remain hidden.
7. Change the selection and reopen the window. The most recent selection is retained. Turn the option off and reopen the window. All empires are visible again.
8. Start a game with room for additional empires. Once a new empire appears, turn on Original nations. Its row and band disappear. Switch categories and graph types, then turn the filter off. The empire returns with its previous check mark.

![Two empires remain hidden after reopening Ranking](../assets/IDEA-062/keep-selection.png)

| Five empires after a new nation appears | Only the four original nations |
|---|---|
| ![Five empires after a new nation appears](../assets/IDEA-062/later.png) | ![Only the four original nations](../assets/IDEA-062/original-only.png) |

## Cause and verification

In the original Activision interface the list served as a legend. It now controls which series are visible. Each empire’s weight is still its value for the turn plus one. Whenever the selection changes, the graph recalculates shares across the visible empires. The recorded history and the underlying values stay intact.

At game start, the highest civilisation key is stored in unused bits of the existing game settings. A later empire gets a new key even if it reuses a player slot. This works with separate player and empire limits and with a scenario’s own roster. The save format and network protocol are unchanged. The button is disabled for older saves without the marker.

On Windows SDL, we started games with 4 empires under limits of 4 and 11, and with 31 under a limit of 31. Alexander the Great kept all 8 scenario empires. On the Earth map we chose 6 players, a limit of 11 and starting slot 3. All 6 remained listed. On turn 20 of a separate game we used the game’s own creation function to add a fifth empire. With the filter on, both plots matched the original four-empire plots pixel for pixel. After reloading, the button still switched between four and five empires.

We checked the graphs in a network game between Windows and Linux. In a separate test with two Windows SDL instances over a loopback connection, the host and client changed their filters independently. We also reconnected after loading the game. The previous version read the new network save, and the new version opened the old save with the filter disabled.

The ranking loads once when Statistics first opens. Turn-start updates skip the closed window. All tabs refresh when you open it.

In a diagnostic Windows SDL build, we called the game’s function for creating an empire in a slot vacated by an eliminated one. We tested keeping an empty selection, three empires and all 31 original empires. The new empire stayed hidden in all three cases. With Keep selection off, all 32 were visible.

On turn 22 in a diagnostic Windows SDL build, we checked all 16 visibility combinations for four empires under Overall. We then hid two empires and selected each of the 13 categories in turn. Once all empires were visible again, both graphs matched the original plots pixel for pixel. The total score stayed at 1,365.

On turn 517, we checked both graphs for 31 empires, including three that had been eliminated. We hid two empires and selected each of the 13 categories in turn. The bands filled the Zero Sum Graph without gaps. Once all empires were visible again, both graphs matched the original plots pixel for pixel. The total score stayed at 15,770.

| All empires visible | Two empires hidden |
|---|---|
| ![All empires visible](../assets/IDEA-062/turn517-all.png) | ![Two empires hidden](../assets/IDEA-062/turn517-hidden.png) |

On Linux SDL, we checked the Zero Sum Graph on turn 20 in two separate games with 31 empires, one on AMD64 and one on ARM64. We tested all series visible, two hidden and only three visible. On AMD64, one empire had been eliminated and its history remained at the end of the list. On both machines, restoring all empires brought back the original graph pixel for pixel.

On Windows and Linux, we closed the window with Close and Escape, reopened it, turned the option off and loaded a game. Keep selection also retained an empty selection. On Windows SDL we checked both layouts with 31 empires. The legend shows nine rows even when replay recording is on. In that mode, Timelapse and Large Graph appear to the right of the category selector. Toggles beside empire names appear once turn history is available.

On Windows SDL, both labels fit in all seven enabled languages and in the separate Russian translation. For Chinese and Japanese, which are disabled, we checked the strings in the language files.

[Line graph with all empires](../assets/IDEA-062/ranking-ae177.png) · [First and third empires hidden](../assets/IDEA-062/ranking-mix-hidden.png)
