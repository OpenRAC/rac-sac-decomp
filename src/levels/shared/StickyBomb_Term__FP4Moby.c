/* StickyBomb_Term__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Detaches a bomb that is still live from its target and removes it from the
 * vehicle section.
 */

struct Moby;

typedef struct VtblEntry {
    short delta;                    /* 0x0 */
    short index;                    /* 0x2 */
    int (*func)(void *self, struct Moby *target);  /* 0x4 */
} VtblEntry;

typedef struct StickyBombContent {
    char pad_00[0x8];
    VtblEntry *vtbl;                /* 0x08 */
    char pad_0C[0x10];
    struct Moby *target;            /* 0x1C */
} StickyBombContent;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    StickyBombContent *content;     /* 0x58 */
} Moby;

extern void VehicleSection_RemoveDynamicMoby__FP4Moby(Moby *moby);

void StickyBomb_Term__FP4Moby(Moby *self)
{
    StickyBombContent *content = self->content;

    if (self->mode == 3 || self->mode == 0 || self->mode == 1 || self->mode == 5) {
        content->vtbl[4].func((char *)content + content->vtbl[4].delta, content->target);
    }
    VehicleSection_RemoveDynamicMoby__FP4Moby(self);
}
