/* CLANK_CatchThrowTie__FP6PLAYER -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the WeaponCatch state when the weapon machine is in one of two other
 * states; returns whether it did.
 */

typedef struct State {
    int field_0;
    int field_4;
    const void *vtbl;
} State;

typedef struct StateMachine {
    State *first;
    State *current;
} StateMachine;

typedef struct PLAYER {
    char pad_000[0xD40];
    StateMachine weaponMachine; /* 0xD40 */
    char pad_D48[0xDAC - 0xD48];
    State state_DAC;        /* 0xDAC */
    char pad_DB8[0xDBC - 0xDB8];
    State state_DBC;        /* 0xDBC */
    char pad_DC8[0xDDC - 0xDC8];
    State weaponCatch;      /* 0xDDC */
} PLAYER;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

int CLANK_CatchThrowTie__FP6PLAYER(PLAYER *self)
{
    StateMachine *machine = &self->weaponMachine;

    if (machine->current == &self->state_DBC || machine->current == &self->state_DAC) {
        SetActiveState__12StateMachineP5State(machine, &self->weaponCatch);
        return 1;
    }
    return 0;
}
