/* SetCollisionFilter__26NightWatchmanMobileContentii -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the selected collision flags of the owner's collision grid entry,
 * adds the new bits, and returns 1.
 */

typedef struct {
    char pad_00[0x8];
    unsigned short flags;          /* 0x08 */
    char pad_0A[0x6];
} GridEntry;

typedef struct {
    char pad_00[0x64];
    GridEntry *entries;            /* 0x64 */
} WorldGrid;

typedef struct {
    unsigned short index;          /* 0x00 */
    unsigned char unk_02;
    unsigned char grid;            /* 0x03 */
} GridHandle;

typedef struct {
    char pad_00[0x2C];
    GridHandle handle;             /* 0x2C */
} NightWatchmanMobileContent;

extern WorldGrid G_dynaGrid[];

static __inline__ void SetFlags(GridHandle *handle, int keep, int bits)
{
    if (handle->index != 0xFFFF) {
        GridEntry *entries = G_dynaGrid[handle->grid].entries;

        if (entries != 0) {
            GridEntry *entry = &entries[handle->index];

            entry->flags = (entry->flags & keep) | bits;
        }
    }
}

int SetCollisionFilter__26NightWatchmanMobileContentii(NightWatchmanMobileContent *self, int keep, int bits)
{
    SetFlags(&self->handle, keep, bits);
    return 1;
}
