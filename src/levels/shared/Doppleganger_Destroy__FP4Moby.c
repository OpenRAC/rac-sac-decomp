/* Doppleganger_Destroy__FP4Moby -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the doppleganger: shows the infiltration help, plays the burst effect
 * and either removes the moby or gives back its attack slot, ends its status
 * effects and enters the state that waits for the next appearance.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaLizardThug_Term__FP4Moby.c.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SoundHandle {
    int id;
} SoundHandle;

struct Moby;

typedef struct EffectVTable {
    char pad_00[0x10];
    short destroyDelta;                     /* 0x10 */
    short destroyIndex;
    void (*destroy)(void *self, struct Moby *moby);
    char pad_18[8];
    short detachDelta;                      /* 0x20 */
    short detachIndex;
    int (*detach)(void *self, struct Moby *moby);
} EffectVTable;

typedef struct Effect {
    struct Effect *next;                    /* 0x00 */
    struct Effect *prev;                    /* 0x04 */
    const EffectVTable *vtbl;               /* 0x08 */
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
    char pad_00[0x10];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
} StateMachine;

typedef struct DopplegangerParams {
    char pad_00[0x34];
    ControllerMoby *controller;             /* 0x34 */
    char pad_38[0x14];
    int removeOnDestroy;                    /* 0x4C */
} DopplegangerParams;

typedef struct DopplegangerState {
    char pad_00[0x3C];
    u8 slot;                                /* 0x3C */
    char pad_3D[3];
    EffectList effects;                     /* 0x40 */
    char pad_44[0x98];
    StateMachine machine;                   /* 0xDC */
    char pad_EC[0x134];
    State stateMode0;                       /* 0x220 */
    State stateOther;                       /* 0x230 */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    u8 mode;                                /* 0x45 */
    char pad_46[0xE];
    DopplegangerParams *params;             /* 0x54 */
    DopplegangerState *state;               /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
} Moby;

extern const char D_L19_002B55F8[];
extern SoundHandle D_L19_003BB500;

extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume,
                                                                 float pitch, int b, float distance,
                                                                 unsigned char c, int d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void EnemyController_StopRanged__FP4MobyUi(ControllerMoby *controller, u32 slot);
extern void *memset(void *dst, int value, u32 size);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

/* Shows a help text with the usual settings. */
#define SHOW_HELP(text)                                                       \
    do {                                                                      \
        HUDHELP_showHelp__FPCciUibT3((text), -0x169, 0xFFFFFFFF, 0, 0);       \
    } while (0)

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

static __inline__ void DestroyEffects(EffectList *list, Moby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        effect->vtbl->detach((char *)effect + effect->vtbl->detachDelta, moby);
        effect->vtbl->destroy((char *)effect + effect->vtbl->destroyDelta, moby);
    }
}

void Doppleganger_Destroy__FP4Moby(Moby *moby)
{
    DopplegangerParams *params = moby->params;
    DopplegangerState *state = moby->state;

    SHOW_HELP(D_L19_002B55F8);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &moby->pos);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L19_003BB500, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    if (params->removeOnDestroy == 0) {
        moby->flags |= 8;
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    } else {
        if (IsAttacking(params->controller, state->slot)) {
            EnemyController_StopRanged__FP4MobyUi(params->controller, state->slot);
        }
        ReleaseSlot(params->controller, state->slot);
        moby->flags &= ~8;
        DestroyEffects(&state->effects, moby);
        if (moby->mode == 0) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->stateMode0);
        } else {
            SetActiveState__12StateMachineP5State(&state->machine, &state->stateOther);
        }
    }
}
