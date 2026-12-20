/* SexyBot_Term__FP4Moby -- 132 bytes. LEVEL15.REL 0x0FEC90 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x56; 4 of 33 words differ.
 * Frame, prologue and loop shape match. In the second hook call retail
 * loads the hook pointer into the third argument register, where the
 * compiled code uses the temporary it used for the first hook call. The
 * list-head reload for the loop test also uses a different temporary than
 * the compiled code. Register allocation class.
 *
 * Walks the list hanging off the object's owner block and, for each head
 * entry, calls its two termination hooks (each with this-pointer
 * adjustment) until the list is empty.
 *
 * Reopen with the info pointer held in a local for each hook call and the
 * list head read through a local, then check whether the second hook
 * pointer moves into the third argument register.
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

void SexyBot_Term__FP4Moby(struct Moby *self)
{
    struct TermOwner *owner = self->owner;

    while (owner->head != 0) {
        struct TermEntry *entry = owner->head;

        entry->info->hook24((char *)entry + entry->info->adjust20, self);
        entry->info->hook14((char *)entry + entry->info->adjust10, self);
    }
}
