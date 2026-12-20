/* Mask_GetPlacementInfo__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the mask's enemy index and returns the matching 28-byte entry
 * of the placement table, or null when there is no enemy index.
 */

struct Moby;

extern int Mask_GetEnemyIndex__FP4Moby(struct Moby *moby);
extern char D_L01_002ACDA8[];

void *Mask_GetPlacementInfo__FP4Moby(struct Moby *moby)
{
    int index = Mask_GetEnemyIndex__FP4Moby(moby);

    if (index == -1) {
        return 0;
    }
    return (char *)D_L01_002ACDA8 + index * 0x1C;
}
