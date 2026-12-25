/* CasinoGuard_StartTalk__FP4MobyT0 -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a casino guard into his talking state, with another moby as the one he
 * talks to.
 */

struct Moby;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct CasinoGuard_Talk {
    char pad_00[0x10];
    struct Moby *partner;           /* 0x10 */
} CasinoGuard_Talk;

typedef struct CasinoGuardState {
    char pad_000[0xE4];
    StateMachine machine;           /* 0x0E4 */
    char pad_0F8[0x100];
    CasinoGuard_Talk talk;          /* 0x1F8 */
} CasinoGuardState;

typedef struct Moby {
    char pad_00[0x58];
    CasinoGuardState *state;        /* 0x58 */
} Moby;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);

void CasinoGuard_StartTalk__FP4MobyT0(Moby *self, Moby *partner)
{
    CasinoGuardState *state = self->state;
    CasinoGuard_Talk *talk = &state->talk;

    talk->partner = partner;
    SetActiveState__12StateMachineP5State(&state->machine, talk);
}
