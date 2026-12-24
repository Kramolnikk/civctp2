# Balkan and African city styles

Twelve civilizations get two new city styles. Houses, temples and entire neighborhoods change as the cities grow and the ages pass. Each style keeps its own character from the Ancient Age through the Information Age.

| Style | Civilizations |
|---|---|
| Balkan | Slavs, Poles, Russians, Macedonians, Byzantines |
| African | Zulus, Nigerians, Ethiopians, Nubians, Bantu, Malians, Kushites |

## How the cities grow

Compare the second and third rows. The population stays at 15, so you can see how the cities change from the Middle Ages to the Industrial Age.

| Age | Population | Balkan style | African style |
|---|---:|---|---|
| Ancient | 9 | ![Balkan city, Ancient, population 9](../assets/city-styles/balkan-ancient.png) | ![African city, Ancient, population 9](../assets/city-styles/african-ancient.png) |
| Middle Ages | 15 | ![Balkan city, Middle Ages, population 15](../assets/city-styles/balkan-medieval.png) | ![African city, Middle Ages, population 15](../assets/city-styles/african-medieval.png) |
| Industrial | 15 | ![Balkan city, Industrial, population 15](../assets/city-styles/balkan-industrial.png) | ![African city, Industrial, population 15](../assets/city-styles/african-industrial.png) |
| Modern | 45 | ![Balkan city, Modern, population 45](../assets/city-styles/balkan-modern.png) | ![African city, Modern, population 45](../assets/city-styles/african-modern.png) |

The cities were created in the game editor. Diagnostic commands set the age and population for the screenshots. From the Genetic Age onward, cities use the artwork shared by all civilizations. Underwater cities keep their existing artwork.

## A little history behind the sprite IDs

Back in the 2000s, I tried adding these city styles to Call to Power II. I remember getting them to work, only to find that the familiar cities of the Information Age didn’t look quite right anymore.

I can’t remember which sprite IDs I used back then. Rereading an old [discussion on Apolyton](https://apolyton.net/forum/other-games/call-to-power-2/ctp2-creation/235815-new-city-styles-african-slavic-balcanic?p=7724509#post7724509), I came across a possible explanation. On August 18, 2009, BureauBert suggested using `GC057.SPR` and `GC058.SPR` for the two largest Balkan cities in one scenario. He explained which images this would replace.

In the [2009 game data](https://github.com/civctp2/civctp2/blob/f84e2693d147789d9ee4154c6b9090d3122a3103/ctp2_data/default/gamedata/agecitystyle.txt#L310-L319), those two slots held the smallest Information Age cities (`AGE_COMPUTER_STYLE_ALL`). All seven city styles used them, regardless of who controlled the civilization. Replacing `GC058.SPR` could give a size 6 town the skyline of a size 45 Balkan metropolis.

Seventeen years later, there’s room for everyone.

## How all 38 sprites fit

Before the engine change, the game had 255 city sprite slots, numbered 0 through 254. The last three Balkan sprites in the original set fell outside that range. They now use three free slots in the Modern and Information Ages. The images themselves are unchanged.

| City population | Original filename | In-game filename |
|---|---|---|
| 33–38 | `GC255.SPR` | `GC021.SPR` |
| 39–44 | `GC256.SPR` | `GC022.SPR` |
| 45 and up | `GC257.SPR` | `GC023.SPR` |

The other 35 files retain IDs 220–254. All existing city sprites keep their original slots. The addition includes two style selection icons and names in all eight game languages. The first commit contains only game data. [The second commit expands the sprite range](IDEA-005-part-002.md) for mods. Both styles work without it.

## How to check

1. Found a city as one of the civilizations listed above. In the editor, you can place cities of both styles side by side and compare them at the same population.
2. In the Modern Age, set a Balkan city’s population to 33, then 39, then 45. The city should change appearance at each step.
3. Scout the city as another player and move the scouts away so the city is under fog of war. Save and reload, then compare the owner’s view with the other player’s last known view.

Both styles were checked in-game. Using the editor and diagnostic commands on a build with the standard sprite range, we saw all three large Balkan city sprites load in sequence. At population 45, reloading a format 66 save preserved `GC023` both for the owner and in the other player’s view under fog of war.

## Artwork credits

**BureauBert** made two sets of 19 sprites for Call to Power II, [Slavic/Balcanic City Sprites and African City Sprites](https://apolyton.net/forum/other-games/call-to-power-2/ctp2-creation/235815-new-city-styles-african-slavic-balcanic). He used [city artwork for Civilization III](https://forums.civfanatics.com/threads/another-graphic-library.237006/) by **Kyriakos Chalkopoulos (Varwnos)**. Both original credit files, `SlavicStyle.txt` and `AfricanStyle.txt`, retain the authors’ names and source links.

On July 22, 2009, [BureauBert agreed to include the sets in Apolyton Edition](https://apolyton.net/forum/other-games/call-to-power-2/ctp2-creation/235815-new-city-styles-african-slavic-balcanic?p=7699350#post7699350). The next day, he [clarified](https://apolyton.net/forum/other-games/call-to-power-2/ctp2-creation/235815-new-city-styles-african-slavic-balcanic?p=7700100#post7700100) that he did not know whether the original artist agreed. These sources contain no separate confirmation from Kyriakos for AE.

In 2020, Martin Gühmann included the same sets in the broader [PR #344](https://github.com/civctp2/civctp2/pull/344). This contribution supplies artwork for every city size and assigns the two styles to twelve civilizations.
