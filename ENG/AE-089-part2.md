# Late cities in the restored original style are offset to the left

**The fix is retained in the combined game and excluded from the bugfixes PR.**

Buildings in late-era land cities of population 16–25 sit left of the wall foundation. These are Gc084/Gc085 resources used by the [restored original style](IDEA-015.md). Standard AE does not select them.

## Reproduction steps

1. Enable Original or Mixed and research Arcologies. Original uses these images in the Diamond and Future ages; Mixed uses them in Diamond.
2. Inspect a walled city with population 16–20 for Gc084 or 21–25 for Gc085.
3. At maximum zoom, compare the buildings with the wall foundation.

**Before:** the central buildings sit left of the foundation.

**After:** both images move five pixels right without a vertical change.

## Cause and fix

The offset comes from the images' individual anchors. Gc084 and Gc085 share the same foundation, so both receive one correction: (49,54) → (44,54). The tile, wall position, frame artwork, and animations are retained.

The original files match across original CtP2, the patch 1.1 installation, and official AE. The correction does not require changing shared city positioning.

## Verification

A saved game confirmed selection of Gc085 and agreement between the city's actual tile and its graphics object's position. Anchor variants were compared through assets and rendering calculations; the final position was selected visually. Both sizes' files were checked for the final anchors and preserved artwork.

[Small Modern Age Gc157/Gc167 cities](AE-089.md) use a separate correction.
