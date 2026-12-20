/* RynoRocket_Term__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the rocket's sound and releases its firecracker trail, if one is attached.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_136708.c.
 */

typedef struct RynoRocketState {
    char pad_00[0x20];
    unsigned int sound; /* 0x20 */
    char pad_24[0x08];
    void *trail; /* 0x2C */
} RynoRocketState;

typedef struct Moby {
    char pad_00[0x58];
    RynoRocketState *state; /* 0x58 */
} Moby;

extern void MOBY_StopSound__FUi(unsigned int sound);
extern void FIRECRACKER_ReleaseTrail__FP28FIRECRACKER_SortedTrailActor(void *trail);

void RynoRocket_Term__FP4Moby(Moby *self)
{
    RynoRocketState *state;

    state = self->state;
    MOBY_StopSound__FUi(state->sound);
    if (state->trail != 0) {
        FIRECRACKER_ReleaseTrail__FP28FIRECRACKER_SortedTrailActor(state->trail);
        state->trail = 0;
    }
}
