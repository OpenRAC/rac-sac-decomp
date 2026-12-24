/* Update__12TimeWarpType -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the time warps of the pool and ends those that run out.
 */

struct Moby;

typedef struct TimeWarpVtbl {
    char pad_00[0x10];
    short killDelta;                 /* 0x10 */
    short killIndex;
    void (*killEffect)(void *self, struct Moby *moby);         /* 0x14 */
    short attachDelta;               /* 0x18 */
    short attachIndex;
    int (*attachEffect)(void *self, struct Moby *moby);        /* 0x1C */
    short detachDelta;                /* 0x20 */
    short detachIndex;
    int (*detachEffect)(void *self, struct Moby *moby);        /* 0x24 */
} TimeWarpVtbl;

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

void Update__12TimeWarpType(void)
{
    unsigned int i;

    for (i = 0; i < 30; i++) {
        TimeWarp *warp = &D_L03_003DBE98[i];

        if (warp->frames != 0) {
            warp->frames--;
            if (warp->frames == 0) {
                warp->vtbl->killEffect((char *)warp + warp->vtbl->killDelta, warp->moby);
                warp->vtbl->detachEffect((char *)warp + warp->vtbl->detachDelta, warp->moby);
            }
        }
    }
}
