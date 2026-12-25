/* Begin__18Doppleganger_Death -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops the disguise of the doppleganger, then begins the common death state.
 */

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char revealed; /* 0x3D */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x58];
    DopplegangerState *state; /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    struct Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

extern void Doppleganger_UpdateMeshGroup__FP4Moby(Moby *moby);
extern void Begin__16ReallyBasicDeath(State *self);

static __inline__ void Reveal(Moby *moby)
{
    moby->state->revealed = 1;
    Doppleganger_UpdateMeshGroup__FP4Moby(moby);
}

void Begin__18Doppleganger_Death(State *self)
{
    Reveal(self->machine->moby);
    Begin__16ReallyBasicDeath(self);
}
