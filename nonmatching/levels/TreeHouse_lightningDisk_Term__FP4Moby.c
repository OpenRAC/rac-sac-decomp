/* TreeHouse_lightningDisk_Term__FP4Moby -- 132 bytes. LEVEL31.REL 0x0F5BE0 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x56; 4 of 33 words differ.
 * The control flow and loads are the same, but the second hook pointer is
 * loaded into a different temporary (the compiled code uses the
 * return-value register, retail uses an argument register), and the
 * loop-condition reload uses a different register as well. Mismatch class:
 * register allocation.
 *
 * Walks the list hanging off the moby's owner block and calls two
 * termination hooks for each entry until the list is empty.
 *
 * Reopen by loading the second hook pointer into a local before the first
 * hook call and calling through that local, and by reading the list head
 * through a fresh local, so the temporaries are not taken from the
 * return-value or argument registers. The sibling's form is not a fix,
 * since it fails on the same register.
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

void TreeHouse_lightningDisk_Term__FP4Moby(struct Moby *self)
{
    struct TermOwner *owner = self->owner;

    while (owner->head != 0) {
        struct TermEntry *entry = owner->head;

        entry->info->hook24((char *)entry + entry->info->adjust20, self);
        entry->info->hook14((char *)entry + entry->info->adjust10, self);
    }
}
