/* Wrench_SetWrenchPower__F12WRENCHPOWERS -- 836 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects one of the wrench powers the player owns and saves the choice. Every
 * active wrench drops its old effects, gets the effect of the new power, and the
 * matching help text is shown.
 * The effect list is set to empty once more after its last effect is gone, as in the retail.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;
typedef struct EffectCallback EffectCallback;
typedef struct MobyFlameConfig MobyFlameConfig;
typedef struct MobyFlameEffect MobyFlameEffect;
typedef struct MobyBoneGlowConfig MobyBoneGlowConfig;
typedef struct MobyShockedConfig MobyShockedConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct DamageInfo {
    int unk_00;                     /* 0x00 */
    float damage;                   /* 0x04 */
    int unk_08;                     /* 0x08 */
    int strength;                   /* 0x0C */
} DamageInfo;

typedef struct EffectCallbackVtbl {
    char pad_00[0x10];
    short removeDelta;              /* 0x10 */
    short removeIndex;
    void (*remove)(void *self, Moby *moby); /* 0x14 */
    char pad_18[8];
    short endDelta;                 /* 0x20 */
    short endIndex;
    int (*end)(void *self, Moby *moby);     /* 0x24 */
} EffectCallbackVtbl;

struct EffectCallback {
    char pad_00[8];
    EffectCallbackVtbl *vtbl;       /* 0x08 */
};

typedef struct EffectCallbackManager {
    EffectCallback *head;           /* 0x00 */
} EffectCallbackManager;

typedef struct WrenchState {
    char pad_000[0x108];
    int powerSound;                 /* 0x108 */
    EffectCallbackManager effects;  /* 0x10C */
} WrenchState;

struct Moby {
    char pad_00[0x58];
    WrenchState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
};                                  /* 0x80 bytes */

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int count;                      /* 0x3C */
} MobyType;

typedef struct WrenchPower {
    int value;                      /* 0x00 */
} WrenchPower;

extern WrenchPower g_wrench_wrenchPower;
extern MobyType *g_WrenchType;
extern int G_invalidSoundHandle;
extern DamageInfo g_weaponstats_damageInfo[];
extern const MobyFlameConfig D_L03_002D89F8;
extern const MobyShockedConfig D_L03_002D8A10;
extern const MobyBoneGlowConfig D_L03_002D8A30;
extern MobyFlameEffect D_L03_00296848;
extern MobyFlameEffect D_L03_00296930;
extern SOUND_ASSET_HANDLE D_L03_003DAE08[2];

extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
    Moby *moby, const MobyFlameConfig *config, float damage, unsigned int delay, PLAYER *player,
    int strength, int flag, const MobyFlameEffect *effect, const VEC3 *offset);
extern void MobyBoneGlow_Spawn__FP4MobyPC18MobyBoneGlowConfig(Moby *moby, const MobyBoneGlowConfig *config);
extern void MobyShocked_SpawnNoSparks__FP4MobyPC17MobyShockedConfigb(Moby *moby, const MobyShockedConfig *config, int flag);

static __inline__ void EndEffects(EffectCallbackManager *self, Moby *moby)
{
    while (self->head != 0) {
        EffectCallback *effect = self->head;

        effect->vtbl->end((char *)effect + effect->vtbl->endDelta, moby);
        effect->vtbl->remove((char *)effect + effect->vtbl->removeDelta, moby);
    }
}

/* A C++ bool result. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsLocked(int power)
{
    unsigned int gadget = power + 0x1B;
    Bool locked;

    locked.value = power != 0 && !GADGET_PlayerHasGadget__FUi(gadget);
    return locked;
}

void Wrench_SetWrenchPower__F12WRENCHPOWERS(int power)
{
    Moby *moby;
    Moby *next;

    if (IsLocked(power).value)
        return;
    g_wrench_wrenchPower.value = power;
    GLOBAL_SetFlag__FUiUcUc(0xCC, g_wrench_wrenchPower.value, 0xFF);

    for (moby = g_WrenchType->mobys; moby != g_WrenchType->mobys + g_WrenchType->count; moby = next) {
        next = moby + 1;
        if (moby->flags & 1) {
            WrenchState *state = moby->state;
            unsigned int owned;

            if (state->powerSound != G_invalidSoundHandle)
                MOBY_StopSound__FUi(state->powerSound);
            state->powerSound = G_invalidSoundHandle;
            EndEffects(&state->effects, moby);
            state->effects.head = 0;

            switch (g_wrench_wrenchPower.value) {
            case 1:
                MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
                    moby, &D_L03_002D89F8, g_weaponstats_damageInfo[0].damage, 0, 0,
                    g_weaponstats_damageInfo[0].strength, 1, &D_L03_00296848, 0);
                HUDHELP_showHelp__FPCciUibT3(0, -0xCB, 0xFFFFFFFF, 1, 0);
                break;
            case 2:
                MobyBoneGlow_Spawn__FP4MobyPC18MobyBoneGlowConfig(moby, &D_L03_002D8A30);
                HUDHELP_showHelp__FPCciUibT3(0, -0xCD, 0xFFFFFFFF, 1, 0);
                break;
            case 3:
                MobyShocked_SpawnNoSparks__FP4MobyPC17MobyShockedConfigb(moby, &D_L03_002D8A10, 1);
                state->powerSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L03_003DAE08[1], 1.0f, 1.0f, 1, 1.0f, 0, 0);
                HUDHELP_showHelp__FPCciUibT3(0, -0xCC, 0xFFFFFFFF, 1, 0);
                break;
            case 4:
                MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
                    moby, &D_L03_002D89F8, g_weaponstats_damageInfo[0].damage, 0, 0,
                    g_weaponstats_damageInfo[0].strength, 1, &D_L03_00296930, 0);
                HUDHELP_showHelp__FPCciUibT3(0, -0xCE, 0xFFFFFFFF, 1, 0);
                break;
            }

            owned = 0;
            if (GADGET_PlayerHasGadget__FUi(0x1C))
                owned++;
            if (GADGET_PlayerHasGadget__FUi(0x1D))
                owned++;
            if (GADGET_PlayerHasGadget__FUi(0x1E))
                owned++;
            if (GADGET_PlayerHasGadget__FUi(0x1F))
                owned++;
            if (!HUDHELP_IsHelpShowing__Fv() && owned >= 2)
                HUDHELP_showHelp__FPCciUibT3(0, -0xE3, 0xFFFFFFFF, 1, 0);
        }
    }
}
