/* QWARK_Activate__FP6PLAYER -- 336 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Puts Qwark in play: resets his states, sets the camera and enemy targeting up
 * for him and, on level 11, loads the skin his current gadget calls for. The
 * European release asks the skin module which skin is loaded; the USA release
 * reads it from the shared globals.
 */

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct Moby {
    char pad_00[0x64];
    int flags;                      /* 0x64 */
} Moby;

typedef struct GadgetState {
    char pad_00[0x44];
    int current;                    /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x40];
    int enemyTarget;                /* 0x2A4 */
    char pad_2A8[0xA4];
    int unk_34C;                    /* 0x34C */
    char pad_350[0x220];
    int unk_570;                    /* 0x570 */
    GadgetState *gadgets;           /* 0x574 */
    char pad_578[0x540];
    StateMachine states;            /* 0xAB8 */
    State idle;                     /* 0xACC */
} PLAYER;

typedef struct GadgetSlot {
    signed char skin;               /* 0x00 */
    char pad_01[3];
    int unk_04[12];                 /* 0x04 */
} GadgetSlot;

typedef struct GlobalVars {
    char pad_00000[0x19900];
    GadgetSlot slots[1];            /* 0x19900 */
    char pad_19934[8];
    int unk_1993C;                  /* 0x1993C */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *instance;           /* 0x00 */
} GlobalVarsRef;

#define DEFAULT_SKIN 0x12

extern GlobalVarsRef pGV;
typedef struct LevelId {
    int value;                      /* 0x00 */
} LevelId;

extern LevelId G_levelId;

extern void SOUND_SetGlobalFalloffScale__Ff(float scale);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern int ENEMYTARGET_AddTarget__FP4Moby(Moby *moby);
extern int HEROSKIN_GetSkinID__Fv(void);
extern void *HEROSKIN_BeginLoadSinglePlayerSkin__F12SPHeroSkinIdb(int skin, int async);
extern void HEROSKIN_EndLoadSinglePlayerSkin__Fv(void);
extern void HEROSKIN_ResetMobyWithNewSkeleton__FP4Moby(Moby *moby);

/* A skin that was never chosen counts as Qwark's own. */
static __inline__ void ApplyDefaultSkin(int *skin)
{
    if (*skin == 0)
        *skin = DEFAULT_SKIN;
}

void QWARK_Activate__FP6PLAYER(PLAYER *self)
{
    SOUND_SetGlobalFalloffScale__Ff(5.0f);
    SetActiveState__12StateMachineP5State(&self->states, &self->idle);
    self->moby->flags &= ~0x20;

    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(11.0f, 10, 1.0f, 3);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(3.8f, 10, 1.0f, 3);
    CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(1.0f, 10, 1.0f, 3);

    self->enemyTarget = ENEMYTARGET_AddTarget__FP4Moby(self->moby);
    self->unk_570 = 0;

    if (G_levelId.value == 11) {
        int skin = pGV.instance->slots[self->gadgets->current].skin;

        ApplyDefaultSkin(&skin);
        if (HEROSKIN_GetSkinID__Fv() != skin) {
            HEROSKIN_BeginLoadSinglePlayerSkin__F12SPHeroSkinIdb(skin, 1);
            HEROSKIN_EndLoadSinglePlayerSkin__Fv();
            HEROSKIN_ResetMobyWithNewSkeleton__FP4Moby(self->moby);
        }
    }
    pGV.instance->unk_1993C = 0x13;
    self->unk_34C = 0x13;
}
