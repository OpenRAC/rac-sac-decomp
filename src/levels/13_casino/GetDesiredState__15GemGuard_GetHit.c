/* GetDesiredState__15GemGuard_GetHit -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves on to the state at 0x114 of the guard once the hit animation is done.
 */

typedef struct State {
    char data[0xC];
} State;

typedef struct GemGuardState {
    char pad_00[0x114];
    State next;                 /* 0x114 */
} GemGuardState;

typedef struct Moby {
    char pad_00[0x58];
    GemGuardState *state;       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GemGuard_GetHit {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
} GemGuard_GetHit;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

State *GetDesiredState__15GemGuard_GetHit(GemGuard_GetHit *self)
{
    Moby *moby = self->machine->moby;
    GemGuardState *state = moby->state;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        return &state->next;
    }
    return (State *)self;
}
