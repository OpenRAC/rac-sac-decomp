/* ArenaAmoeboidSmall_Active__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns whether the small amoeboid is in none of its six inactive states.
 */

typedef struct State {
    int unk_00;
} State;

typedef struct AmoeboidSmallState {
    char pad_00[0x54];
    State *current;                 /* 0x54 */
    char pad_58[0xD8];
    State state_130;                /* 0x130 */
    char pad_134[0xC];
    State state_140;                /* 0x140 */
    char pad_144[0x68];
    State state_1AC;                /* 0x1AC */
    char pad_1B0[0x28];
    State state_1D8;                /* 0x1D8 */
    char pad_1DC[0x28];
    State state_204;                /* 0x204 */
    char pad_208[0x28];
    State state_230;                /* 0x230 */
} AmoeboidSmallState;

typedef struct Moby {
    char pad_00[0x58];
    AmoeboidSmallState *state;      /* 0x58 */
} Moby;

/* Whether the amoeboid still counts as active once `inactive` is ruled out. */
static __inline__ int ActiveUnlessIn(int active, const AmoeboidSmallState *state, const State *inactive)
{
    if (state->current == inactive) {
        active = 0;
    }
    return active;
}

int ArenaAmoeboidSmall_Active__FP4Moby(Moby *self)
{
    AmoeboidSmallState *state = self->state;
    int active = 1;

    active = ActiveUnlessIn(active, state, &state->state_1AC);
    active = ActiveUnlessIn(active, state, &state->state_1D8);
    active = ActiveUnlessIn(active, state, &state->state_230);
    active = ActiveUnlessIn(active, state, &state->state_204);
    active = ActiveUnlessIn(active, state, &state->state_130);
    active = ActiveUnlessIn(active, state, &state->state_140);
    return active;
}
