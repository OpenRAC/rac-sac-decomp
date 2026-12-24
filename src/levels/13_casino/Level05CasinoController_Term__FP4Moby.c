/* Level05CasinoController_Term__FP4Moby -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the casino controller: takes it out of the world grid, gives back its
 * attack slot, destroys its remaining status effects and ends its state machine.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaAmoeboid_Term__FP4Moby.c.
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

typedef struct StateMachine {
    char pad_00[0xB0];
} StateMachine;

typedef struct CasinoData {
    char pad_00[0x18];
    GridLink link;                          /* 0x18 */
    char pad_30[3];
    u8 slot;                                /* 0x33 */
    char pad_34[0x3C];
    StateMachine machine;                   /* 0x70 */
    EffectList effects;                     /* 0x120 */
} CasinoData;

typedef struct CasinoParams {
    char pad_00[0x34];
    ControllerMoby *controller;             /* 0x34 */
} CasinoParams;

typedef struct CasinoMoby {
    char pad_00[0x54];
    CasinoParams *params;                   /* 0x54 */
    CasinoData *data;                       /* 0x58 */
} CasinoMoby;

extern void *memset(void *dst, int value, u32 size);
extern void Terminate__12StateMachine(StateMachine *machine);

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

static __inline__ void DestroyEffects(EffectList *list, CasinoMoby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

static __inline__ void TermMachine(StateMachine *machine, EffectList *effects, CasinoMoby *moby)
{
    DestroyEffects(effects, moby);
    Terminate__12StateMachine(machine);
}

void Level05CasinoController_Term__FP4Moby(CasinoMoby *moby)
{
    CasinoData *data = moby->data;
    CasinoParams *params = moby->params;

    UnlinkNode(&data->link);
    ReleaseSlot(params->controller, data->slot);
    TermMachine(&data->machine, &data->effects, moby);
}
