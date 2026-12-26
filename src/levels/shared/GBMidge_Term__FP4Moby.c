/* GBMidge_Term__FP4Moby -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the midge out of the world grid, the target controller and the collision
 * controller, then ends its states and its remaining effects.
 */

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                     /* 0x0E */
    unsigned char grid;                     /* 0x0F */
    const struct Moby *owner;               /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct Effect {
    struct Effect *next;                    /* 0x00 */
    struct Effect *prev;                    /* 0x04 */
    const VMethod *vtbl;                    /* 0x08 */
} Effect;

typedef struct EffectCallbackManager {
    Effect *head;                           /* 0x00 */
} EffectCallbackManager;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct GBMidgeContent {
    char pad_00[8];
    WorldGridTransientLink link;            /* 0x08 */
    StateMachine machine;                   /* 0x20 */
    char pad_34[0x50];
    unsigned int collisionId;               /* 0x84 */
    int unk_88;                             /* 0x88 */
    EffectCallbackManager effects;                     /* 0x8C */
} GBMidgeContent;

typedef struct GBMidgeParams {
    char pad_00[0x34];
    struct Moby *targetController;          /* 0x34 */
    struct Moby *collisionController;       /* 0x38 */
} GBMidgeParams;

typedef struct Moby {
    char pad_00[0x54];
    GBMidgeParams *params;                  /* 0x54 */
    GBMidgeContent *state;                  /* 0x58 */
} Moby;

/* The method that takes an effect out of its list has no result. */
typedef void (*EffectRemoveMethod)();

extern void TargetController_RemoveEntry__FP4MobyT0(Moby *controller, Moby *moby);
extern void CollisionController_Remove__FP4MobyUi(Moby *controller, unsigned int id);
extern void Terminate__12StateMachine(StateMachine *self);

static __inline__ void UnlinkNode(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void DestroyEffects(EffectCallbackManager *list, Moby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        effect->vtbl[4].func((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

void GBMidge_Term__FP4Moby(Moby *self)
{
    GBMidgeContent *content = self->state;
    GBMidgeParams *params = self->params;

    UnlinkNode(&content->link);
    TargetController_RemoveEntry__FP4MobyT0(params->targetController, self);
    if (content->collisionId != 0xFF) {
        CollisionController_Remove__FP4MobyUi(params->collisionController, content->collisionId);
    }
    Terminate__12StateMachine(&content->machine);
    DestroyEffects(&content->effects, self);
}
