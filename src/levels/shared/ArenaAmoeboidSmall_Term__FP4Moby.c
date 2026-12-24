/* ArenaAmoeboidSmall_Term__FP4Moby -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends an arena enemy: gives back its attack slot in the enemy controller, takes
 * it out of the world grid and destroys its remaining status effects.
 *
 * As in the retail code, the slot number is compared with 0xFF twice and the
 * slot's active flag is tested twice.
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
    u16 flags;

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

typedef struct EnemyData {
    char pad_00[8];
    GridLink link;                          /* 0x08 */
    ControllerMoby *controller;             /* 0x20 */
    char pad_24[0x1C];
    u32 slot;                               /* 0x40 */
    char pad_44[3];
    u8 solid;                               /* 0x47 */
    char pad_48[0x23C];
    EffectList effects;                     /* 0x284 */
} EnemyData;

typedef struct EnemyMoby {
    char pad_00[0x58];
    EnemyData *data;                        /* 0x58 */
} EnemyMoby;

extern void *memset(void *dst, int value, u32 size);
extern void EnemyController_StopChase__FP4MobyUi(ControllerMoby *controller, u32 slot);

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

static __inline__ void DestroyEffects(EffectList *list, EnemyMoby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

void ArenaAmoeboidSmall_Term__FP4Moby(EnemyMoby *moby)
{
    EnemyData *data = moby->data;

    if (data->controller != 0 && data->slot != 0xFF) {
        if (IsAttacking(data->controller, data->slot)) {
            EnemyController_StopChase__FP4MobyUi(data->controller, data->slot);
        }
        ReleaseSlot(data->controller, data->slot);
    }
    if (data->solid != 0) {
        UnlinkNode(&data->link);
        data->solid = 0;
    }
    DestroyEffects(&data->effects, moby);
}
