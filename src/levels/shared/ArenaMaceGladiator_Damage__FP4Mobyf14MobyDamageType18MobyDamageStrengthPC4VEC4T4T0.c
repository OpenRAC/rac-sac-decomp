/* ArenaMaceGladiator_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 1316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies damage to the mace gladiator: flashes it, lowers its health and starts the death,
 * launch or flinch reaction that fits the hit. In the fourth arena a hurt gladiator also
 * throws off suds, and a badly hurt one its towel.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int enemyId;           /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Navigate {
    char pad_00[0x31];
    unsigned char unk_31;           /* 0x31 */
} Navigate;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    int unk_00;                     /* 0x00 */
    State *current;                 /* 0x04 */
} StateMachine;

typedef struct ArenaGetHit {
    State base;                     /* 0x00 */
    unsigned char flag;             /* 0x0C */
    char pad_0D[3];
    const void *config;             /* 0x10 */
    float last;                     /* 0x14 */
} ArenaGetHit;

typedef struct LaunchAnims LaunchAnims;
typedef struct MobyFlashParams MobyFlashParams;

typedef struct GladiatorState {
    float health;                   /* 0x000 */
    char pad_004[0x2C];
    StateMachine machine;           /* 0x030 */
    char pad_038[0x150];
    State state_188;                /* 0x188 */
    char pad_194[0x10];
    State state_1A4;                /* 0x1A4 */
    char pad_1B0[0x44];
    ArenaGetHit death;              /* 0x1F4 */
    ArenaGetHit smallHit;           /* 0x20C */
    ArenaGetHit bigHit;             /* 0x224 */
    char pad_23C[0x14];
    ArenaGetHit hit_250;            /* 0x250 */
} GladiatorState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    Navigate *params;               /* 0x54 */
    GladiatorState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern const MobyFlashParams G_MobyFlash_DefaultParams;
extern int G_levelId;
extern const float D_L03_002D5078[];
extern const float D_L03_002D5088[];
extern const float D_L03_002D5098[];
extern const float D_L03_002D50A8[];
extern const float D_L03_002D50B8[];
extern const LaunchAnims D_L03_002D5360;
extern const LaunchAnims D_L03_002D5368;
extern const LaunchAnims D_L03_002D5370;

extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(
    Moby *moby, unsigned int color, const MobyFlashParams *params, int flag);
extern int Arena4_DoEnemyDeathsFailChallenge__Fv(void);
extern int HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    StateMachine *self, float damage, int type, int strength, const VEC4 *position,
    const VEC4 *direction, Moby *attacker);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
    ArenaGetHit *self, Navigate *navigate, float duration, float speed, float lift,
    const VEC4 *position, const VEC4 *direction, int type, Moby *attacker,
    const LaunchAnims *anims);
extern int CanActivate__11ArenaGetHit(const ArenaGetHit *self);
extern void MarkFrameAsHit__11ArenaGetHit(ArenaGetHit *self);
extern void Arena4_EnemyFlingSudz__FP4Moby(Moby *moby);
extern void Arena4_EnemyFlingTowel__FP4Moby(Moby *moby);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);

static __inline__ State *GetActiveState(const StateMachine *machine)
{
    return machine->current;
}

static __inline__ int IsStrong(int strength)
{
    return strength >= 2;
}

typedef struct Bool {
    unsigned char value;
} Bool;

/* The shared arena handling answers -1 when it leaves the hit to the enemy. */
static __inline__ int IsUnhandled(int result)
{
    return result == -1;
}

static __inline__ Bool CanLaunch(const GladiatorState *state, int strength)
{
    Bool allowed;

    allowed.value = IsStrong(strength) && CanActivate__11ArenaGetHit(&state->bigHit);
    return allowed;
}

static __inline__ Bool CanFlinch(const Moby *self, const GladiatorState *state,
                                          int strength)
{
    Bool allowed;

    allowed.value = strength != 0 && !(self->flags & 0x1000000)
           && CanActivate__11ArenaGetHit(&state->smallHit);
    return allowed;
}

int ArenaMaceGladiator_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *position,
    const VEC4 *direction, Moby *attacker)
{
    Navigate *navigate = self->params;
    GladiatorState *state = self->state;
    int result;

    MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(self, 0xFF0000FF,
                                                   &G_MobyFlash_DefaultParams, 0);
    if (G_levelId == 21 && attacker != 0 && Arena4_DoEnemyDeathsFailChallenge__Fv()
        && (attacker->type->category == 1 || attacker->type->category == 9))
        return -1;

    result = HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        &state->machine, damage, type, strength, position, direction, attacker);
    if (!IsUnhandled(result))
        return result;

    state->health -= damage;
    if (GetActiveState(&state->machine) != &state->death.base) {
        if (state->health <= 0.0f) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->death.base);
            if (type == 10)
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            else if (type == 18)
                StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                    &state->death, navigate, 10.0f, D_L03_002D50A8[strength],
                    D_L03_002D50B8[strength], position, direction, type, attacker,
                    &D_L03_002D5360);
            else
                StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                    &state->death, navigate, 10.0f, D_L03_002D5078[strength],
                    D_L03_002D5088[strength], position, direction, type, attacker,
                    &D_L03_002D5360);
            return 3;
        }
        if (GetActiveState(&state->machine) != &state->state_188) {
            if (GetActiveState(&state->machine) == &state->state_1A4) {
                if (CanActivate__11ArenaGetHit(&state->hit_250)) {
                    navigate->unk_31 = 1;
                    SetActiveState__12StateMachineP5State(&state->machine, &state->hit_250.base);
                    MarkFrameAsHit__11ArenaGetHit(&state->smallHit);
                    MarkFrameAsHit__11ArenaGetHit(&state->bigHit);
                    StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                        &state->hit_250, navigate, 10.0f, D_L03_002D5098[strength], 0.0f,
                        position, direction, type, attacker, &D_L03_002D5370);
                }
            } else {
                if (CanLaunch(state, strength).value) {
                    SetActiveState__12StateMachineP5State(&state->machine, &state->bigHit.base);
                    MarkFrameAsHit__11ArenaGetHit(&state->smallHit);
                    MarkFrameAsHit__11ArenaGetHit(&state->hit_250);
                    if (type == 18)
                        StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                            &state->smallHit, navigate, 10.0f, D_L03_002D50A8[strength],
                            D_L03_002D50B8[strength], position, direction, type, attacker,
                            &D_L03_002D5368);
                    else
                        StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                            &state->smallHit, navigate, 10.0f, D_L03_002D5078[strength],
                            D_L03_002D5088[strength], position, direction, type, attacker,
                            &D_L03_002D5368);
                } else {
                    if (CanFlinch(self, state, strength).value) {
                        SetActiveState__12StateMachineP5State(&state->machine, &state->smallHit.base);
                        MarkFrameAsHit__11ArenaGetHit(&state->bigHit);
                        MarkFrameAsHit__11ArenaGetHit(&state->hit_250);
                        if (type == 18)
                            StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                                &state->smallHit, navigate, 10.0f, D_L03_002D50A8[strength],
                                D_L03_002D50B8[strength], position, direction, type, attacker,
                                &D_L03_002D5368);
                        else
                            StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                                &state->smallHit, navigate, 10.0f, D_L03_002D5078[strength],
                                D_L03_002D5088[strength], position, direction, type, attacker,
                                &D_L03_002D5368);
                    }
                }
            }
        }
    }

    if (G_levelId == 21 && damage != 0.0f) {
        float health;
        unsigned int enemyId;

        Arena4_EnemyFlingSudz__FP4Moby(self);
        health = state->health;
        enemyId = self->type->forms[self->form].enemyId;
        if (health < ENEMYSTATS_GetHealth__FUiUib(enemyId, G_levelId,
                                                  GLOBALVARS_IsInReplayMode__Fv())
                         * 0.6667f)
            Arena4_EnemyFlingTowel__FP4Moby(self);
    }
    return 2;
}
