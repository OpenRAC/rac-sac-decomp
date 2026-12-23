/* CasinoTourist_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the character to its damage state unless it is already in it;
 * always reports 0.
 */

typedef struct VEC4 VEC4;

typedef struct State {
    int unk_00;
} State;

typedef struct StateMachine {
    int unk_00;
    State *active; /* 0x04 */
} StateMachine;

typedef struct CasinoTourist {
    char pad_00[0x60];
    StateMachine machine; /* 0x60 */
    char pad_68[0xA4];
    State damaged; /* 0x10C */
} CasinoTourist;

typedef struct Moby {
    char pad_00[0x58];
    CasinoTourist *state; /* 0x58 */
} Moby;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ void EnterState(StateMachine *machine, State *state)
{
    if (machine->active != state) {
        SetActiveState__12StateMachineP5State(machine, state);
    }
}

int CasinoTourist_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float damage, int type,
    int strength, const VEC4 *position, const VEC4 *direction, Moby *attacker)
{
    CasinoTourist *self = moby->state;

    EnterState(&self->machine, &self->damaged);
    return 0;
}
