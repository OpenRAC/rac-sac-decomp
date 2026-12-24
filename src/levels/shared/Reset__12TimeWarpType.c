/* Reset__12TimeWarpType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops every time warp of the pool.
 */

typedef struct TimeWarpConfig {
    int frames;                     /* 0x00 */
} TimeWarpConfig;

typedef struct TimeWarp {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const struct TimeWarpVtbl *vtbl;    /* 0x08 */
    const TimeWarpConfig *config;   /* 0x0C */
    float field_10;                 /* 0x10 */
    float field_14;                 /* 0x14 */
    int frames;                     /* 0x18 */
    struct Moby *moby;              /* 0x1C */
} TimeWarp;

extern TimeWarp D_L03_003DBE98[30];
extern struct {
    int count;
} D_L03_002976E0;

void Reset__12TimeWarpType(void)
{
    unsigned int i;

    for (i = 0; i < 30; i++)
        D_L03_003DBE98[i].frames = 0;
    D_L03_002976E0.count = 0;
}
