/* DamPill_Term__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates a dam pill: when the pill has an assigned slot index, releases
 * that slot's 0x20-byte table entry (decrementing the table's active count
 * when the entry was in use), clears the entry and marks the pill unslotted.
 */

typedef struct DamPillEntry {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[0x4];
} DamPillEntry;

typedef struct DamPillOwner {
    char pad_00[0x58];
    char *table;                    /* 0x58 */
} DamPillOwner;

typedef struct DamPillState {
    char pad_00[0x38];
    DamPillOwner *owner;            /* 0x38 */
    char pad_3C[0x44 - 0x3C];
    int slot;                       /* 0x44 */
} DamPillState;

typedef struct Moby {
    char pad_00[0x58];
    DamPillState *state;            /* 0x58 */
} Moby;

extern void *memset(void *p, int v, unsigned int n);

void DamPill_Term__FP4Moby(Moby *self)
{
    DamPillState *state = self->state;
    int index;
    char *table;
    char *entry;

    index = state->slot;
    if (index != 0xFF) {
        table = state->owner->table;
        entry = table + (index << 5);
        if (((DamPillEntry *)entry)->flags & 1) {
            table[0x194]--;
        }
        memset(entry, 0, 0x20);
        state->slot = 0xFF;
    }
}
