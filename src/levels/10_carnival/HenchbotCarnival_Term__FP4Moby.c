/* HenchbotCarnival_Term__FP4Moby -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the henchbot's slot back to its controller, takes it out of the world grid
 * and stops its effects.
 */

/* Virtual functions of an effect, each with its object adjustment. */
typedef struct EffectVtbl {
    char pad_00[0x10];
    short destroyDelta;             /* 0x10 */
    short destroyIndex;             /* 0x12 */
    void (*destroy)(void *self, struct Moby *moby); /* 0x14 */
    char pad_18[8];
    short stopDelta;                /* 0x20 */
    short stopIndex;                /* 0x22 */
    int (*stop)(void *self, struct Moby *moby); /* 0x24 */
} EffectVtbl;

/* A running effect; the manager keeps the first of a list. */
typedef struct EffectCallback {
    char pad_00[8];
    const EffectVtbl *vtbl;         /* 0x08 */
} EffectCallback;

typedef struct EffectCallbackManager {
    EffectCallback *first;          /* 0x00 */
} EffectCallbackManager;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct ControllerSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} ControllerSlot;

typedef struct ControllerState {
    ControllerSlot slots[12];       /* 0x000 */
    char pad_180[0x14];
    unsigned char activeCount;      /* 0x194 */
} ControllerState;

typedef struct Controller {
    char pad_00[0x58];
    ControllerState *state;         /* 0x58 */
} Controller;

typedef struct HenchbotCarnivalParams {
    char pad_00[0x3C];
    Controller *controller;         /* 0x3C */
} HenchbotCarnivalParams;

typedef struct HenchbotCarnivalContent {
    char pad_000[8];
    WorldGridTransientLink link;    /* 0x008 */
    char pad_020[0x34];
    unsigned int slot;              /* 0x054 */
    char pad_058[0x168];
    EffectCallbackManager effects;  /* 0x1C0 */
} HenchbotCarnivalContent;

typedef struct Moby {
    char pad_00[0x54];
    HenchbotCarnivalParams *params; /* 0x54 */
    HenchbotCarnivalContent *content;   /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

extern void *memset(void *dst, int value, unsigned int size);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

static __inline__ void RemoveTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

/* Stops every effect of a moby and takes it off the list. */
static __inline__ void RemoveAllEffects(EffectCallbackManager *effects, Moby *moby)
{
    while (effects->first != 0) {
        EffectCallback *effect = effects->first;

        effect->vtbl->stop((char *)effect + effect->vtbl->stopDelta, moby);
        effect->vtbl->destroy((char *)effect + effect->vtbl->destroyDelta, moby);
    }
}

static __inline__ void ReleaseSlot(Controller *controller, unsigned int index)
{
    ControllerState *state = controller->state;
    ControllerSlot *slot = &state->slots[index];

    if (slot->flags & 1)
        state->activeCount--;
    memset(slot, 0, sizeof(ControllerSlot));
}

void HenchbotCarnival_Term__FP4Moby(Moby *self)
{
    HenchbotCarnivalParams *params = self->params;
    HenchbotCarnivalContent *content = self->content;

    if (content->slot != 0xFF) {
        ReleaseSlot(params->controller, content->slot);
        content->slot = 0xFF;
        self->flags &= ~0x10;
    }
    RemoveTransient(&content->link);
    RemoveAllEffects(&content->effects, self);
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
}
