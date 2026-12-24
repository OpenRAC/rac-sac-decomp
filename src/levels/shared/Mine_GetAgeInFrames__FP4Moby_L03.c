/* Mine_GetAgeInFrames__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the number of frames since the mine was fired.
 */

typedef struct MineState {
    char pad_00[0x44];
    float fireFrame;                /* 0x44 */
} MineState;

typedef struct Moby {
    char pad_00[0x58];
    MineState *state;               /* 0x58 */
} Moby;

extern unsigned int g_frameCount;

float Mine_GetAgeInFrames__FP4Moby(Moby *self)
{
    MineState *state = self->state;

    return (float)g_frameCount - state->fireFrame;
}
