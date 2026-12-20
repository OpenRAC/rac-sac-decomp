/* JackOfAllTrades_Term__FP4Moby -- 132 bytes. LEVEL11.REL 0x0EEAD0 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 6 of 33 words differ.
 * The list head is read from a different offset: the attempt uses 0x34 in
 * the owner block while retail uses 0x54, so the first load after fetching
 * the owner differs, and the pointer to the head field that the loop reuses
 * differs with it. The loop also differs in registers: retail loads the
 * second hook's callee into a2 where the attempt uses v0, and the loop-end
 * test reloads the head through v0 where the attempt uses v1. The first
 * hook's path matches. Mismatch classes: wrong structure offset plus
 * register allocation.
 *
 * Walks the list head stored in the object's owner block and calls each
 * entry's two termination hooks (one at info+0x24, then one at info+0x14,
 * each with an adjusted this pointer and the moby) until the list is empty.
 *
 * Reopen with the owner-block head field moved to offset 0x54 (the earlier
 * belief that it sits at 0x34 was copied from a sibling and is contradicted
 * by the retail bytes), then re-measure to see whether the hook register
 * swap remains.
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

void JackOfAllTrades_Term__FP4Moby(struct Moby *self)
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
