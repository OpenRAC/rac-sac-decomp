/* MobyGlow_Stop__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the glow of a moby, if it has an active one.
 */

struct Moby;
struct MobyGlow;

typedef struct MobyGlowVtable {
    char pad_00[0x10];
    short killDelta;                /* 0x10 */
    short killIndex;                /* 0x12 */
    void (*killEffect)(void *self, struct Moby *moby);     /* 0x14 */
    char pad_18[8];
    short detachDelta;              /* 0x20 */
    short detachIndex;              /* 0x22 */
    int (*detachEffect)(void *self, struct Moby *moby);    /* 0x24 */
} MobyGlowVtable;

typedef struct MobyGlow {
    char pad_00[8];
    const MobyGlowVtable *vtable;   /* 0x08 */
    char pad_0C[0x0C];
    struct Moby *moby;              /* 0x18 */
    unsigned char active;           /* 0x1C */
} MobyGlow;

extern MobyGlow D_L01_003B1040[16];

void MobyGlow_Stop__FP4Moby(struct Moby *moby)
{
    unsigned int i;

    for (i = 0; i < 16; i++) {
        MobyGlow *glow = &D_L01_003B1040[i];

        if (glow->moby == moby) {
            if (glow->active) {
                glow->vtable->killEffect((char *)glow + glow->vtable->killDelta, glow->moby);
                glow->vtable->detachEffect((char *)glow + glow->vtable->detachDelta, glow->moby);
            }
            return;
        }
    }
}
