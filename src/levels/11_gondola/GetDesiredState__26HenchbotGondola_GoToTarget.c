/* GetDesiredState__26HenchbotGondola_GoToTarget -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While this state is the machine's wanted one, the general rule of the gondola henchbot picks the
 * next state; otherwise the state stays.
 */

struct State;

typedef struct StatePick {
    char pad_00[4];
    struct State *current;                  /* 0x04 */
} StatePick;

typedef struct StateMachine {
    char pad_00[0xC];
    StatePick *pick;                        /* 0x0C */
    void *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
} State;

extern State *HenchbotGondola_GetDesiredState__FP4Moby(void *moby);

State *GetDesiredState__26HenchbotGondola_GoToTarget(State *self)
{
    if (self->machine->pick->current == self)
        return HenchbotGondola_GetDesiredState__FP4Moby(self->machine->moby);
    return self->machine->pick->current;
}
