# Random initial research and highest-cost subsequent automatic choices

Automatic research assignment changes for both humans and AI. Players can still manually select an available technology.

## Selection rule

A new game's first research is chosen randomly from available technologies. Later automatic assignments select the highest actual technology cost, with ties at the maximum resolved randomly. The comparison uses cost rather than turns required or list position.

Valid unfinished research is preserved, including a cheaper manual choice. Opening the science dialog or receiving another technology does not change it. When no research remains, no new target or empty mandatory dialog appears.

The long-term goal remains marked in the tree, but its prerequisite chain no longer determines automatic selection. For AI, the previous strategic list and promise-to-stop-research filter also give way to the new rule. This changes gameplay policy.

In LAN, the host chooses and sends the selection to the client. The science window displays the same choice. Network and save formats, and science expenditure on research completion, remain unchanged.

## Verification

In new single-player games, humans and AI received varied valid first technologies, including ones that were not the most expensive.

In single-player and hotseat, completing or granting the current technology caused the next automatic choice to have the highest cost. Editor grants accelerated the check. Once technologies were exhausted, no empty dialog appeared and the turn continued.

In LAN, the client received its current Writing through diplomacy during another player's turn. Both sides assigned Trade at a cost of 473, the most expensive available. A subsequent manual choice of cheaper Jurisprudence synchronized and persisted across turn handovers.

Related fixes: [preserving current research](AE-030.md), [prompting for the next choice in time](AE-031.md) and [retaining the selected row after the Great Library](AE-071.md).
