/* Kingpin_GetLivingGuardCount__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the nonzero flag bytes of the guard table, whose length is read
 * from the owner's sub-record.
 *
 * Adapted from rac-sac-decomp src/levels/09_cafeteria/Arena2SwarmSpawner_GetNumActiveTubes__FP4Moby_L09.c.
 */

struct GuardSub {
    unsigned char pad_00[0x45];
    unsigned char count;                /* 0x45 */
};

struct GuardOwnerLink {
    unsigned char pad_00[0x8];
    struct GuardSub *sub;               /* 0x08 */
};

struct GuardTable {
    unsigned char pad_00[0x98];
    unsigned char flags[1];             /* 0x98: one flag byte per guard */
};

struct KingpinMoby {
    unsigned char pad_00[0x54];
    struct GuardOwnerLink *link;        /* 0x54 */
    struct GuardTable *table;           /* 0x58 */
};

int Kingpin_GetLivingGuardCount__FP4Moby(struct KingpinMoby *self)
{
    struct GuardOwnerLink *link = self->link;
    struct GuardTable *table = self->table;
    unsigned int count = link->sub->count;
    unsigned int i;
    int living = 0;

    for (i = 0; i < count; i++) {
        if (table->flags[i] != 0)
            living++;
    }
    return living;
}
