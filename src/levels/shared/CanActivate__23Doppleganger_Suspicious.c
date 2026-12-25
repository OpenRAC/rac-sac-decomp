/* CanActivate__23Doppleganger_Suspicious -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the doppleganger can become suspicious: it is
 * awake and in its second phase.
 */

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char awake;            /* 0x3D */
    char pad_3E[0x16];
    int phase;                      /* 0x54 */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x58];
    DopplegangerState *state;       /* 0x58 */
} Moby;

typedef struct Unit {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} Unit;

typedef struct Doppleganger_Suspicious {
    char pad_00[4];
    Unit *unit;                     /* 0x04 */
} Doppleganger_Suspicious;

static __inline__ int IsInPhase(const DopplegangerState *state, int phase)
{
    return state->phase == phase;
}

unsigned char CanActivate__23Doppleganger_Suspicious(Doppleganger_Suspicious *self)
{
    const DopplegangerState *state = self->unit->moby->state;
    long long canActivate = 0;

    if (state->awake)
        canActivate = IsInPhase(state, 2);
    return canActivate;
}
