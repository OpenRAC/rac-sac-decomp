/* StaticMidge_Term__FP4Moby -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a static midge: takes it out of the world grid, gives back its attack
 * slot in the enemy controller, destroys its remaining status effects and keeps
 * it from respawning when its flag asks for that.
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

typedef struct MidgeParams {
    char pad_00[0x38];
    ControllerMoby *controller;             /* 0x38 */
} MidgeParams;

typedef struct MidgeData {
    char pad_00[8];
    GridLink link;                          /* 0x008 */
    char pad_20[0x33];
    u8 slot;                                /* 0x053 */
    char pad_54[0x39D];
    u8 solid;                               /* 0x3F1 */
    char pad_3F2[2];
    EffectList effects;                     /* 0x3F4 */
} MidgeData;

typedef struct MidgeMoby {
    char pad_00[0x54];
    MidgeParams *params;                    /* 0x54 */
    MidgeData *data;                        /* 0x58 */
    char pad_5C[8];
    u32 flags;                              /* 0x64 */
} MidgeMoby;

extern void *memset(void *dst, int value, u32 size);
extern void EnemyController_StopChase__FP4MobyUi(ControllerMoby *controller, u32 slot);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(MidgeMoby *moby);

static __inline__ int IsAttacking(ControllerMoby *controller, u32 slot)
{
    return controller->data->slots[slot].flags & 1;
}

static __inline__ void ReleaseSlot(ControllerMoby *controller, u32 slot)
{
    ControllerData *data = controller->data;
    AttackSlot *entry = &data->slots[slot];

    if (entry->flags & 1) {
        data->numActive--;
    }
    memset(entry, 0, sizeof(AttackSlot));
}

/* Leaves the enemy controller; 0xFF stands for no slot. */
static __inline__ void LeaveController(ControllerMoby *controller, u32 slot)
{
    if (slot != 0xFF) {
        if (IsAttacking(controller, slot)) {
            EnemyController_StopChase__FP4MobyUi(controller, slot);
        }
        ReleaseSlot(controller, slot);
    }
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

static __inline__ void DestroyEffects(EffectList *list, MidgeMoby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

void StaticMidge_Term__FP4Moby(MidgeMoby *moby)
{
    MidgeData *data = moby->data;
    MidgeParams *params = moby->params;

    if (data->solid != 0) {
        UnlinkNode(&data->link);
    }
    LeaveController(params->controller, data->slot);
    DestroyEffects(&data->effects, moby);
    if (moby->flags & 8) {
        LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(moby);
    }
}
