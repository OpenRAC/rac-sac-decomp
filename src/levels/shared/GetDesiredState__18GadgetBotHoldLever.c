/* GetDesiredState__18GadgetBotHoldLever -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in this state until its animation has finished, then goes to the
 * machine's default state.
 */

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__18GadgetBotHoldLever(State *self)
{
    if (MOBY_GetMobyAnim__FPC4Moby(self->machine->moby) == 0x18
        && MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1)) {
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return self;
}
