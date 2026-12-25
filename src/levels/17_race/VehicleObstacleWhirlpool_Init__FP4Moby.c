/* VehicleObstacleWhirlpool_Init__FP4Moby -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the state of the whirlpool: no sound playing, and nothing carried over in the
 * fractional particle counts of its two splash effects.
 */

typedef struct WhirlpoolState {
    int sound;             /* 0x00 */
    float secondRemainder; /* 0x04 */
    float firstRemainder;  /* 0x08 */
} WhirlpoolState;

typedef struct Moby {
    char pad_00[0x58];
    WhirlpoolState *state; /* 0x58 */
} Moby;

extern int G_invalidSoundHandle;

int VehicleObstacleWhirlpool_Init__FP4Moby(Moby *moby)
{
    WhirlpoolState *state = moby->state;

    state->sound = G_invalidSoundHandle;
    state->secondRemainder = 0.0f;
    state->firstRemainder = 0.0f;
    return 1;
}
