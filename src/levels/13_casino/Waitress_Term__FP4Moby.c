/* Waitress_Term__FP4Moby -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a waitress: gives back her attack slot, takes her out of the world grid,
 * destroys her status effects and stops her state machine.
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

typedef struct StateMachine {
    void *first;                            /* 0x00 */
} StateMachine;

typedef struct Params {
    char pad_00[0x34];
    ControllerMoby *controller;             /* 0x34 */
} Params;

typedef struct State {
    char pad_00[8];
    GridLink link;                          /* 0x08 */
    char pad_20[3];
    u8 slot;                                /* 0x23 */
    char pad_24[0x54];
    StateMachine machine;                   /* 0x78 */
    char pad_7C[0xA4];
    EffectList effects;                     /* 0x120 */
} State;

typedef struct Moby {
    char pad_00[0x54];
    struct Params *params;                  /* 0x54 */
    struct State *state;                    /* 0x58 */
} Moby;

extern void *memset(void *dst, int value, u32 size);
extern void Terminate__12StateMachine(StateMachine *self);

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

static __inline__ void DestroyEffects(EffectList *list, Moby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

void Waitress_Term__FP4Moby(Moby *self)
{
    State *state = self->state;
    Params *params = self->params;

    ReleaseSlot(params->controller, state->slot);
    UnlinkNode(&state->link);
    DestroyEffects(&state->effects, self);
    Terminate__12StateMachine(&state->machine);
}
