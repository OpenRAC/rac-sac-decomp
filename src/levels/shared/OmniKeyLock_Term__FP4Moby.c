/* OmniKeyLock_Term__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives back the pool entry held by the attached slot, marks the slot empty,
 * destroys the slot's moby and detaches the slot's effect from the active
 * player's moby.
 *
 * Adapted from rac5-sm-decomp src/levels/05_medical_outpost/LEVEL_05_17E210.c
 * (release pattern only; the moby and effect tail is written from the listing).
 */

struct Moby;

typedef struct {
    char pad68[0x68];
} Obj;

typedef struct {
    unsigned short handle;          /* 0x00 */
    char pad_02;                    /* 0x02 */
    unsigned char pool;             /* 0x03 */
    char pad_04[4];                 /* 0x04 */
    struct Moby *moby;              /* 0x08 */
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slot;                     /* 0x58 */
} Owner;

typedef struct {
    char pad_000[0x260];
    struct Moby *moby;              /* 0x260 */
} Player;

extern Obj G_dynaGrid[];
extern Player *g_pActivePlayer;
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(Obj *o, unsigned int index);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(struct Moby *moby, int flag);
extern void DetachEffect__14EffectCallbackP4Moby(void *effect, struct Moby *moby);

static __inline__ void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(pool, *h);
        *h = 0xFFFF;
    }
}

void OmniKeyLock_Term__FP4Moby(Owner *o)
{
    Slot *slot = o->slot;
    Player *player;

    Release(&G_dynaGrid[slot->pool], &slot->handle);
    player = g_pActivePlayer;
    if (slot->moby != 0) {
        MOBY_DestroyMobyCompletely__FP4Mobyb(slot->moby, 1);
        DetachEffect__14EffectCallbackP4Moby((char *)slot + 0x10, player->moby);
    }
}
