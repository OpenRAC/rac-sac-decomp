/* HenchbotA_Term__FP4Moby -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the henchbot out of its controllers and the world grid, stops its effects
 * and, if it was dying, blows it up for good.
 */

typedef struct State {
    struct State *next;             /* 0x00 */
    struct State *previous;         /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *owner;                    /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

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

typedef struct HenchbotParams {
    char pad_00[0x34];
    struct Moby *targetController;  /* 0x34 */
    struct Moby *collisionController;   /* 0x38 */
} HenchbotParams;

typedef struct HenchbotAContent {
    char pad_000[8];
    WorldGridTransientLink link;    /* 0x008 */
    StateMachine machine;           /* 0x020 */
    char pad_034[0x68];
    State death;                    /* 0x09C */
    char pad_0A8[0x7C];
    unsigned int collisionSlot;     /* 0x124 */
    char pad_128[4];
    EffectCallbackManager effects;  /* 0x12C */
} HenchbotAContent;

typedef struct Moby {
    char pad_00[0x54];
    HenchbotParams *params;         /* 0x54 */
    HenchbotAContent *content;      /* 0x58 */
} Moby;

extern unsigned char D_L04_00289DB4;
extern void TargetController_RemoveEntry__FP4MobyT0(Moby *controller, Moby *enemy);
extern void CollisionController_Remove__FP4MobyUi(Moby *controller, unsigned int slot);
extern void HenchbotShared_Explode__FP4Moby(Moby *moby);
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

static __inline__ int IsInState(const StateMachine *machine, const State *state)
{
    return machine->current == state;
}

void HenchbotA_Term__FP4Moby(Moby *self)
{
    HenchbotParams *params = self->params;
    HenchbotAContent *content = self->content;

    TargetController_RemoveEntry__FP4MobyT0(params->targetController, self);
    CollisionController_Remove__FP4MobyUi(params->collisionController, content->collisionSlot);
    RemoveTransient(&content->link);
    RemoveAllEffects(&content->effects, self);
    if (IsInState(&content->machine, &content->death)) {
        D_L04_00289DB4 = 1;
        HenchbotShared_Explode__FP4Moby(self);
        LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    }
}
