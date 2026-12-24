/* BoltThief_Destroy__FP4MobybT1 -- 512 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a bolt thief out of the game: gives back its attack slot, spills its
 * bolts, ends its status effects, removes it from the world grid and, unless it
 * is to be kept, destroys the moby.
 *
 * The retail code tests the slot for 0xFF twice and has the grid removal in both
 * branches at the end; both are kept.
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

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int hash;                      /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
} MobyType;

typedef struct ThiefParams {
    char pad_00[0x34];
    ControllerMoby *controller;             /* 0x34 */
} ThiefParams;

typedef struct ThiefState {
    char pad_00[8];
    GridLink link;                          /* 0x08 */
    char pad_20[0x1C];
    u8 slot;                                /* 0x3C */
    char pad_3D[3];
    EffectList effects;                     /* 0x40 */
    char pad_44[0x7C];
    u32 bolts;                              /* 0xC0 */
} ThiefState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    u8 form;                                /* 0x44 */
    char pad_45[0xF];
    ThiefParams *params;                    /* 0x54 */
    ThiefState *state;                      /* 0x58 */
    char pad_5C[8];
    u32 flags;                              /* 0x64 */
} Moby;

extern void *memset(void *dst, int value, u32 size);
extern void EnemyController_StopRanged__FP4MobyUi(ControllerMoby *controller, u32 slot);
extern void BoltController_SpewBolts__FP4Moby(Moby *moby);
extern void BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(const Moby *matrix, u32 count);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ int TestBit(int flags, int bit)
{
    return (flags >> bit) & 1;
}

static __inline__ int IsAttacking(ControllerMoby *controller, u32 slot)
{
    return TestBit(controller->data->slots[slot].flags, 5);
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

static __inline__ void DestroyEffects(EffectList *list, Moby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

void BoltThief_Destroy__FP4MobybT1(Moby *moby, int keepMoby, int immediate)
{
    ThiefState *state = moby->state;
    ThiefParams *params = moby->params;

    if (state->slot != 0xFF) {
        if (IsAttacking(params->controller, state->slot)) {
            EnemyController_StopRanged__FP4MobyUi(params->controller, state->slot);
        }
        ReleaseSlot(params->controller, state->slot);
        state->slot = 0xFF;
    }
    if (moby->type->forms[moby->form].hash == 0x0CAD4AF1) {
        moby->flags |= 0x20000;
        BoltController_SpewBolts__FP4Moby(moby);
        BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(moby, state->bolts);
    }
    DestroyEffects(&state->effects, moby);
    if (keepMoby) {
        UnlinkNode(&state->link);
    } else {
        UnlinkNode(&state->link);
        moby->flags |= 8;
        MOBY_DestroyMoby__FP4MobybN21(moby, immediate, immediate, 1);
    }
}
