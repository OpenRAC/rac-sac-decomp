/* ArenaTyranoid_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 928 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles damage to the arena tyranoid: lets the state machine answer first, then takes
 * the health away and starts the death fall or the flinch. In the wash arena the hit also
 * throws suds, and a towel when the health gets low. Returns how the hit was taken.
 */

typedef struct VEC4 VEC4;

typedef struct Navigate {
    char pad_00[0x34];
    float unk_34;                           /* 0x34 */
} Navigate;

typedef struct MobyFlashParams MobyFlashParams;

typedef struct LaunchAnims {
    int first;
    int second;
} LaunchAnims;

typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    char pad_0C[0xC];
} State;

typedef struct StateMachine {
    int field_00;                           /* 0x00 */
    State *active;                          /* 0x04 */
    char pad_08[0xC];
} StateMachine;

typedef struct TyranoidState {
    float health;                           /* 0x000 */
    char pad_004[0x80];
    StateMachine machine;                   /* 0x084 */
    char pad_098[0x8C];
    State jeer;                             /* 0x124 */
    char pad_13C[0xA4];
    State death;                            /* 0x1E0 */
    State flinch;                           /* 0x1F8 */
} TyranoidState;

typedef struct MobyVariant {
    char pad_00[0x20];
    unsigned int id;                        /* 0x20 */
    char pad_24[0x10];
} MobyVariant;

typedef struct MobyModel {
    char pad_00[4];
    MobyVariant *variants;                  /* 0x04 */
    char pad_08[0x43];
    unsigned char kind;                     /* 0x4B */
} MobyModel;

typedef struct Moby {
    char pad_00[0x40];
    MobyModel *model;                       /* 0x40 */
    unsigned char variant;                  /* 0x44 */
    char pad_45[0xF];
    Navigate *navigate;                     /* 0x54 */
    TyranoidState *state;                   /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct SkillPointData {
    char pad_00[8];
    unsigned char tyranoidKills;            /* 0x08 */
} SkillPointData;

extern int G_levelId;
extern SkillPointData g_skillPointTempData;
extern const MobyFlashParams G_MobyFlash_DefaultParams;
extern const LaunchAnims D_L03_002D61B8[];
extern const float D_L03_002D61C0[];
extern const float D_L03_002D61D0[];
extern const float D_L03_002D61E0[];
extern const float D_L03_002D61F0[];

extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(Moby *moby, unsigned int color,
    const MobyFlashParams *params, int restart);

extern int HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    StateMachine *machine, float damage, int type, int strength,
    const VEC4 *direction, const VEC4 *impact, Moby *source);

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

extern void StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
    State *self, Navigate *navigate, float duration, float speed, float height,
    const VEC4 *direction, const VEC4 *impact, int type, Moby *source, const LaunchAnims *anims);

extern void ResetTimer__13Tyranoid_Jeer(State *self);
extern void ArenaTyranoid_TestFlinch__FP4Moby(Moby *self);
extern int Arena4_DoEnemyDeathsFailChallenge__Fv(void);
extern void Arena4_EnemyFlingSudz__FP4Moby(Moby *self);
extern void Arena4_EnemyFlingTowel__FP4Moby(Moby *self);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int CanActivate__11ArenaGetHit(State *self);

static __inline__ State *GetActiveState(StateMachine *machine)
{
    return machine->active;
}

/* The state machine answers -1 when it leaves the hit to its owner. */
static __inline__ int IsHandled(int result)
{
    return result != -1;
}

/* A C++ bool result, returned by value. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool CanFlinch(Moby *self, TyranoidState *state, int strength)
{
    Bool can;

    can.value = strength != 0 && !(self->flags & 0x1000000) && CanActivate__11ArenaGetHit(&state->flinch);
    return can;
}

int ArenaTyranoid_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength,
    const VEC4 *direction, const VEC4 *impact, Moby *source)
{
    Navigate *navigate = self->navigate;
    TyranoidState *state = self->state;
    int result;

    MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(self, 0xFF0000FF, &G_MobyFlash_DefaultParams, 0);
    if (G_levelId == 21 && source != 0 && Arena4_DoEnemyDeathsFailChallenge__Fv()) {
        if (source->model->kind == 1 || source->model->kind == 9)
            return -1;
    }
    ResetTimer__13Tyranoid_Jeer(&state->jeer);
    result = HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        &state->machine, damage, type, strength, direction, impact, source);
    if (IsHandled(result))
        return result;

    state->health -= damage;
    if (GetActiveState(&state->machine) != &state->death) {
        if (state->health <= 0.0f) {
            if (state->health <= navigate->unk_34)
                ArenaTyranoid_TestFlinch__FP4Moby(self);
            SetActiveState__12StateMachineP5State(&state->machine, &state->death);
            if (type == 0x12) {
                StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                    &state->death, navigate, 10.0f, D_L03_002D61E0[strength], D_L03_002D61F0[strength],
                    direction, impact, type, source, D_L03_002D61B8);
            } else {
                StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                    &state->death, navigate, 10.0f, D_L03_002D61C0[strength], D_L03_002D61D0[strength],
                    direction, impact, type, source, D_L03_002D61B8);
            }
            if (G_levelId == 9)
                g_skillPointTempData.tyranoidKills++;
            return 3;
        }
        if (CanFlinch(self, state, strength).value) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->flinch);
            if (type == 0x12) {
                StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                    &state->flinch, navigate, 10.0f, D_L03_002D61E0[strength], D_L03_002D61F0[strength],
                    direction, impact, type, source, 0);
            }
        }
    }
    if (G_levelId == 21 && damage != 0.0f) {
        float health;
        unsigned int enemy;
        int replay;

        Arena4_EnemyFlingSudz__FP4Moby(self);
        health = state->health;
        enemy = self->model->variants[self->variant].id;
        replay = GLOBALVARS_IsInReplayMode__Fv();
        if (health < ENEMYSTATS_GetHealth__FUiUib(enemy, G_levelId, replay) * 0.6667f)
            Arena4_EnemyFlingTowel__FP4Moby(self);
    }
    return 2;
}
