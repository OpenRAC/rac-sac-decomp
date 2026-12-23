/* StaticMidge_Destroy__FP4Moby -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the midge up. One that cannot respawn is hidden and destroyed; any other
 * gives back its attack slot, loses its status effects and starts respawning.
 * Adapted from rac-sac-decomp src/levels/shared/ArenaTyranoid_Term__FP4Moby.c.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct SoundHandle {
    u32 word_00;                            /* 0x00 */
    u32 word_04;                            /* 0x04 */
} SoundHandle;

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

typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

typedef struct MidgeParams {
    char pad_00[0x38];
    ControllerMoby *controller;             /* 0x38 */
    char pad_3C[0x18];
    float respawnTime;                      /* 0x54 */
    int canRespawn;                         /* 0x58 */
} MidgeParams;

typedef struct MidgeState {
    char pad_000[0x53];
    u8 slot;                                /* 0x053 */
    char pad_054[4];
    StateMachine machine;                   /* 0x058 */
    char pad_06C[0x2D0];
    State respawn;                          /* 0x33C */
    char pad_348[0xAC];
    EffectList effects;                     /* 0x3F4 */
} MidgeState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    MidgeParams *params;                    /* 0x54 */
    MidgeState *state;                      /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
} Moby;

extern SoundHandle D_L19_003BF3B0;
extern void *memset(void *dst, int value, u32 size);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int follow, float distance, unsigned char priority, int loop);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void EnemyController_StopChase__FP4MobyUi(ControllerMoby *controller, u32 slot);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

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

void StaticMidge_Destroy__FP4Moby(Moby *self)
{
    MidgeParams *params = self->params;
    MidgeState *state = self->state;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(22, &self->pos);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BF3B0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    if (params->canRespawn == 0 || params->respawnTime <= 0.0f) {
        self->flags |= 8;
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    if (IsAttacking(params->controller, state->slot)) {
        EnemyController_StopChase__FP4MobyUi(params->controller, state->slot);
    }
    ReleaseSlot(params->controller, state->slot);
    self->flags &= ~8;
    DestroyEffects(&state->effects, self);
    SetActiveState__12StateMachineP5State(&state->machine, &state->respawn);
}
