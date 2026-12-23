/* AmoeboidSmall_Term__FP4Moby -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a small amoeboid: gives back its attack slot in the enemy controller, takes
 * it out of the world grid, destroys its status effects and, when the moby is
 * flagged for it, keeps it from respawning after a checkpoint.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaTyranoid_Term__FP4Moby.c.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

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

typedef struct EffectList {
    Effect *head;                           /* 0x00 */
} EffectList;

typedef struct GridLink {
    struct GridLink *next;                  /* 0x00 */
    char pad_04[0x10];
    struct GridLink *previous;              /* 0x14 */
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

typedef struct AmoeboidSmallParams {
    char pad_00[0x40];
    ControllerMoby *controller;             /* 0x40 */
} AmoeboidSmallParams;

typedef struct AmoeboidSmallState {
    char pad_00[8];
    GridLink link;                          /* 0x08 */
    char pad_20[0x1C];
    u32 slot;                               /* 0x3C */
    char pad_40[0x17];
    u8 inGrid;                              /* 0x57 */
    char pad_58[0x1D4];
    EffectList effects;                     /* 0x22C */
} AmoeboidSmallState;

typedef struct Moby {
    char pad_00[0x54];
    AmoeboidSmallParams *params;            /* 0x54 */
    AmoeboidSmallState *state;              /* 0x58 */
    char pad_5C[8];
    u32 flags;                              /* 0x64 */
} Moby;

extern void *memset(void *dst, int value, u32 size);
extern void EnemyController_StopChase__FP4MobyUi(ControllerMoby *controller, u32 slot);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

static __inline__ int IsAttacking(ControllerMoby *controller, u32 slot)
{
    return controller->data->slots[slot].flags & 1;
}

/* Frees an attack slot; 0xFF stands for no slot. */
static __inline__ void ReleaseSlot(ControllerMoby *controller, u32 slot)
{
    if (slot != 0xFF) {
        ControllerData *data = controller->data;
        AttackSlot *entry = &data->slots[slot];

        if (entry->flags & 1) {
            data->numActive--;
        }
        memset(entry, 0, sizeof(AttackSlot));
    }
}

static __inline__ void Unlink(GridLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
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

void AmoeboidSmall_Term__FP4Moby(Moby *self)
{
    AmoeboidSmallState *state = self->state;
    AmoeboidSmallParams *params = self->params;

    if (state->slot != 0xFF) {
        if (IsAttacking(params->controller, state->slot)) {
            EnemyController_StopChase__FP4MobyUi(params->controller, state->slot);
        }
        ReleaseSlot(params->controller, state->slot);
    }
    if (state->inGrid != 0) {
        Unlink(&state->link);
    }
    DestroyEffects(&state->effects, self);
    if (self->flags & 8) {
        LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    }
}
