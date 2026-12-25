/* Begin__24Doppleganger_GetHitMajor -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the major hit reaction; the version for the disguised doppleganger
 * reveals it first.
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

typedef struct Doppleganger_GetHitMajor {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x10];
    unsigned char revealed;         /* 0x18 */
} Doppleganger_GetHitMajor;

extern void Begin__11BasicGetHit(Doppleganger_GetHitMajor *self);

void Begin__24Doppleganger_GetHitMajor(Doppleganger_GetHitMajor *self)
{
    if (!self->revealed)
        self->machine->moby->state->revealed = 1;
    Begin__11BasicGetHit(self);
}
