/* Lvl04GondalaCombatCtrl_Term__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the mobys held in the slots of the manager the fight controller points
 * to. As in the retail code, the slots in use are counted again on every turn, and
 * that number, not the number of slots, ends the loop.
 */

typedef struct Moby {
    char pad_00[0x54];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct Slot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} Slot;

typedef struct CombatCtrlParams {
    char pad_00[0x14];
    Moby *manager;                  /* 0x14 */
} CombatCtrlParams;

extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

/* Number of slots in use. */
static __inline__ unsigned int CountUsed(const Moby *manager)
{
    const Slot *slots = manager->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (slots[i].moby != 0)
            count++;
    }
    return count;
}

static __inline__ Slot *At(const Moby *manager, unsigned int i)
{
    return &((Slot *)manager->state)[i];
}

void Lvl04GondalaCombatCtrl_Term__FP4Moby(Moby *self)
{
    CombatCtrlParams *params = self->params;
    unsigned int i;

    for (i = 0;; i++) {
        Moby *moby;

        if (i >= CountUsed(params->manager))
            return;
        moby = At(params->manager, i)->moby;
        if (moby != 0)
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
