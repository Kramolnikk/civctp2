# Negative points for civilian killings and piracy

**This addition is outside the PR.** It introduces a scoring rule: record civilian killings recognized by the game and actual trade-route plundering, show the penalties and subtract them from the total score. Previously, these actions did not populate **Total Negative Points**.

## Penalty calculation

| Action | Penalty |
|---|---|
| Civilian killings | Integer part of total victim value / 100 + victim count |
| Piracy | Integer part of total proceeds / 200 + incident count |

Full amounts accumulate before division, so remainders from small payouts are not lost.

A victim's value is its full rush-buy price from zero production under its owner's government: `2 × ShieldCost × UnitRushModifier`, converted to an integer monetary amount. Individual city discounts do not apply.

One actual payout from one trade route counts as one incident. Issuing the order, moving along the route or an unsuccessful attempt adds nothing. A later payout from the same route is another incident. A zero-gold payout retains one point for the event; a negative monetary adjustment is not an incident.

## Which killings count

The original diplomatic classification is used:

- the foreign unit has `Civilian` and also `CanBeExpelled` or `EstablishEmbassy`;
- it is outside a city and transport, and its army contains one unit;
- it died from an attack;
- war has not lasted a full turn: `TurnsAtWar < 1`, including the start of war;
- diplomatic rules provide regard and trust penalties for killing a civilian.

Standard rules include Cleric, Corporate Branch, Diplomat, Empathic Diplomat, Lawyer, Sea Engineer, Settler, Televangelist and Urban Planner.

Spy, Slaver, Abolitionist, Cyber Ninja, Eco-Ranger, Eco-Terrorist and Infector lack `Civilian` and do not incur this penalty. Passengers lost with a transport are also excluded: the attacker targets the ship rather than its hidden cargo.

Disbanding, founding a city, transfers, transformations and losing an operative during its own special action do not count as these killings. Nuclear or ecological city destruction and garrison deaths during an uprising have their own diplomatic consequences but do not add to this counter.

The perpetrator receives the penalty, not the victim's owner. The original exclusions are present in the Activision import of 28 October 2003 and [official source](https://github.com/civctp2/civctp2/blob/e2726f4b02a096423686cf9c599b87e97e5d44db/ctp2_code/ai/diplomacy/regardevent.cpp#L68-L99).

## Display, saves and networking

Statistics shows amounts, event counts, formulas and negative points. Game results show both categories and their sum in **Total Negative Points**. Positive categories and the difficulty adjustment remain unchanged.

New statistics use an additional block without changing the base save format. Older games start them at zero because past events cannot be reconstructed. An older version compatible with the base format can read the file, but **resaving in that version loses the new statistics**. This addition does not make other, newer save formats readable by an older loader.

In LAN, only the host records events and sends the resulting values. Repeated messages do not double statistics. All participants need matching updated builds.

## Verification

An active pirate route was checked in the running game: calls to the normal turn-start handler produced four payouts of 64 gold, giving 256 proceeds, four incidents and a penalty of 5.

Death events checked lone Diplomats and Settlers, a Spy, a failed own special action and a Diplomat with military protection. Only qualifying civilian victims counted. Their combined value of 11350 gave a penalty of 115, or 120 including piracy. The total score fell from 24800 to 24680.

Saving and loading retained statistics; resaving with the older compatible version cleared the new block. Statistics and a diagnostically opened results screen displayed the correct negative values.

In LAN, diagnostic accruals and a death event produced matching host and client totals. They survived full synchronization, restarting and loading the network game.

[Back to the task list](BUGS.md).
