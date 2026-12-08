# Costs for unavailable improvements and previews for unaffordable tiles

Hovering over an improvement icon shows its minimum cost even when the button is grey because public works (PW) are insufficient. The description stays in the bottom bar, with the price on the right: red when PW are insufficient and green when sufficient. Exactly the required amount is enough.

## Tooltip behavior

No click is required. A green price means only that enough PW are available; it does not override government, culture or construction-site restrictions.

The price is the threshold for selecting the tool. A mine shows 300 PW, for example, although it costs 400 on hills and 500 on mountains. The minimum considers terrain technologies already researched; terraforming includes removing the old terrain and creating the new one. Empty icons for unresearched improvements receive no price.

The price disappears when the pointer leaves. Hovering over disabled buttons is handled separately because their normal events did not update the tooltip.

## Preview for a selected improvement

With `ShowExpensive=No`, a selected mine previously lost its preview on an unaffordable tile. Site legality and available PW are now checked separately.

With 350 PW, plains show green 300 and hills show red 400 with the improvement's attributes. The preview remains visible; construction without enough PW is still prohibited. The setting continues to control panel button availability.

## Verification

Hotseat checks covered insufficient PW, the exact 300 PW boundary and a surplus. The mine's price, color and button availability matched the reserve. Moving to another tab or an empty icon cleared the old price. Values and color were checked through the UI row's state in the running game.

A separate check moved the preview from plains costing 300 PW to hills costing 400 with a reserve of 350 and `ShowExpensive=No`: the tooltip remained and changed to red.
