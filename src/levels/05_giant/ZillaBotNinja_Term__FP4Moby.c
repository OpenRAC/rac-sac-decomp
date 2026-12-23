/* ZillaBotNinja_Term__FP4Moby -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the slot of a ninja, unlinks it from the world grid and lets go of
 * its effects.
 */

typedef struct Moby Moby;

typedef struct NinjaSlot {
    char pad_00[0x1A];
    unsigned short flags;   /* 0x1A */
    char pad_1C[0x04];
} NinjaSlot;

typedef struct NinjaManager {
    NinjaSlot slots[12];    /* 0x000 */
    char pad_180[0x14];
    unsigned char count;    /* 0x194 */
} NinjaManager;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;     /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct Effect Effect;

typedef struct EffectMethods {
    char pad_00[0x10];
    short detachDelta;      /* 0x10 */
    short detachIndex;
    void (*detach)(void *self, Moby *moby); /* 0x14 */
    char pad_18[0x08];
    short stopDelta;        /* 0x20 */
    short stopIndex;
    int (*stop)(void *self, Moby *moby); /* 0x24 */
} EffectMethods;

struct Effect {
    int unk_00;
    int unk_04;
    const EffectMethods *methods; /* 0x08 */
};

typedef struct EffectList {
    Effect *first;
} EffectList;

typedef struct NinjaState {
    char pad_00[0x08];
    WorldGridTransientLink link; /* 0x08 */
    char pad_20[0x58];
    unsigned char slot;     /* 0x78 */
    char pad_79[0x03];
    EffectList effects;     /* 0x7C */
} NinjaState;

struct Moby {
    char pad_00[0x58];
    void *state;            /* 0x58 */
};

extern Moby *D_L05_0020386C;
extern void *memset(void *dst, int value, unsigned int size);

static __inline__ void FreeSlot(Moby *owner, unsigned char index)
{
    if (index != 0xFF) {
        NinjaManager *manager = (NinjaManager *)owner->state;
        NinjaSlot *slot = &manager->slots[index];

        if (slot->flags & 1) {
            manager->count--;
        }
        memset(slot, 0, sizeof(NinjaSlot));
    }
}

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void ReleaseEffects(EffectList *list, Moby *moby)
{
    while (list->first != 0) {
        Effect *effect = list->first;

        effect->methods->stop((char *)effect + effect->methods->stopDelta, moby);
        effect->methods->detach((char *)effect + effect->methods->detachDelta, moby);
    }
}

void ZillaBotNinja_Term__FP4Moby(Moby *self)
{
    NinjaState *state = (NinjaState *)self->state;

    FreeSlot(D_L05_0020386C, state->slot);
    Unlink(&state->link);
    ReleaseEffects(&state->effects, self);
}
