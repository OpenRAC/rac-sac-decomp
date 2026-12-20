/* Countess_Term__FP4Moby -- 132 bytes. LEVEL7.REL 0x0C8828 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x56; 4 of 33 words differ.
 * Same as the other Term functions of this shape: everything matches until
 * the second hook call. There retail holds the second hook pointer in an
 * argument register rather than a temporary, and the loop-test reload lands
 * in a different temporary than the attempt uses. Register allocation only.
 *
 * Termination callback that walks the list of child entries hanging off the
 * moby's owner block and calls each entry's two teardown hooks until the
 * list is empty.
 *
 * Reopen with the same alternative loop forms tried on the sibling Term
 * functions (do/while, or a distinct temporary for the second hook), and
 * compare the second hook call in the diff after each change.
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

void Countess_Term__FP4Moby(struct Moby *self)
{
    struct TermOwner *owner = self->owner;

    while (owner->head != 0) {
        struct TermEntry *entry = owner->head;

        entry->info->hook24((char *)entry + entry->info->adjust20, self);
        entry->info->hook14((char *)entry + entry->info->adjust10, self);
    }
}
