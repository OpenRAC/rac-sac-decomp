/* HenchbotHighStakes_Term__FP4Moby -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a henchbot: leaves the collision and target controllers and the world
 * grid, destroys its weapon and status effects and gives back its attack slot.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaLizardThug_Term__FP4Moby.c.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct VMethod {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    int (*func)();                          /* 0x04 */
} VMethod;

typedef struct Effect {
    struct Effect *next;                    /* 0x00 */
    struct Effect *prev;                    /* 0x04 */
    const VMethod *vtbl;                    /* 0x08 */
} Effect;

typedef struct EffectList {
    Effect *head;                           /* 0x00 */
} EffectList;

typedef struct GridLink {
    struct GridLink *next;                  /* 0x00 */
    char pad_04[0x10];
    struct GridLink **prev;                 /* 0x14 */
} GridLink;

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    u16 flags;                              /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];                   /* 0x000 */
    char pad_180[0x14];
    u8 numActive;                           /* 0x194 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;                   /* 0x58 */
} ControllerMoby;

typedef struct HenchbotParams {
    char pad_00[0x34];
    struct Moby *targetController;          /* 0x34 */
    struct Moby *collisionController;       /* 0x38 */
} HenchbotParams;

typedef struct HenchbotState {
    char pad_00[8];
    GridLink link;                          /* 0x08 */
    ControllerMoby *controller;             /* 0x20 */
    u32 slot;                               /* 0x24 */
    u32 collisionId;                        /* 0x28 */
    char pad_2C[0x2C];
    struct Moby *weapon;                    /* 0x58 */
    char pad_5C[8];
    u32 sound;                              /* 0x64 */
    char pad_68[0x1A8];
    EffectList effects;                     /* 0x210 */
} HenchbotState;

typedef struct Moby {
    char pad_00[0x54];
    HenchbotParams *params;                 /* 0x54 */
    HenchbotState *state;                   /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
} Moby;

extern void *memset(void *dst, int value, u32 size);
extern void CollisionController_Remove__FP4MobyUi(Moby *controller, u32 id);
extern void TargetController_RemoveEntry__FP4MobyT0(Moby *controller, Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_StopSound__FUi(u32 handle);

/* Frees an attack slot. */
static __inline__ void ReleaseSlot(ControllerMoby *controller, u32 slot)
{
    ControllerData *data = controller->data;
    AttackSlot *entry = &data->slots[slot];

    if (entry->flags & 1) {
        data->numActive--;
    }
    memset(entry, 0, sizeof(AttackSlot));
}

static __inline__ void UnlinkNode(GridLink *link)
{
    if (link->prev != 0) {
        *link->prev = link->next;
        if (link->next != 0) {
            link->next->prev = link->prev;
        }
        link->prev = 0;
    }
}

/* Two methods of an effect: ending it on the enemy tells whether it was still
 * running, removing it from the list returns nothing. */
typedef int (*EffectEndMethod)();
typedef void (*EffectRemoveMethod)();

static __inline__ void DestroyEffects(EffectList *list, Moby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

void HenchbotHighStakes_Term__FP4Moby(Moby *moby)
{
    HenchbotState *state = moby->state;
    HenchbotParams *params = moby->params;

    CollisionController_Remove__FP4MobyUi(params->collisionController, state->collisionId);
    TargetController_RemoveEntry__FP4MobyT0(params->targetController, moby);
    UnlinkNode(&state->link);
    if (state->weapon != 0) {
        MOBY_DestroyMoby__FP4MobybN21(state->weapon, 1, 1, 1);
        MOBY_StopSound__FUi(state->sound);
    }
    DestroyEffects(&state->effects, moby);
    if (state->slot != 0xFF) {
        ReleaseSlot(state->controller, state->slot);
        state->slot = 0xFF;
        moby->flags &= ~0x10;
    }
}
