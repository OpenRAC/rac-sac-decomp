/* ShockRocketShotGroundFX_Term__FP4Moby -- 132 bytes. LEVEL3.REL 0x122D90 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x56; 4 of 33 words differ.
 * Prologue, frame and loop structure match. In the second hook call the
 * compiler uses a different temporary for the hook pointer than retail,
 * which uses the third argument register. The list-head reload in the loop
 * test also uses a different temporary than retail's. Register allocation.
 *
 * Walks the list of entries hanging off the object's owner block and calls
 * each entry's two termination hooks (with this-pointer adjustment) until
 * the list is empty.
 *
 * Reopen with the hook pointers fetched into locals ahead of each call, to
 * see whether the allocator picks the third argument register for the
 * second hook.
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
    struct TermEntry *head;                      /* 0x00 */
};

struct Moby {
    char pad_00[0x58];
    struct TermOwner *owner;                     /* 0x58 */
};

void ShockRocketShotGroundFX_Term__FP4Moby(struct Moby *self)
{
    struct TermOwner *owner = self->owner;

    while (owner->head != 0) {
        struct TermEntry *entry = owner->head;

        entry->info->hook24((char *)entry + entry->info->adjust20, self);
        entry->info->hook14((char *)entry + entry->info->adjust10, self);
    }
}
