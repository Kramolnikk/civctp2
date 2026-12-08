# Chimera: multiple local seats in a shared LAN game

This experimental mode combines local handoffs between people with a network game. One computer can control several civilizations while other participants connect over LAN. Local turns may be consecutive or interleaved with remote turns.

Up to eight seats and four connection groups are supported. All participants need compatible builds supporting the mode.

**Known issue:** loading some saves can stall before the map appears. [A confirmed case is described below](#chimera-load-stall).

## New game

1. Create a TCP/IP LAN room. The host enables **Chimera: ON/OFF** below chat or enters `/chimera on`.
2. Each computer selects its total human-seat count with buttons 1–4 or `/chimera players N`. This includes the main seat; the default is one.
3. Use `/chimera seats 1,4` for specific positions, `/chimera name 4 Player B` to name a seat and `/chimera list` to show the roster. Commands also allow 5–8 seats.
4. Check the accepted roster in chat and confirm readiness on every connected computer.
5. Start the game. Before a local turn, the next person's name appears on a covered Ready screen. A sole human on a computer receives control immediately.

The host checks occupied seats, capacity and available scenario positions. Roster or name changes clear readiness.

With `AllowSinglePlayerLAN=Yes`, LAN can start on one computer without a second connection. This does not automatically replace a missing group from a saved game. [More about the setting](IDEA-029.md).

<a id="chimera-save-ready"></a>
## Saving and loading

The host saves through normal network saving or Save game on the Ready screen. To continue, use Create Game → Load Saved Game.

In a loading room, buttons 1–4 select the **saved computer-group number**, not the number of humans. `/chimera group N` does the same. Empty groups and groups occupied by another connection are unavailable. Connection order may change; confirm readiness after selecting a group.

Civilizations, assets, seat control and current turn order are preserved. Older rosters without AI-control information are read as human-controlled. Older game versions do not understand the expanded roster information, so all participants must update.

## Giving an additional seat to AI

A group's first, main seat remains human: it connects that computer to the LAN game. An additional seat can be given to standard AI and returned to a human without changing its civilization, name, assets or turn position.

In a new room, reducing the human count from two to one leaves the additional seat under AI control. Returning to two first reclaims that seat for a human.

Use `/chimera type 2 ai` or `/chimera type 2 human` for a specific seat. In the room, the number means a roster position and the owning group submits the command. When loading, select the saved group first; these commands do not create civilizations.

In a running game, the host issues the command, including outside its own turn. Here the number means an in-game civilization. Wait for an active AI turn to finish before returning it to human control.

If only one human remains, the local handoff screen disappears; returning a second restores it. An AI-controlled seat still occupies one of the eight positions, and the mode stays enabled to allow switching back. [Shared control-switching mechanism](IDEA-028.md).

## Ready and an external bot

By default, several humans on one computer confirm handoff through a covered Ready screen. `/chimera handoff skip 1,2` disables confirmation for specified local human civilizations; `/chimera handoff manual` restores it. Remote seats and standard AI are rejected.

In a build with a control bridge, a connected external bot can skip Ready automatically for seats on its computer. After pausing, disconnecting or removing the bot, confirmations return at the next handoff. The current turn is not covered again. On connection loss, this setting expires after three seconds.

Manual and bot settings are independent, reset on a new game or load, and are not stored in saves.

Ctrl+0 separately controls privacy for a registered local bot's turn. Skipping Ready does not disable covering; disabling covering does not enable manual confirmation. Private turns also affect sound and movie playback.

<a id="chimera-remote-view"></a>
<a id="chimera-camera-return"></a>
## Map view and camera

During other participants' turns, the main local player's map is displayed. It is covered during a local handoff before Ready or according to the bot privacy setting.

Camera position and zoom are remembered for each local view. Returning to the main view restores its camera. These bookmarks last for the current session; after loading without a bookmark, the camera selects the main player's first unit, or a city if no unit exists.

The player's own turn retains normal beginning-of-turn centering.

<a id="chimera-toggle-redraw"></a>
## Room controls and diplomacy

The mode toggle and seat buttons remain visible after chat use, roster changes and returning from Rules. Seat buttons are hidden while the mode is off.

Diplomatic responses are accepted outside the responder's turn, including delayed responses. An accepted map exchange survives resynchronization. Ordinary gameplay orders outside the player's turn remain prohibited.

Related fixes: [preserving a pending proposal during another player's turn change](AE-062.md) and [trade-good images in map memory](GF-029.md).

If synchronization rejects a submitted end-turn request, the client restores Ready for the correct seat so play can continue.

## Turning the mode off when loading

Before Ready, the host can select OFF or `/chimera off`. Additional seats become standard AI while main seats remain ordinary LAN players. For example, groups 1+2 / 3 become humans 1 and 3 plus AI 2. OFF does not replace an absent main participant.

Civilizations, assets, exploration and turn order remain. Participants select main nations from the ordinary list. ON can be restored before starting to recover the groups; switching clears readiness.

After starting in OFF, there is no local handoff screen. AI continues an additional human's unfinished turn without repeating production. A new save loads as ordinary LAN; the original file remains unchanged. To restore the original roster after restarting, load that file with ON.

The mode is compatible with [expanded LAN](IDEA-038.md): ordinary networking allows up to 31 civilizations, while Chimera retains its own eight-seat limit.

## Verification

Gameplay checks covered groups 2+2, 2+2+1 and 2+3+1, Ready order, player names, hiding the previous view, and public and private chat. Loading with reversed connection order preserved civilizations, production and spent movement.

Checks covered saving from Ready, camera restoration, map exchanges with delayed responses and retaining their results after synchronization. Saved and new games completed full rounds with humans and AI.

Transferring an additional seat to AI and back survived loading. Disabling the mode was checked in two network instances: main participants stayed human, the additional seat became AI, and play continued before loading again as ordinary LAN.

Ready restoration after a rejected end-turn request was checked on two computers with diagnostically controlled synchronization timing. Checks also covered bot Ready skipping, Ctrl+0 and confirmation returning after bot disconnection.

A separate [AI stall in a mixed game](GF-026.md) remains open.

<a id="chimera-load-stall"></a>
## Unresolved loading stall

A case is confirmed with three human civilizations: group 1 contains host seat 1, and group 2 contains client seats 2 and 3.

1. The host selects a save with that roster and the client joins.
2. Participants select saved groups 1 and 2.
3. After the seats are confirmed, the client marks ready, followed by the host.

Instead of a shared loaded world, the client waits for the map while the host remains in the room with confirmed seats. The case was repeated on two computers, and its cause remains open. Other mode saves loaded successfully, so this does not affect every game.
