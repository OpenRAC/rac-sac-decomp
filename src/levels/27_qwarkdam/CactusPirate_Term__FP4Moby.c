/* CactusPirate_Term__FP4Moby -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a pirate: stops its states, destroys its status effects, takes it out of the
 * world grid and gives back its attack slot in the enemy controller.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaTyranoid_Term__FP4Moby.c.
 */

typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct Effect {
    struct Effect *next;                /* 0x00 */
    struct Effect *prev;                /* 0x04 */
    const VMethod *vtbl;                /* 0x08 */
} Effect;

typedef struct EffectList {
    Effect *head;                       /* 0x00 */
} EffectList;

typedef struct GridLink {
    struct GridLink *next;              /* 0x00 */
    char pad_04[0x10];
    struct GridLink **prev;             /* 0x14 */
} GridLink;

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    unsigned short flags;               /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];               /* 0x000 */
    char pad_180[0x14];
    unsigned char numActive;            /* 0x194 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;               /* 0x58 */
} ControllerMoby;

typedef struct StateMachine {
    char pad_00[0xE8];
} StateMachine;

typedef struct PirateData {
    char pad_00[8];
    GridLink link;                      /* 0x008 */
    char pad_20[4];
    StateMachine machine;               /* 0x024 */
    unsigned int slot;                  /* 0x10C */
    char pad_110[0x10];
    EffectList effects;                 /* 0x120 */
} PirateData;

typedef struct PirateParams {
    char pad_00[0x34];
    ControllerMoby *controller;         /* 0x34 */
} PirateParams;

typedef struct Moby {
    char pad_00[0x54];
    PirateParams *params;               /* 0x54 */
    PirateData *data;                   /* 0x58 */
} Moby;

extern void *memset(void *dst, int value, unsigned int size);
extern void Terminate__12StateMachine(StateMachine *machine);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

/* Frees an attack slot; 0xFF stands for no slot. */
static __inline__ void ReleaseSlot(const PirateParams *params, unsigned int slot)
{
    if (slot != 0xFF) {
        ControllerData *data = params->controller->data;
        AttackSlot *entry = &data->slots[slot];

        if (entry->flags & 1) {
            data->numActive--;
        }
        memset(entry, 0, sizeof(AttackSlot));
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

static __inline__ void DestroyEffects(EffectList *list, Moby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

void CactusPirate_Term__FP4Moby(Moby *self)
{
    PirateData *data = self->data;
    PirateParams *params = self->params;

    Terminate__12StateMachine(&data->machine);
    DestroyEffects(&data->effects, self);
    UnlinkNode(&data->link);
    ReleaseSlot(params, data->slot);
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
}
