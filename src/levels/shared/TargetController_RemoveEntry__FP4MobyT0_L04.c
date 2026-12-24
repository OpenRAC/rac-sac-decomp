/* TargetController_RemoveEntry__FP4MobyT0 -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the controller's entry that holds the given target.
 */

typedef struct TEntry {
    struct Moby *target;            /* 0x00 */
    const void *vtable;             /* 0x04 */
} TEntry;

typedef struct Moby {
    char pad_00[0x58];
    TEntry *entries;                /* 0x58 */
} Moby;

void TargetController_RemoveEntry__FP4MobyT0(Moby *self, Moby *target)
{
    TEntry *entries = self->entries;
    unsigned int i;

    for (i = 0; i < 16; i++) {
        if (entries[i].target == target) {
            entries[i].target = 0;
            entries[i].vtable = 0;
            return;
        }
    }
}
