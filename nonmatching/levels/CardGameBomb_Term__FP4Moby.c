/* CardGameBomb_Term__FP4Moby -- 132 bytes. LEVEL15.REL 0x0BD0C8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 6 of 33 words differ.
 * The attempt reads the list head at offset 0x34 of the owner, but retail
 * reads it at offset 0x10, so the first differences are the load and the
 * address of the head. Beyond that, retail keeps the second hook pointer in
 * a different register and reloads the head into a different temporary for
 * the loop test. Mismatch class: wrong field offset plus register
 * allocation.
 *
 * Walks the list head held in the moby's owner block and calls each entry's
 * two termination hooks, looping until the head is empty.
 *
 * Reopen with the head field at offset 0x10 of the owner block (the offset
 * in the attempt looks copied from a sibling), then re-diff to see whether
 * the hook-register differences remain.
 */
struct TermInfo {
    char pad_00[0x10];
    short adjust10;                              /* 0x10 */
    char pad_12[0x14 - 0x12];
    int (*hook14)(void *entry, void *self);      /* 0x14 */
    char pad_18[0x20 - 0x18];
    short adjust20;                              /* 0x20 */
    char pad_22[0x24 - 0x22];
    int (*hook24)(void *entry, void *self);      /* 0x24 */
};

struct TermEntry {
    char pad_00[0x08];
    struct TermInfo *info;                       /* 0x08 */
};

struct TermOwner {
    char pad_00[0x34];
    struct TermEntry *head;                      /* 0x34 */
};

struct Moby {
    char pad_00[0x58];
    struct TermOwner *owner;                     /* 0x58 */
};

void CardGameBomb_Term__FP4Moby(struct Moby *self)
{
    struct TermOwner *owner = self->owner;
    struct TermEntry **head = &owner->head;

    if (owner->head != 0) {
        do {
            struct TermEntry *entry = *head;

            entry->info->hook24((char *)entry + entry->info->adjust20, self);
            entry->info->hook14((char *)entry + entry->info->adjust10, self);
        } while (*head != 0);
    }
}
