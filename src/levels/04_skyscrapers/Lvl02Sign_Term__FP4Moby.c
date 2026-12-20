/* Lvl02Sign_Term__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives back the grid entry held by the attached slot, then stops the three
 * positional sounds of the slot when they are set.
 *
 * Adapted from rac5-sm-decomp src/levels/05_medical_outpost/LEVEL_05_17E210.c.
 */

typedef struct {
    char pad60[0x60];
    void *entries;
    void *nodes;
} Obj;

typedef struct {
    unsigned short handle;
    char pad_02;
    unsigned char pool;
    char pad_04[0x10];
    unsigned int snd14;
    unsigned int snd18;
    unsigned int snd1C;
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slot;
} Owner;

extern Obj G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(Obj *o, unsigned int index);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

static __inline__ void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(pool, *h);
        *h = 0xFFFF;
    }
}

void Lvl02Sign_Term__FP4Moby(Owner *o)
{
    Slot *slot = o->slot;

    Release(&G_dynaGrid[slot->pool], &slot->handle);
    if (slot->snd14 != 0) {
        SOUND_StopPositionalSound__FUib(slot->snd14, 1);
    }
    if (slot->snd18 != 0) {
        SOUND_StopPositionalSound__FUib(slot->snd18, 1);
    }
    if (slot->snd1C != 0) {
        SOUND_StopPositionalSound__FUib(slot->snd1C, 1);
    }
}
