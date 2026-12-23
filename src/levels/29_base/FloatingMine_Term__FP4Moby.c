/* FloatingMine_Term__FP4Moby -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives back the slot the mine holds in its enemy controller, releases its
 * effects and takes it out of the world grid.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaAmoeboid_Term__FP4Moby.c.
 */

typedef struct EffectCallback EffectCallback;

typedef struct EffectMethod {
    short offset;                   /* 0x00 */
    short pad_02;
    int (*call)(void *self, struct Moby *owner);    /* 0x04 */
} EffectMethod;

typedef struct EffectRemoveMethod {
    short offset;                   /* 0x00 */
    short pad_02;
    void (*call)(void *self, struct Moby *owner);   /* 0x04 */
} EffectRemoveMethod;

typedef struct EffectVtable {
    EffectMethod unk_00[2];         /* 0x00 */
    EffectRemoveMethod remove;      /* 0x10 */
    EffectMethod unk_18;            /* 0x18 */
    EffectMethod end;               /* 0x20 */
} EffectVtable;

/* An effect attached to the moby, removed with it. */
struct EffectCallback {
    char pad_00[8];
    const EffectVtable *vtable;     /* 0x08 */
};

typedef struct EffectCallbackManager {
    EffectCallback *head;           /* 0x00 */
} EffectCallbackManager;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct FloatingMineState {
    WorldGridTransientLink link;    /* 0x00 */
    unsigned int slot;              /* 0x18 */
    EffectCallbackManager effects;  /* 0x1C */
    int sound;                      /* 0x20 */
} FloatingMineState;

typedef struct EnemySlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} EnemySlot;

typedef struct EnemyControllerState {
    EnemySlot slots[12];            /* 0x00 */
    char pad_180[0x14];
    unsigned char numActive;        /* 0x194 */
} EnemyControllerState;

typedef struct FloatingMineParams {
    char pad_00[0x34];
    struct Moby *controller;        /* 0x34 */
} FloatingMineParams;

typedef struct Moby {
    char pad_00[0x54];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

extern void *memset(void *dst, int value, unsigned int size);

/* Frees a slot of an enemy controller; 0xFF stands for no slot. */
static __inline__ void ReleaseSlot(Moby *controller, unsigned int slot)
{
    if (slot != 0xFF) {
        EnemyControllerState *state = controller->state;
        EnemySlot *entry = &state->slots[slot];

        if (entry->flags & 1)
            state->numActive--;
        memset(entry, 0, sizeof(EnemySlot));
    }
}

static __inline__ void ReleaseEffects(EffectCallbackManager *manager, struct Moby *moby)
{
    while (manager->head != 0) {
        EffectCallback *effect = manager->head;

        effect->vtable->end.call((char *)effect + effect->vtable->end.offset, moby);
        effect->vtable->remove.call((char *)effect + effect->vtable->remove.offset, moby);
    }
}

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

void FloatingMine_Term__FP4Moby(Moby *self)
{
    FloatingMineParams *params = self->params;
    FloatingMineState *state = self->state;

    ReleaseSlot(params->controller, state->slot);
    ReleaseEffects(&state->effects, self);
    UnlinkTransient(&state->link);
}
