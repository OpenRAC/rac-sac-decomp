/* ArenaReaperBeast_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 864 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies damage to the arena reaper beast: flashes it, lowers its health and
 * switches it to its death, knockback or flinch state. Returns how the hit
 * was taken.
 */

typedef struct VEC4 VEC4;
typedef struct Navigate Navigate;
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

typedef struct ReaperBeastState {
    float health;                           /* 0x000 */
    char pad_004[0x84];
    StateMachine machine;                   /* 0x088 */
    char pad_09C[0xB4];
    int field_150;                          /* 0x150 */
    char pad_154[0x6C];
    State busy;                             /* 0x1C0 */
    char pad_1D8[0x8C];
    State flinch;                           /* 0x264 */
    State knockback;                        /* 0x27C */
    State death;                            /* 0x294 */
} ReaperBeastState;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *navigate;                     /* 0x54 */
    ReaperBeastState *state;                /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;                     /* 0x64 */
} Moby;

extern const MobyFlashParams G_MobyFlash_DefaultParams;
extern const LaunchAnims D_L03_002D5880[];
extern const float D_L03_002D5888[];
extern const float D_L03_002D5898[];
extern const float D_L03_002D58A8[];
extern const float D_L03_002D58B8[];
extern const LaunchAnims D_L03_002D58C8[];
extern const float D_L03_002D58D0[];
extern const float D_L03_002D58E0[];

extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(Moby *moby, unsigned int color,
    const MobyFlashParams *params, int restart);
extern int HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    StateMachine *machine, float damage, int type, int strength,
    const VEC4 *direction, const VEC4 *impact, Moby *source);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
    State *self, Navigate *navigate, float duration, float speed, float height,
    const VEC4 *direction, const VEC4 *impact, int type, Moby *source, const LaunchAnims *anims);
extern int CanActivate__11ArenaGetHit(State *self);
extern void MarkFrameAsHit__11ArenaGetHit(State *self);

static __inline__ State *GetActiveState(StateMachine *machine)
{
    return machine->active;
}

/* The state machine answers -1 when it leaves the hit to its owner. */
static __inline__ int IsHandled(int result)
{
    return result != -1;
}

static __inline__ int IsHardHit(int strength)
{
    return strength >= 3;
}

/* A C++ bool result, returned by value. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool CanLaunch(ReaperBeastState *state, int strength)
{
    Bool can;

    can.value = IsHardHit(strength) && CanActivate__11ArenaGetHit(&state->knockback);
    return can;
}

static __inline__ Bool CanFlinch(Moby *self, ReaperBeastState *state, int strength)
{
    Bool can;

    can.value = strength != 0 && !(self->flags & 0x1000000) && CanActivate__11ArenaGetHit(&state->flinch);
    return can;
}

int ArenaReaperBeast_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength,
    const VEC4 *direction, const VEC4 *impact, Moby *source)
{
    Navigate *navigate = self->navigate;
    ReaperBeastState *state = self->state;
    int result;

    state->field_150 = 0;
    MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(self, 0xFF0000FF, &G_MobyFlash_DefaultParams, 0);
    result = HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        &state->machine, damage, type, strength, direction, impact, source);
    if (IsHandled(result)) {
        return result;
    }

    state->health -= damage;
    if (GetActiveState(&state->machine) == &state->death) {
        return 2;
    }

    if (state->health <= 0.0f) {
        SetActiveState__12StateMachineP5State(&state->machine, &state->death);
        if (type == 10) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return 3;
        }
        if (type == 0x12) {
            StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                &state->death, navigate, 10.0f, D_L03_002D58A8[strength], D_L03_002D58B8[strength],
                direction, impact, type, source, D_L03_002D58C8);
        } else {
            StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                &state->death, navigate, 10.0f, D_L03_002D58D0[strength], D_L03_002D58E0[strength],
                direction, impact, type, source, D_L03_002D58C8);
        }
        return 3;
    }

    if (GetActiveState(&state->machine) == &state->busy) {
        return 2;
    }

    if (type == 0x12 && CanActivate__11ArenaGetHit(&state->knockback)) {
        SetActiveState__12StateMachineP5State(&state->machine, &state->knockback);
        StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
            &state->knockback, navigate, 10.0f, D_L03_002D58A8[strength], D_L03_002D58B8[strength],
            direction, impact, type, source, D_L03_002D5880);
        MarkFrameAsHit__11ArenaGetHit(&state->flinch);
    } else {
        if (CanLaunch(state, strength).value) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->knockback);
            StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
                &state->knockback, navigate, 10.0f, D_L03_002D5888[strength], D_L03_002D5898[strength],
                direction, impact, type, source, D_L03_002D5880);
            MarkFrameAsHit__11ArenaGetHit(&state->flinch);
        } else {
            if (CanFlinch(self, state, strength).value) {
                SetActiveState__12StateMachineP5State(&state->machine, &state->flinch);
                MarkFrameAsHit__11ArenaGetHit(&state->knockback);
            }
        }
    }
    return 2;
}
