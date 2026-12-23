/* ArenaLizardThug_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 1052 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies damage to an arena lizard thug: flashes it, takes the health off
 * and starts the death, launch or flinch reaction that the hit calls for.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int statsId;       /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char team;         /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x0F];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    char pad_5C[0x08];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct State {
    int field_00;
} State;

typedef struct StateMachine {
    int field_00;
    State *current;             /* 0x04 */
} StateMachine;

typedef struct ArenaGetHit {
    State base;                 /* 0x00 */
    char pad_04[0x14];
} ArenaGetHit;

typedef struct LizardThugState {
    float health;               /* 0x000 */
    char pad_004[0xA4];
    StateMachine machine;       /* 0x0A8 */
    char pad_0B0[0xAC];
    char taunt[0x154];          /* 0x15C */
    ArenaGetHit death;          /* 0x2B0 */
    char pad_2C8[0x14];
    ArenaGetHit launch;         /* 0x2DC */
    ArenaGetHit flinch;         /* 0x2F4 */
} LizardThugState;

extern char G_MobyFlash_DefaultParams[];
extern int G_levelId;
extern char D_L03_002D49E0[];
extern float D_L03_002D49E8[4];
extern float D_L03_002D49F8[4];
extern float D_L03_002D4A08[4];
extern float D_L03_002D4A18[4];
extern float D_L03_002D4A28[4];
extern float D_L03_002D4A38[4];

extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(Moby *moby, unsigned int color, const void *params, int flag);
extern int Arena4_DoEnemyDeathsFailChallenge__Fv(void);
extern void ResetTimer__16LizardThug_Taunt(void *self);
extern int HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    StateMachine *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
    ArenaGetHit *self, void *navigate, float time, float speed, float height,
    const VEC4 *pos, const VEC4 *dir, int type, Moby *source, const void *anims);
extern int CanActivate__11ArenaGetHit(ArenaGetHit *self);
extern void MarkFrameAsHit__11ArenaGetHit(ArenaGetHit *self);
extern void Arena4_EnemyFlingSudz__FP4Moby(Moby *moby);
extern void Arena4_EnemyFlingTowel__FP4Moby(Moby *moby);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int id, unsigned int level, int replay);

static __inline__ int IsActive(StateMachine *machine, State *state)
{
    return machine->current == state;
}

static __inline__ unsigned char IsHeavy(int strength)
{
    return strength >= 3;
}

/* A C++ bool result. */
typedef struct Flag { unsigned char value; } Flag;

static __inline__ Flag CanFlinch(LizardThugState *state, int strength)
{
    Flag can;

    can.value = 0;
    if (IsHeavy(strength)) {
        can.value = CanActivate__11ArenaGetHit(&state->flinch) != 0;
    }
    return can;
}

static __inline__ Flag CanLaunch(Moby *self, LizardThugState *state, int strength)
{
    Flag can;

    can.value = 0;
    if (strength != 0 && !(self->flags & 0x1000000)) {
        can.value = CanActivate__11ArenaGetHit(&state->launch) != 0;
    }
    return can;
}

static __inline__ int WasHandled(int result)
{
    return result != -1;
}

int ArenaLizardThug_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    void *navigate = self->params;
    LizardThugState *state = self->state;
    int result;
    float health;
    unsigned int statsId;
    unsigned char canFlinch;
    unsigned char canLaunch;

    MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(self, 0xFF0000FF, G_MobyFlash_DefaultParams, 0);
    if (G_levelId == 0x15 && source != 0 && Arena4_DoEnemyDeathsFailChallenge__Fv()) {
        if (source->type->team == 1 || source->type->team == 9) {
            return -1;
        }
    }
    ResetTimer__16LizardThug_Taunt(state->taunt);
    result = HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        &state->machine, damage, type, strength, pos, dir, source);
    if (WasHandled(result)) {
        return result;
    }
    state->health -= damage;
    if (!IsActive(&state->machine, &state->death.base)) {
        if (state->health <= 0.0f) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->death.base);
            if (type == 0xA) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            } else if (type == 0x12) {
                StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                    &state->death, navigate, 10.0f, D_L03_002D4A28[strength], D_L03_002D4A38[strength],
                    pos, dir, type, source, D_L03_002D49E0);
            } else {
                StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                    &state->death, navigate, 10.0f, D_L03_002D49E8[strength], D_L03_002D49F8[strength],
                    pos, dir, type, source, D_L03_002D49E0);
            }
            return 3;
        }
        canFlinch = CanFlinch(state, strength).value;
        if (canFlinch) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->flinch.base);
            MarkFrameAsHit__11ArenaGetHit(&state->launch);
        } else {
            canLaunch = CanLaunch(self, state, strength).value;
            if (canLaunch) {
                SetActiveState__12StateMachineP5State(&state->machine, &state->launch.base);
                MarkFrameAsHit__11ArenaGetHit(&state->flinch);
                if (type == 0x12) {
                    StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                        &state->launch, navigate, 10.0f, D_L03_002D4A28[strength], D_L03_002D4A38[strength],
                        pos, dir, type, source, 0);
                } else {
                    StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                        &state->launch, navigate, 10.0f, D_L03_002D4A08[strength], D_L03_002D4A18[strength],
                        pos, dir, type, source, 0);
                }
            }
        }
    }
    if (G_levelId == 0x15 && damage != 0.0f) {
        Arena4_EnemyFlingSudz__FP4Moby(self);
        health = state->health;
        statsId = self->type->forms[self->form].statsId;
        if (health < ENEMYSTATS_GetHealth__FUiUib(statsId, G_levelId, GLOBALVARS_IsInReplayMode__Fv()) * 0.6667f) {
            Arena4_EnemyFlingTowel__FP4Moby(self);
        }
    }
    return 2;
}
