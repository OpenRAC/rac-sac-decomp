/* GetDesiredState__15TakeDownSuccess -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the takedown until its animation is done, then asks for the
 * following state.
 */

typedef struct State {
    char pad_00[0x4];
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct EnemyState {
    char pad_00[0x14];
    State next;                     /* 0x14 */
} EnemyState;

typedef struct Moby {
    char pad_00[0x58];
    EnemyState *state;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

State *GetDesiredState__15TakeDownSuccess(State *self)
{
    Moby *moby = self->machine->moby;
    EnemyState *state = moby->state;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        return &state->next;
    }
    return self;
}
