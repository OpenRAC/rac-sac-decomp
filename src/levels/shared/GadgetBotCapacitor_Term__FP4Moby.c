/* GadgetBotCapacitor_Term__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives back the pool entry held by the attached slot, marks the slot empty,
 * destroys the attached moby and stops the positional sound of the slot.
 *
 * Adapted from rac5-sm-decomp src/levels/05_medical_outpost/LEVEL_05_17E210.c
 * (release pattern only).
 */

struct Moby;

typedef struct {
    char pad68[0x68];
} WorldGrid;

typedef struct {
    unsigned short handle;          /* 0x00 */
    char pad_02;                    /* 0x02 */
    unsigned char pool;             /* 0x03 */
    char pad_04[4];                 /* 0x04 */
    struct Moby *moby;              /* 0x08 */
    char pad_0C[0x70 - 0x0C];
    unsigned int sound;             /* 0x70 */
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slot;                     /* 0x58 */
} Owner;

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *o, unsigned int index);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

static __inline__ void Release(WorldGrid *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(pool, *h);
        *h = 0xFFFF;
    }
}

void GadgetBotCapacitor_Term__FP4Moby(Owner *o)
{
    Slot *slot = o->slot;

    Release(&G_dynaGrid[slot->pool], &slot->handle);
    if (slot->moby != 0) {
        MOBY_DestroyMoby__FP4MobybN21(slot->moby, 1, 1, 1);
        slot->moby = 0;
    }
    if (slot->sound != 0) {
        SOUND_StopPositionalSound__FUib(slot->sound, 1);
    }
}
