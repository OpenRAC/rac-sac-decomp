/* ExpatGondola_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 348 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Damages the gondola expat. When its state machine leaves the hit to it, the
 * health goes down and the expat is knocked back or plays a hit reaction.
 */

struct Moby;
struct Vec4;

typedef struct State {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    char pad_08[0x28];
} StateMachine;

typedef struct BasicGetHit {
    State base;                     /* 0x00 */
    char pad_0C[0xC];
} BasicGetHit;

typedef struct Navigate {
    char pad_00[0x198];
} Navigate;

typedef struct GondolaState {
    float health;                   /* 0x000 */
    char pad_004[0x24];
    StateMachine machine;           /* 0x028 */
    Navigate navigate;              /* 0x058 */
    BasicGetHit getHit;             /* 0x1F0 */
    BasicGetHit knockback;          /* 0x208 */
    char pad_220[0x3C];
    State death;                    /* 0x25C */
} GondolaState;

typedef struct Moby {
    char pad_00[0x58];
    GondolaState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    StateMachine *machine, float damage, int type, int strength, const struct Vec4 *direction,
    const struct Vec4 *impact, Moby *source);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int CanActivate__11BasicGetHit(BasicGetHit *self);
extern void StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
    BasicGetHit *self, Navigate *navigate, float speed, float duration, float height,
    const struct Vec4 *direction, const struct Vec4 *impact, Moby *moby, const void *anims);

/* The state machine answers -1 when it leaves the hit to the caller. */
static __inline__ int IsHandled(int result)
{
    return result != -1;
}

int ExpatGondola_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const struct Vec4 *direction,
    const struct Vec4 *impact, Moby *source)
{
    GondolaState *state = self->state;
    StateMachine *machine = &state->machine;
    int result;

    result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        machine, damage, type, strength, direction, impact, source);
    if (IsHandled(result))
        return result;

    state->health -= damage;
    if (machine->current == &state->death)
        return 2;
    if (strength == 0)
        return 2;

    if ((type == 2 || strength == 2) && !(self->flags & 0x1000000)
        && CanActivate__11BasicGetHit(&state->knockback)) {
        SetActiveState__12StateMachineP5State(machine, &state->knockback.base);
        StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
            &state->knockback, &state->navigate, 10.0f, 5.0f * (1.0f / 25.0f), 0.0f, direction, impact, self, 0);
    } else if (!(self->flags & 0x1000000) && CanActivate__11BasicGetHit(&state->getHit)) {
        SetActiveState__12StateMachineP5State(&state->machine, &state->getHit.base);
    }
    return 2;
}
