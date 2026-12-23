/* Update__27Doppleganger_TangleVineTrapf -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reveals the doppleganger caught in the vines when its flag asks for it, then
 * runs the common vine trap update.
 */

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char revealed;                 /* 0x3D */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x58];
    DopplegangerState *state;               /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct Doppleganger_TangleVineTrap {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} Doppleganger_TangleVineTrap;

extern void Doppleganger_UpdateMeshGroup__FP4Moby(Moby *moby);
extern void Update__14TangleVineTrapf(void *self, float dt);

void Update__27Doppleganger_TangleVineTrapf(Doppleganger_TangleVineTrap *self, float dt)
{
    Moby *moby = self->machine->moby;

    if (moby->flags & 0x20) {
        moby->state->revealed = 1;
        Doppleganger_UpdateMeshGroup__FP4Moby(moby);
    }
    Update__14TangleVineTrapf(self, dt);
}
