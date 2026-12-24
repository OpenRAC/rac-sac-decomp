/* KillEffect__8TimeWarpP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the time warp and gives the moby its normal colour back.
 */

typedef struct Moby {
    char pad_00[0x64];
    int flags;                      /* 0x64 */
    unsigned int blendColor;        /* 0x68 */
} Moby;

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

extern struct {
    int count;
} D_L03_002976E0;

void KillEffect__8TimeWarpP4Moby(TimeWarp *self, Moby *moby)
{
    self->frames = 0;
    D_L03_002976E0.count--;
    if (moby != 0) {
        moby->blendColor = 0xFFFFFFFF;
        moby->flags &= ~0x40;
    }
}
