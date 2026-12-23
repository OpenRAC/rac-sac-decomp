/* Klunk_Term__FP4Moby -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends Klunk: takes him out of the world grid, gives back his attack slot in the fight
 * controller and destroys his remaining status effects.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaTyranoid_Term__FP4Moby.c.
 */

typedef unsigned int u32;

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

/* One attack slot of the controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    unsigned short flags;                   /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];                   /* 0x000 */
    char pad_180[0x14];
    unsigned char numActive;                /* 0x194 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;                   /* 0x58 */
} ControllerMoby;

typedef struct KlunkParams {
    char pad_00[0x34];
    ControllerMoby *controller;             /* 0x34 */
} KlunkParams;

typedef struct KlunkState {
    char pad_00[0x84];
    u32 slot;                               /* 0x84 */
    GridLink link;                          /* 0x88 */
    EffectList effects;                     /* 0xA0 */
} KlunkState;

typedef struct Moby {
    char pad_00[0x54];
    KlunkParams *params;                    /* 0x54 */
    KlunkState *state;                      /* 0x58 */
} Moby;

extern void *memset(void *dst, int value, u32 size);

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

void Klunk_Term__FP4Moby(Moby *self)
{
    KlunkState *state = self->state;
    KlunkParams *params = self->params;

    UnlinkNode(&state->link);
    ReleaseSlot(params->controller, state->slot);
    DestroyEffects(&state->effects, self);
}
