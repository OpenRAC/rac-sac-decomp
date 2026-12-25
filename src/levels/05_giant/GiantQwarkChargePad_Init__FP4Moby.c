/* GiantQwarkChargePad_Init__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the charge pad's two glow levels to their lowest value and clears its two
 * sound handles.
 */

typedef struct SoundHandle {
    int value;
} SoundHandle;

typedef struct ChargePadState {
    float padGlow; /* 0x0 */
    float beamGlow; /* 0x4 */
    SoundHandle sound[2]; /* 0x8 */
} ChargePadState;

typedef struct Moby {
    char pad_00[0x58];
    ChargePadState *state; /* 0x58 */
} Moby;

extern SoundHandle G_invalidSoundHandle;

int GiantQwarkChargePad_Init__FP4Moby(Moby *moby)
{
    ChargePadState *state = moby->state;

    state->beamGlow = state->padGlow = 0.1f;
    state->sound[0] = G_invalidSoundHandle;
    state->sound[1] = G_invalidSoundHandle;
    return 1;
}
