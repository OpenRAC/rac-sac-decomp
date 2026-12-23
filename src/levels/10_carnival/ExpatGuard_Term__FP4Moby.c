/* ExpatGuard_Term__FP4Moby -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a guard: takes it out of the world grid, gives back its attack slot,
 * destroys its status effects and reports the death to the Kingpin.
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

typedef struct GuardParams {
    char pad_00[0x40];
    ControllerMoby *controller;             /* 0x40 */
} GuardParams;

typedef struct GuardData {
    char pad_00[8];
    GridLink link;                          /* 0x008 */
    char pad_20[4];
    struct Moby *kingpin;                   /* 0x024 */
    char pad_28[0x7A];
    u8 slot;                                /* 0x0A2 */
    char pad_A3[0x1C9];
    EffectList effects;                     /* 0x26C */
} GuardData;

typedef struct Moby {
    char pad_00[0x45];
    u8 mode;                                /* 0x45 */
    char pad_46[0xE];
    GuardParams *params;                    /* 0x54 */
    GuardData *state;                       /* 0x58 */
} Moby;

extern void *memset(void *dst, int value, u32 size);
extern void EnemyController_StopChase__FP4MobyUi(ControllerMoby *controller, u32 slot);
extern void Kingpin_GuardReportsDeath__FP4MobyT0(Moby *kingpin, Moby *guard);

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

static __inline__ void UnlinkNode(GridLink *link)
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

void ExpatGuard_Term__FP4Moby(Moby *moby)
{
    GuardData *data = moby->state;
    GuardParams *params = moby->params;
    ControllerMoby *controller;

    UnlinkNode(&data->link);
    controller = params->controller;
    if (data->slot != 0xFF) {
        if (IsAttacking(controller, data->slot)) {
            EnemyController_StopChase__FP4MobyUi(controller, data->slot);
        }
        ReleaseSlot(controller, data->slot);
    }
    moby->mode = 5;
    DestroyEffects(&data->effects, moby);
    if (data->kingpin != 0) {
        Kingpin_GuardReportsDeath__FP4MobyT0(data->kingpin, moby);
    }
}
