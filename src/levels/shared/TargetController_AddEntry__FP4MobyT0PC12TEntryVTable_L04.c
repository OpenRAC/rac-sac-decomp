/* TargetController_AddEntry__FP4MobyT0PC12TEntryVTable -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores a target and its function table in the first free entry of the
 * controller; returns 0 when all sixteen are taken.
 */

typedef struct TEntry {
    struct Moby *target;            /* 0x00 */
    const void *vtable;             /* 0x04 */
} TEntry;

typedef struct Moby {
    char pad_00[0x58];
    TEntry *entries;                /* 0x58 */
} Moby;

int TargetController_AddEntry__FP4MobyT0PC12TEntryVTable(Moby *self, Moby *target,
                                                        const void *vtable)
{
    TEntry *entries = self->entries;
    unsigned int i;

    for (i = 0; i < 16; i++) {
        if (entries[i].target == 0) {
            entries[i].target = target;
            entries[i].vtable = vtable;
            return 1;
        }
    }
    return 0;
}
