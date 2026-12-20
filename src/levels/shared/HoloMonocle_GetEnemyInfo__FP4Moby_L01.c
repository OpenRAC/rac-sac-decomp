/* HoloMonocle_GetEnemyInfo__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the enemy index for a moby and returns the matching 384-byte
 * info record, or null when there is no enemy index.
 */

struct Moby;

extern int HoloMonocle_GetEnemyIndex__FP4MobyPUi(struct Moby *moby, unsigned int *out);
extern char D_L01_003ACEB8[];

void *HoloMonocle_GetEnemyInfo__FP4Moby(struct Moby *moby)
{
    int index;

    index = HoloMonocle_GetEnemyIndex__FP4MobyPUi(moby, 0);
    if (index == -1)
        return 0;
    return D_L01_003ACEB8 + index * 0x180;
}
