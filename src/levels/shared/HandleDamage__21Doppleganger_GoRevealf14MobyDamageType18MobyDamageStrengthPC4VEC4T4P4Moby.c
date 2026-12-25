/* HandleDamage__21Doppleganger_GoRevealf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the damage off the health; destroys the doppleganger and returns 3 when none is
 * left, returns 2 otherwise.
 */

typedef struct DopplegangerState {
    float health;                           /* 0x00 */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x58];
    DopplegangerState *state;               /* 0x58 */
    char pad_5C[0x18];
    unsigned short groupMask;               /* 0x74 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} State;

struct VEC4;

extern void Doppleganger_Destroy__FP4Moby(Moby *moby);

/* Lowers the health; returns 1 when none is left. */
static __inline__ unsigned char TakeDamage(DopplegangerState *state, float damage)
{
    state->health -= damage;
    return state->health <= 0.0f;
}

int HandleDamage__21Doppleganger_GoRevealf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(State *self, float damage, int type, int strength,
    const struct VEC4 *direction, const struct VEC4 *impact, Moby *source)
{
    Moby *moby = self->machine->moby;

    if (TakeDamage(moby->state, damage)) {
        Doppleganger_Destroy__FP4Moby(moby);
        return 3;
    }
    return 2;
}
