# Single-player and multiplayer fixes

[All reports](../../ENG/BUGS.md) · [Русский](../RU/PR1.md)

Each of the 86 changes has its own commit. Follow a link for the conditions, cause, fix and test results.

## Cities and construction

- [AE-091](AE-091.md) — After capture, emancipation or population loss, city icons reflect the origins of the enslaved citizens who remain.
- [AE-190](AE-190.md) — An empty queue shows a dash and disables the rush button. Buying in several cities at once skips empty queues, avoiding a charge of 1,000,000 gold for each one.
- [AE-196](AE-196.md) — A ruler assassination immediately affects happiness and city forecasts. The penalty used to take effect only after opening a city window in some games.
- [AE-198](AE-198.md) — A city stops contributing research on the turn its last citizen starves. The forecast excludes its contribution as well.
- [HD-001](HD-001.md) — When custom rules require a tile improvement, the game checks all completed improvements on the tile, regardless of their order.
- [HD-014](HD-014.md) — A feat prerequisite checks the requested player and feat type throughout the active list. An empty list fails the check and the search stops on a match.
- [AE-208](AE-208.md) — Construction estimates use the same whole-shield deduction for public works as the city pays each turn.
- [AE-209](AE-209.md) — Cities stop paying once they have covered the army’s upkeep. The last city no longer gains extra shields from an overpayment.
- [AE-210](AE-210.md) — Build times reflect current military costs and the amount still owed when each city pays its share.
- [AE-214](AE-214.md) — Sorting by Turns in F2 separates empty queues (`N/A`) from stalled orders (`---`) in both directions.

## City income and expenses

- [AE-222](AE-222.md) — The treasury pays a wage shortfall once. A city keeps its building if the remaining gold covers upkeep.
- [AE-221](AE-221.md) — F1 deducts the full shortfall in building upkeep from the treasury forecast. Income modifiers apply only to revenue.
- [AE-220](AE-220.md) — A city in deficit contributes zero base research in F1. The full shortfall appears under gold, leaving other cities’ research intact.

## The resource breakdown in F1

- [AE-223](AE-223.md) — F1 applies the government adjustment to food from terrain and farmers. It sums the fractions across cities before rounding the empire total.
- [AE-225](AE-225.md) — F1 credits Penicillin with 30% of the empire’s base harvest, including food from farmers. It used to add a flat 30 food per city.
- [AE-226](AE-226.md) — F1 counts the granary and food silo bonuses on food from both terrain and farmers.
- [AE-224](AE-224.md) — F1 shows each production modifier in whole shields and measures the effect of the workday against a normal day under the same conditions.
- [AE-229](AE-229.md) — F1 applies the government rate to base income. The bonus from bazaars and banks is no longer reduced a second time.
- [AE-230](AE-230.md) — F1 includes merchant income, trade routes and flat gold per citizen when reporting the bonus from bazaars and banks.
- [AE-227](AE-227.md) — F1 credits research buildings with the increase in whole points in each city. It no longer rounds every fractional bonus up.
- [AE-228](AE-228.md) — F1 includes scientists and research per citizen when calculating building bonuses. Scientists’ own output stays on a separate line.
- [AE-231](AE-231.md) — F1 shows the increase in whole research points from feats and wonders. If Aristotle’s Lyceum raises a city’s output from 3 to 3.6, the city still contributes 3 points.
- [AE-232](AE-232.md) — F1 counts wonder bonuses on research from scientists and research per citizen, even with research funding set to zero.
- [AE-233](AE-233.md) — F1 measures the government’s contribution in whole research points per city before applying other percentage bonuses.

## Wonders and research

- [AE-179](AE-179.md) — Both empires recalculate production and research when a city changes hands, including the effects of wonders transferred with it.
- [AE-180](AE-180.md) — When a wonder places buildings in cities, the game checks whether those buildings qualify the player for a feat.
- [AE-181](AE-181.md) — Losing the Great Wall removes its military upkeep discount from the support calculation.
- [AE-184](AE-184.md) — When a wonder expires, cities update their output. A research partner stops receiving extra science when the Appian Way becomes obsolete.
- [AE-185](AE-185.md) — Research pact contributions update both when a government falls into anarchy and when the new government takes over.
- [AE-186](AE-186.md) — On the turn a wonder is completed, its effects apply before research is credited, so the order in which cities are processed no longer changes the result.
- [AE-187](AE-187.md) — Founding or disbanding a city updates the amount of research shared through a pact.
- [AE-188](AE-188.md) — The research estimate handles a fully funded advance and a remaining cost that is an exact multiple of the research rate without adding a turn.
- [AE-195](AE-195.md) — The builder keeps the remaining celebration turns after the Egalitarian Act changes hands. Cities founded by the recipient do not inherit the celebration. Happiness updates as soon as it ends.
- [AE-265](AE-265.md) — In the Science Manager (F6), the `<` and `>` buttons for scrolling through empires are visible below the table.

## Science victory and scoring

- [AE-202](AE-202.md) — Losing an obelisk updates the Gaia Controller’s tower count and coverage. Falling below the requirements stops the countdown.
- [AE-211](AE-211.md) — Selling a Gaia core reduces the count once. Falling below ten blocks activation and stops a running countdown, including after a reload.
- [AE-235](AE-235.md) — When construction of a Gaia core stalls, Ctrl+G shows `---` in place of `2147483647`, matching F2. Both windows show a turn count once construction resumes.
- [AE-212](AE-212.md) — Completing the Gaia countdown awards the difficulty level’s victory bonus under “Victory by Wonder”.
- [AE-213](AE-213.md) — The score sheet and subtotal now include all four city sizes, recaptured cities, defeated empires and overall ranking. The final score is unchanged.

## Trade in F4

- [AE-204](AE-204.md) — Double-clicking an import or export only selects that row. It used to create the offer selected on the hidden Market tab.
- [AE-205](AE-205.md) — After a shipment is cancelled, Market immediately lists offers for the available good, including the previous buyer.
- [AE-206](AE-206.md) — On the Import tab, Bonus sorts shipments by food, then production, then gold. Export still sorts by caravan cost.
- [AE-207](AE-207.md) — The Nation column groups imports by supplying nation and city. Exports remain grouped by buyer and destination.
- [AE-215](AE-215.md) — A double-click on the Market tab respects the same caravan limit as Create Route and leaves the existing shipment intact when transport is short.
- [AE-216](AE-216.md) — When you change buyers on the Market tab or the map, the game checks the path, city limits and available caravans. If any check fails, the current shipment stays in place.

## Military readiness and government changes

- [AE-217](AE-217.md) — Changing readiness during mobilization lets troops continue from their current strength. Mobilization also resumes in older saves where it had stalled.
- [AE-218](AE-218.md) — F8 uses current city production for the upkeep percentage, so a change in the workday is visible immediately.
- [AE-219](AE-219.md) — The upkeep amount and percentage in F8 use the same whole number of shields charged to the cities.
- [AE-234](AE-234.md) — After the last unit is disbanded, the F8 advisor shows 0% for every category. Recruiting units restores the usual percentages.
- [AE-258](AE-258.md) — On the Tactical Info tab in F8, long army names end in an ellipsis and leave the unit type and order visible. Editing and sorting still use the full name.
- [HD-004](HD-004.md) — In custom rulesets, a change of government warns about units lost during anarchy even if both governments allow them.
- [HD-012](HD-012.md) — A queued attack is skipped if friendly units now occupy the target. The next attack stays in the queue.
- [HD-013](HD-013.md) — In rulesets with government-specific defensive buildings, cities recalculate defense using the incoming government.

## Multiplayer

- [AE-176](AE-176.md) — Clients receive city names before visibility updates when a game loads. This prevents a crash when joining a game in which a city has grown.
- [AE-182](AE-182.md) — The multiplayer data check now detects differences in terrain improvement rules when players connect.
- [HD-008](HD-008.md) — The host tells all clients who earned a feat and on which turn. Players see the same points and effects.
- [HD-009](HD-009.md) — The former owner cannot edit a captured city’s queue through a Build Manager left open during capture. Updates for destroyed cities are ignored.
- [AE-236](AE-236.md) — When a client captures a host city, the client retains the new border. An intermediate update from the host used to leave some transferred tiles neutral.
- [AE-197](AE-197.md) — After loading, the host and client apply the same happiness penalty for a ruler assassination and clear it on the same turn.
- [AE-199](AE-199.md) — Loading restores the remaining turns of starvation protection on the client. A starving city loses a citizen on the same turn for both players.
- [AE-200](AE-200.md) — A client’s spy gets one theft attempt per order. An explicit choice of advance in a script dialog still reaches the host.
- [AE-201](AE-201.md) — When the AI replies to a counteroffer, both sides keep the original proposal roles. An accepted deal transfers the advance and the agreed payment once.
- [AE-203](AE-203.md) — The Options menu follows the same multiplayer restrictions as Esc. Only the host sees Save Game, and the menu updates when the host changes.
- [AE-260](AE-260.md) — When the oldest chat message scrolls out of history, all remaining lines move up together. Adjacent messages no longer overlap.

## Map, windows and text

- [AE-175](AE-175.md) — Smoothing terrain in the editor preserves underwater ridges next to shallow water.
- [AE-264](AE-264.md) — A continental shelf or submarine canyon keeps its orientation when a ridge reaches it from deep water. The terrain types stay the same.
- [AE-192](AE-192.md) — Tile selection checks the last available variant and wraps back to the start of the list correctly.
- [AE-177](AE-177.md) — SDL draws graph labels below the horizontal axis in saved game previews.
- [AE-178](AE-178.md) — In the multiplayer lobby, the selected row stays inside the Game Style dropdown border.
- [AE-183](AE-183.md) — Wheel input during edge scrolling is discarded. The map no longer jumps when the pointer leaves the edge.
- [IDEA-067](IDEA-067.md) — Both SDL and DirectX default to one arrow-key step per redraw, down from five. Existing `KeyboardScrollSteps` settings from 1 to 8 in `userprofile.txt` still take precedence.
- [AE-189](AE-189.md) — SDL honors `TryWindowsResolution` when selecting the desktop resolution at startup.
- [AE-194](AE-194.md) — SDL fits oversized windows, including their frames, inside the usable desktop while preserving the game resolution.
- [AE-251](AE-251.md) — The game checks the final filename in the specified folder. The overwrite prompt accounts for a trailing dot removed from the name and the file system’s case rules.
- [AE-261](AE-261.md) — When a shorter value replaces long text in an SDL field, the new value stays visible. Previously the field could look empty even though it still held the text.

## Stability

- [HD-002](HD-002.md) — The game checks that a city exists before testing a tile improvement’s wonder requirement.
- [HD-003](HD-003.md) — A change of government rejects an index outside the government list.
- [HD-005](HD-005.md) — After a sneak bombardment, the game checks that the unit still exists before accessing it.
- [HD-006](HD-006.md) — The ranking graph releases each row using the matching array deallocation.
- [HD-007](HD-007.md) — Removing an entry from the shared array preserves its neighbors. Enabling diplomatic demands in a SLIC scenario no longer reopens a disabled city capture dialog. The same array type holds civilization IDs and entries in two network queues. [Before](../assets/HD-007/before.png) and [after](../assets/HD-007/after.png).
- [HD-015](HD-015.md) — If Windows cannot read the network thread’s status, the game stops waiting or reports a connection error.
- [HD-016](HD-016.md) — The game releases the temporary list after checking other empires’ advances. The Internet uses this effect in the Alexander the Great scenario.
- [HD-017](HD-017.md) — Map visibility updates clear the padding byte and report the correct length for an empty range of rows.
- [HD-019](HD-019.md) — Opening an empty city dropdown skips a calculation that divided by zero.
- [HD-020](HD-020.md) — Overlays are clipped to the right edge of the drawing surface.
- [HD-021](HD-021.md) — Network chat limits long messages to the space available in the buffer.

## Multiplayer compatibility

Use the same revision on every computer. An older host can omit feat effects that a newer client expects. An older client can reject a newer host’s additional terrain improvement check at startup.
