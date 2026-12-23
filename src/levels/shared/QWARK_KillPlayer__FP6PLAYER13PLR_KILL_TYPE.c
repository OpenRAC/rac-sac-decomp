/* QWARK_KillPlayer__FP6PLAYER13PLR_KILL_TYPE -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts Qwark in the death state that belongs to the kind of death, unless he is
 * already in one of the two.
 */

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
} StateMachine;

typedef struct PLAYER {
    char pad_000[0xAB8];
    StateMachine states;            /* 0xAB8 */
    char pad_AC0[0x30];
    State state_AF0;                /* 0xAF0 */
    char pad_AFC[0x24];
    State state_B20;                /* 0xB20 */
} PLAYER;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsDying(PLAYER *self)
{
    Bool dying;

    dying.value = self->states.current == &self->state_B20 || self->states.current == &self->state_AF0;
    return dying;
}

void QWARK_KillPlayer__FP6PLAYER13PLR_KILL_TYPE(PLAYER *self, int killType)
{
    if (!IsDying(self).value) {
        switch (killType) {
        case 1:
            SetActiveState__12StateMachineP5State(&self->states, &self->state_AF0);
            break;
        case 0:
            SetActiveState__12StateMachineP5State(&self->states, &self->state_B20);
            break;
        }
    }
}
