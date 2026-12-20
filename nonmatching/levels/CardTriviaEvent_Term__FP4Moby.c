/* CardTriviaEvent_Term__FP4Moby -- 132 bytes. LEVEL15.REL 0x0BD7E0 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x56; 4 of 33 words differ.
 * Everything matches through the first hook call and the setup of the
 * second. The second hook pointer and the loop-test reload take different
 * temporaries than retail, and retail holds the hook pointer in an argument
 * register. Register allocation mismatch only, with no reordering.
 *
 * Termination callback that walks the list of child entries hanging off the
 * moby's owner block and calls each entry's two teardown hooks until the
 * list is empty.
 *
 * Reopen with the loop written as do/while, or with the hook call results
 * consumed differently so the second hook pointer gets its own temporary.
 * Then check the same form against the other Term functions with this body
 * shape.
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

void CardTriviaEvent_Term__FP4Moby(struct Moby *self)
{
    struct TermOwner *owner = self->owner;

    while (owner->head != 0) {
        struct TermEntry *entry = owner->head;

        entry->info->hook24((char *)entry + entry->info->adjust20, self);
        entry->info->hook14((char *)entry + entry->info->adjust10, self);
    }
}
