/* RobotNinja_Term__FP4Moby -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a robot ninja: takes it out of the world grid, gives back its attack slot in
 * the enemy controller and destroys its smoke and its remaining status effects.
 *
 * The retail code tests the attack flag of the slot twice, before stopping the
 * chase and again when the slot is freed.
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

typedef struct PAR_Group {
    char pad_00[0x18];
} PAR_Group;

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

typedef struct NinjaParams {
    char pad_00[0x38];
    ControllerMoby *controller;             /* 0x38 */
} NinjaParams;

typedef struct NinjaContent {
    char pad_000[8];
    GridLink link;                          /* 0x008 */
    char pad_020[0x20C];
    PAR_Group smoke;                        /* 0x22C */
    char pad_244[0x8C];
    u8 slot;                                /* 0x2D0 */
    char pad_2D1[3];
    EffectList effects;                     /* 0x2D4 */
} NinjaContent;

typedef struct Moby {
    char pad_00[0x54];
    NinjaParams *params;                    /* 0x54 */
    NinjaContent *content;                  /* 0x58 */
    char pad_5C[8];
    u32 flags;                              /* 0x64 */
} Moby;

extern void *memset(void *dst, int value, u32 size);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);
extern void EnemyController_StopChase__FP4MobyUi(ControllerMoby *controller, u32 slot);
extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);

static __inline__ int IsAttacking(ControllerMoby *controller, u32 slot)
{
    return controller->data->slots[slot].flags & 1;
}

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

/* Stops the chase that holds a slot, if any, and frees it; 0xFF stands for no slot. */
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

static __inline__ void DestroyEffects(EffectList *list, Moby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

void RobotNinja_Term__FP4Moby(Moby *self)
{
    NinjaParams *params = self->params;
    NinjaContent *content = self->content;

    if (self->flags & 8) {
        LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    }
    UnlinkNode(&content->link);
    LeaveController(params->controller, content->slot);
    PAR_DestroyGroup__FP9PAR_Group(&content->smoke);
    DestroyEffects(&content->effects, self);
}
