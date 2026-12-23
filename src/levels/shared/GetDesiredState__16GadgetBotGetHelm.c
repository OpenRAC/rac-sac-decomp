/* GetDesiredState__16GadgetBotGetHelm -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in this state until the helmet sits in place, then marks the bot and
 * hands over to the default state.
 */

typedef struct HelmState {
    char pad_000[0x220];
    struct Moby *helm; /* 0x220 */
} HelmState;

typedef struct Moby {
    char pad_00[0x58];
    HelmState *state;         /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags; /* 0x74 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

extern int GadgetBotHelm_IsInPlace__FP4Moby(Moby *helm);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__16GadgetBotGetHelm(State *self)
{
    HelmState *state = self->machine->moby->state;

    if (GadgetBotHelm_IsInPlace__FP4Moby(state->helm)) {
        self->machine->moby->drawFlags |= 0x10;
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return self;
}
