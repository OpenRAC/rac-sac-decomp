/* DamLawnmower_IsActive__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Whether the lawnmower exists and is in its driving mode.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
} Moby;

typedef struct MobyRef {
    Moby *moby;                 /* 0x00 */
} MobyRef;

extern MobyRef D_L27_0020B744;

int DamLawnmower_IsActive__Fv(void)
{
    if (D_L27_0020B744.moby != 0 && D_L27_0020B744.moby->mode == 1) {
        return 1;
    }
    return 0;
}
