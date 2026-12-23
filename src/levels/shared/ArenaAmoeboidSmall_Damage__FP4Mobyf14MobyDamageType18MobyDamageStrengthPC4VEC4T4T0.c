/* ArenaAmoeboidSmall_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 616 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies damage to a small amoeboid: it bursts when its health runs out,
 * otherwise it is knocked back or flinches depending on the strength of the hit.
 */

typedef struct { float x, y, z, w; } VEC4;

typedef struct Navigate Navigate;
typedef struct LaunchAnims LaunchAnims;

typedef struct State {
    int field_00;
    int field_04;
    const void *vtbl;           /* 0x08 */
} State;

typedef struct ArenaGetHit {
    State base;
    char pad_0C[0xC];
} ArenaGetHit;

typedef struct ArenaStateMachine {
    int field_00;
    State *state;               /* 0x04 */
    char pad_08[0xF8];
} ArenaStateMachine;

typedef struct AmoeboidState {
    float health;               /* 0x000 */
    char pad_004[0x4C];
    ArenaStateMachine machine;  /* 0x050 */
    ArenaGetHit death;          /* 0x150 */
    ArenaGetHit flinch;         /* 0x168 */
    ArenaGetHit knockback;      /* 0x180 */
    char pad_198[0xE8];
    struct Moby *parent;        /* 0x280 */
} AmoeboidState;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 up;                    /* 0x20 */
    char pad_30[0x24];
    Navigate *navigate;         /* 0x54 */
    AmoeboidState *state;       /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;         /* 0x64 */
} Moby;

extern int HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    ArenaStateMachine *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source);
extern void Arena_IncrementEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv(void);
extern void ArenaAmoeboid_BooParrent__FP4Moby(Moby *parent);
extern void ArenaAmoeboidSmall_Explode__FP4Moby(Moby *self);
extern void SetActiveState__12StateMachineP5State(ArenaStateMachine *self, State *state);
extern void StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
    ArenaGetHit *self, Navigate *navigate, float damage, float speed, float time, const VEC4 *pos, const VEC4 *dir,
    int type, Moby *source, const LaunchAnims *anims);
extern int CanActivate__11ArenaGetHit(ArenaGetHit *self);
extern void MarkFrameAsHit__11ArenaGetHit(ArenaGetHit *self);

extern float D_L03_002D4698;    /* flinch speed */
extern float D_L03_002D469C;    /* knockback speed */
extern float D_L03_002D46A0;    /* death speed */

static __inline__ void Negate(VEC4 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ int IsActive(const ArenaStateMachine *machine, const State *state)
{
    return machine->state == state;
}

static __inline__ int IsHandled(int result)
{
    return result != -1;
}

static __inline__ int IsStrong(int strength)
{
    return strength >= 3;
}

/* A C++ bool result, returned by value. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool CanKnockback(AmoeboidState *state, int strength)
{
    Bool can;

    can.value = IsStrong(strength) && CanActivate__11ArenaGetHit(&state->knockback);
    return can;
}

static __inline__ Bool CanFlinch(Moby *self, AmoeboidState *state, int strength)
{
    Bool can;

    can.value = strength != 0 && !(self->flags & 0x1000000) && CanActivate__11ArenaGetHit(&state->flinch);
    return can;
}

int ArenaAmoeboidSmall_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    AmoeboidState *state = self->state;
    Navigate *navigate = self->navigate;
    int result;

    result = HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        &state->machine, amount, type, strength, pos, dir, source);
    if (IsHandled(result))
        return result;

    state->health -= amount;
    if (IsActive(&state->machine, &state->death.base))
        return 2;

    if (state->health <= 0.0f) {
        Negate(&self->up);
        Arena_IncrementEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv();
        ArenaAmoeboid_BooParrent__FP4Moby(state->parent);
        ArenaAmoeboidSmall_Explode__FP4Moby(self);
        SetActiveState__12StateMachineP5State(&state->machine, &state->death.base);
        StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
            &state->death, navigate, 0.0f, D_L03_002D46A0, 0.1f, pos, dir, type, source, 0);
        return 3;
    }

    if (CanKnockback(state, strength).value) {
        SetActiveState__12StateMachineP5State(&state->machine, &state->knockback.base);
        StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
            &state->knockback, navigate, 0.0f, D_L03_002D469C, 0.1f, pos, dir, type, source, 0);
        MarkFrameAsHit__11ArenaGetHit(&state->flinch);
        return 2;
    }

    if (CanFlinch(self, state, strength).value) {
        SetActiveState__12StateMachineP5State(&state->machine, &state->flinch.base);
        StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
            &state->flinch, navigate, 0.0f, D_L03_002D4698, 0.1f, pos, dir, type, source, 0);
        MarkFrameAsHit__11ArenaGetHit(&state->knockback);
    }
    return 2;
}
