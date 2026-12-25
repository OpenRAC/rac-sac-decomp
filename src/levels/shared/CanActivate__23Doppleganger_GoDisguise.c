/* CanActivate__23Doppleganger_GoDisguise -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the doppleganger can put its disguise back on: only when it is
 * revealed, its moby is in mode 0 and it is back in phase 0.
 */

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char revealed;         /* 0x3D */
    char pad_3E[0x16];
    int phase;                      /* 0x54 */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    DopplegangerState *state;       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Doppleganger_GoDisguise {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} Doppleganger_GoDisguise;

static __inline__ int IsInPhase(DopplegangerState *state, int phase)
{
    return state->phase == phase;
}

unsigned char CanActivate__23Doppleganger_GoDisguise(Doppleganger_GoDisguise *self)
{
    Moby *moby = self->machine->moby;
    DopplegangerState *state = moby->state;
    long long canActivate = 0;

    if (!moby->mode && state->revealed)
        canActivate = IsInPhase(state, 0);
    return canActivate;
}
