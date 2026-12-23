/* Spawn__4MaskP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches a mask to its moby, looks up where it is placed and lets the mask
 * finish its own spawning.
 */

typedef struct Moby Moby;
typedef struct Mask Mask;
typedef struct MaskPlacementInfo MaskPlacementInfo;

/* One entry of a virtual table. */
typedef struct VirtualEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*func)(void *self, Moby *moby);   /* 0x04 */
} VirtualEntry;

typedef struct MaskVtbl {
    VirtualEntry entries[4];        /* 0x00 */
} MaskVtbl;

struct Mask {
    char pad_00[8];
    const MaskVtbl *vtbl;           /* 0x08 */
    char pad_0C[0x44];
    MaskPlacementInfo *placement;   /* 0x50 */
    Moby *moby;                     /* 0x54 */
};

extern MaskPlacementInfo *Mask_GetPlacementInfo__FP4Moby(Moby *moby);

void Spawn__4MaskP4Moby(Mask *self, Moby *moby)
{
    self->moby = moby;
    self->placement = Mask_GetPlacementInfo__FP4Moby(moby);
    self->vtbl->entries[3].func((char *)self + self->vtbl->entries[3].delta, moby);
}
