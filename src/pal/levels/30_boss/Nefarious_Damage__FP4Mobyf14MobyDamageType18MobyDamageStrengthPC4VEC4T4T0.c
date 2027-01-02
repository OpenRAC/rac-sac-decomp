/* Nefarious_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 352 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Damages Nefarious once his suit is active and not yet defeated: plays the hit sound at most every
 * twelve frames, reports the damage with the full and the present health to the
 * fight controller, then takes the damage off the health. When no health is left he
 * is flagged as defeated, the defeat animation starts, the waiting state becomes
 * the active one and the health is set to zero. Returns 1 when the damage is
 * ignored, 2 after a hit and 3 after the last hit.
 */

typedef struct VEC4 VEC4;
typedef struct Moby Moby;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

typedef struct State {
    char pad_00[0x18];
} State;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct NefariousState {
    float health;                   /* 0x00 */
    char pad_04[0x1C];
    State wait;                     /* 0x20 */
    StateMachine states;            /* 0x38 */
    char pad_4C[0xC];
    int anim;                       /* 0x58: the animation that plays */
    char pad_5C[0x24];
    unsigned char active;           /* 0x80: the suit is active */
    char pad_81[0xF];
    int hitSoundTimer;              /* 0x90: frames before the next hit sound */
} NefariousState;

typedef struct NefariousParams {
    char pad_00[0x38];
    Moby *controller;               /* 0x38 */
} NefariousParams;

struct Moby {
    char pad_00[0x54];
    NefariousParams *params;        /* 0x54 */
    NefariousState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

extern int G_levelId;
extern const SOUND_ASSET_HANDLE g_nfSoundHandle[];
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int type, unsigned int level, int replay);
extern void FinalBossFightController_KlunkTakeDamage__FP4Mobyfff(Moby *self, float damage, float maxHealth, float limit);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *asset, float volume, float pitch, int a, float b, unsigned char number, int flag);

static __inline__ float GetMaxHealth(void)
{
    return ENEMYSTATS_GetHealth__FUiUib(0x985C7186, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int AtMost(float value, float limit)
{
    int result;

    do {
        result = value <= limit;
    } while (0);
    return result;
}

/* Takes the damage off the health; tells whether nothing is left. */
static __inline__ int LoseHealth(float *health, float damage)
{
    *health -= damage;
    return AtMost(*health, 0.0f);
}

static __inline__ void BlendAnim(Moby *self, int anim)
{
    self->state->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, anim, 0.125f, 0, 1, 0.0f);
}

int Nefarious_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    NefariousState *state = self->state;
    NefariousParams *params;
    unsigned char defeated;

    if (!state->active || self->flags & 8)
        return 1;
    if (state->hitSoundTimer <= 0) {
        state->hitSoundTimer = 12;
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, g_nfSoundHandle, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    params = self->params;
    FinalBossFightController_KlunkTakeDamage__FP4Mobyfff(params->controller, damage, GetMaxHealth(), state->health);
    defeated = LoseHealth(&state->health, damage);
    if (defeated) {
        self->flags |= 8;
        BlendAnim(self, 4);
        SetActiveState__12StateMachineP5State(&state->states, &state->wait);
        state->health = 0.0f;
        return 3;
    }
    return 2;
}
