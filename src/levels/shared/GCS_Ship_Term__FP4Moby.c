/* GCS_Ship_Term__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls two virtual methods on the first member of the ship's list until the list is empty, then
 * destroys the laser object. The names of the methods and of the members are descriptive.
 */

typedef struct Moby Moby;
typedef struct GCS_ShipPart GCS_ShipPart;

/* Each virtual method has the adjustment of the object pointer and the code. */
typedef struct PartVtbl {
    char pad_00[0x10];
    short releaseDelta;                     /* 0x10 */
    short releaseIndex;
    void (*release)(void *self, Moby *moby); /* 0x14 */
    char pad_18[8];
    short detachDelta;                      /* 0x20 */
    short detachIndex;
    int (*detach)(void *self, Moby *moby); /* 0x24 */
} PartVtbl;

struct GCS_ShipPart {
    char pad_00[8];
    PartVtbl *vtbl;                         /* 0x08 */
};

typedef struct GCS_ShipList {
    GCS_ShipPart *first;                    /* 0x00 */
} GCS_ShipList;

typedef struct GCS_ShipState {
    char pad_00[0x4C];
    GCS_ShipList list;                      /* 0x4C */
} GCS_ShipState;

struct Moby {
    char pad_00[0x58];
    GCS_ShipState *state;                   /* 0x58 */
};

typedef struct GCSHIP {
    char pad_000[0x1F4];
    Moby *laser;                            /* 0x1F4 */
} GCSHIP;

extern GCSHIP g_gcship;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void ReleaseAll(GCS_ShipList *list, Moby *moby)
{
    while (list->first != 0) {
        GCS_ShipPart *part = list->first;

        part->vtbl->detach((char *)part + part->vtbl->detachDelta, moby);
        part->vtbl->release((char *)part + part->vtbl->releaseDelta, moby);
    }
}

void GCS_Ship_Term__FP4Moby(Moby *self)
{
    ReleaseAll(&self->state->list, self);
    MOBY_DestroyMoby__FP4MobybN21(g_gcship.laser, 1, 1, 1);
}
