/* Kingpin_DestroyLivingGuards__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes every guard of the kingpin and marks them all as gone.
 */

typedef struct GuardTable {
    struct Moby *guards[4];         /* 0x00 */
} GuardTable;

typedef struct GuardList {
    char pad_00[0x45];
    unsigned char count;            /* 0x45 */
    char pad_46[0xE];
    GuardTable *table;              /* 0x54 */
} GuardList;

typedef struct KingpinParams {
    char pad_00[8];
    GuardList *guardList;           /* 0x08 */
} KingpinParams;

typedef struct KingpinVars {
    char pad_00[0x98];
    unsigned char guardAlive[4];    /* 0x98 */
} KingpinVars;

typedef struct Moby {
    char pad_00[0x54];
    KingpinParams *params;          /* 0x54 */
    KingpinVars *vars;              /* 0x58 */
} Moby;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ Moby *GetGuard(const KingpinParams *params, unsigned int index)
{
    return params->guardList->table->guards[index];
}

void Kingpin_DestroyLivingGuards__FP4Moby(Moby *self)
{
    KingpinParams *params = self->params;
    KingpinVars *vars = self->vars;
    unsigned int count = params->guardList->count;
    unsigned int i;

    for (i = 0; i < count; i++) {
        Moby *guard = GetGuard(params, i);

        vars->guardAlive[i] = 0;
        MOBY_DestroyMoby__FP4MobybN21(guard, 0, 0, 0);
    }
}
