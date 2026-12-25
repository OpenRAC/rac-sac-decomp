/* CanActivate__22Doppleganger_FallApart -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the doppleganger can fall apart: only while it is disguised and
 * the value at 0x14 is still below the limit at 0x10.
 */

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char revealed;         /* 0x3D */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x58];
    DopplegangerState *state;       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Doppleganger_FallApart {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[8];
    float limit;                    /* 0x10 */
    float value;                    /* 0x14 */
} Doppleganger_FallApart;

unsigned char CanActivate__22Doppleganger_FallApart(Doppleganger_FallApart *self)
{
    DopplegangerState *state = self->machine->moby->state;
    int canActivate = 0;

    if (!state->revealed && self->limit > self->value)
        canActivate = 1;
    return canActivate;
}
