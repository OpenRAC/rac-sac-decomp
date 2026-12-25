/* CanActivate__21Doppleganger_GoReveal -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the doppleganger can throw off its disguise: it is disguised, its
 * parameters do not forbid it and it has left phase 0.
 */

typedef struct DopplegangerParams {
    char pad_00[0x3F];
    unsigned char staysDisguised;   /* 0x3F */
} DopplegangerParams;

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char revealed;         /* 0x3D */
    char pad_3E[0x16];
    int phase;                      /* 0x54 */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x54];
    DopplegangerParams *params;     /* 0x54 */
    DopplegangerState *state;       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Doppleganger_GoReveal {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} Doppleganger_GoReveal;

static __inline__ int HasLeftPhase(DopplegangerState *state, int phase)
{
    return state->phase != phase;
}

unsigned char CanActivate__21Doppleganger_GoReveal(Doppleganger_GoReveal *self)
{
    Moby *moby = self->machine->moby;
    DopplegangerParams *params = moby->params;
    DopplegangerState *state = moby->state;
    long long canActivate = 0;

    if (!state->revealed && !params->staysDisguised)
        canActivate = HasLeftPhase(state, 0);
    return canActivate;
}
