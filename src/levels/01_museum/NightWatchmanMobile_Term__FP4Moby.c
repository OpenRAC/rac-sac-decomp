/* NightWatchmanMobile_Term__FP4Moby -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a night watchman: takes it out of the world grid, frees its attack slot,
 * blows it up and destroys its flashlight and remaining effects.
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

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct Flashlight Flashlight;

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

typedef struct WatchmanParams {
    char pad_00[0x38];
    ControllerMoby *controller;             /* 0x38 */
} WatchmanParams;

typedef struct WatchmanState {
    char pad_00[0x2C];
    u16 gridEntry;                          /* 0x02C */
    char pad_2E[1];
    u8 gridIndex;                           /* 0x02F */
    char pad_30[0x38];
    Flashlight *flashlight;                 /* 0x068 */
    char pad_6C[0x1D];
    u8 hasFlashlight;                       /* 0x089 */
    char pad_8A[6];
    EffectList effects;                     /* 0x090 */
    char pad_94[0x254];
    u8 slot;                                /* 0x2E8 */
} WatchmanState;

typedef struct Moby {
    char pad_00[0x54];
    WatchmanParams *params;                 /* 0x54 */
    WatchmanState *state;                   /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern void *memset(void *dst, int value, u32 size);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int entry);
extern void NightWatchmanShared_Explode__FP4Moby(Moby *moby);
extern void Flashlight_Destroy__FP10Flashlight(Flashlight *flashlight);

/* Takes a moby out of its world grid; 0xFFFF stands for no entry. */
static __inline__ void RemoveFromGrid(WorldGrid *grid, u16 *entry)
{
    if (*entry != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *entry);
        *entry = 0xFFFF;
    }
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

void NightWatchmanMobile_Term__FP4Moby(Moby *moby)
{
    WatchmanState *state;
    WatchmanParams *params;

    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(moby);
    state = moby->state;
    params = moby->params;
    RemoveFromGrid(&G_dynaGrid[state->gridIndex], &state->gridEntry);
    ReleaseSlot(params->controller, state->slot);
    NightWatchmanShared_Explode__FP4Moby(moby);
    if (state->hasFlashlight && state->flashlight != 0) {
        Flashlight_Destroy__FP10Flashlight(state->flashlight);
    }
    DestroyEffects(&state->effects, moby);
}
