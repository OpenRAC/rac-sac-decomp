/* LockShield_Deactivate__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives back the grid entry held by the attached slot, flags the object, and
 * stops the slot's positional sound when its handle is valid, then resets the
 * handle to the invalid one.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_159E78.c.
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
    char pad_04[0x20];
    unsigned int snd24;
} Slot;

typedef struct {
    char pad_00[0x45];
    unsigned char flag45;
    char pad_46[0x58 - 0x46];
    Slot *slot;
} Owner;

extern Obj G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(Obj *o, unsigned int index);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

static __inline__ void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(pool, *h);
        *h = 0xFFFF;
    }
}

void LockShield_Deactivate__FP4Moby(Owner *o)
{
    Slot *slot = o->slot;

    Release(&G_dynaGrid[slot->pool], &slot->handle);
    o->flag45 = 1;
    if (SOUND_IsHandleValid__FUi(slot->snd24) != 0) {
        SOUND_StopPositionalSound__FUib(slot->snd24, 1);
        slot->snd24 = G_invalidSoundHandle;
    }
}
