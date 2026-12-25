/* TimeWarped_Spawn__FP4MobyPC14TimeWarpConfig -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a time warp on an object in the first free slot of the warp pool,
 * as long as fewer than 29 warps have been counted.
 */

typedef struct Moby Moby;
typedef struct TimeWarpConfig TimeWarpConfig;

typedef struct TimeWarp {
    char pad_00[0x18];
    int active;                             /* 0x18 */
    int unk_1C;                             /* 0x1C */
} TimeWarp;

extern unsigned int D_L03_002976E0;
extern TimeWarp D_L03_003DBE98[30];
extern void Spawn__8TimeWarpP4MobyPC14TimeWarpConfig(TimeWarp *self, Moby *moby, const TimeWarpConfig *config);

void TimeWarped_Spawn__FP4MobyPC14TimeWarpConfig(Moby *moby, const TimeWarpConfig *config)
{
    if (D_L03_002976E0 < 29) {
        unsigned int i;

        D_L03_002976E0++;
        for (i = 0; i < 30; i++) {
            if (D_L03_003DBE98[i].active == 0) {
                break;
            }
        }
        if (i != 30) {
            Spawn__8TimeWarpP4MobyPC14TimeWarpConfig(&D_L03_003DBE98[i], moby, config);
        }
    }
}
