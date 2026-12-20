/* HenchbotGangMember_Term__FP4Moby -- 132 bytes. LEVEL10.REL 0x0E1BF8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x56; 4 of 33 words differ.
 * The prologue and the first hook call match. For the second hook, retail
 * keeps the function pointer in an argument register and reloads the head
 * into a different temporary at the loop test, while the compiled code uses
 * other temporaries for both. Mismatch class is register allocation.
 *
 * Walks the list head stored in the moby's owner block and, for each entry,
 * calls its two termination hooks through the entry's info record,
 * repeating until the list head is empty.
 *
 * Reopen with a different declared return type or parameter list for the
 * hook function pointers (for example void return, or an extra argument),
 * which changes which registers the call sequence reserves, or with the
 * head read through the owner pointer instead of an alias.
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

void HenchbotGangMember_Term__FP4Moby(struct Moby *self)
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
