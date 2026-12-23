/* HenchbotGangMember_Term__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Termination callback: takes every object still in the list of the moby's
 * state out of it and disposes of it, through two virtual methods, until
 * the list is empty.
 */
struct TermInfo {
    char pad_00[0x10];
    short adjust10;                              /* 0x10 */
    char pad_12[0x14 - 0x12];
    void (*hook14)(void *entry, void *self);     /* 0x14 */
    char pad_18[0x20 - 0x18];
    short adjust20;                              /* 0x20 */
    char pad_22[0x24 - 0x22];
    int (*hook24)(void *entry, void *self);      /* 0x24 */
};

struct TermEntry {
    char pad_00[0x08];
    struct TermInfo *info;                       /* 0x08 */
};

struct TermList {
    struct TermEntry *head;                      /* 0x00 */
};

struct TermOwner {
    char pad_00[0x34];
    struct TermList list;                        /* 0x34 */
};

struct Moby {
    char pad_00[0x58];
    struct TermOwner *owner;                     /* 0x58 */
};

static __inline__ void TermAll(struct TermList *list, struct Moby *self)
{
    while (list->head != 0) {
        struct TermEntry *entry = list->head;

        entry->info->hook24((char *)entry + entry->info->adjust20, self);
        entry->info->hook14((char *)entry + entry->info->adjust10, self);
    }
}

void HenchbotGangMember_Term__FP4Moby(struct Moby *self)
{
    TermAll(&self->owner->list, self);
}
