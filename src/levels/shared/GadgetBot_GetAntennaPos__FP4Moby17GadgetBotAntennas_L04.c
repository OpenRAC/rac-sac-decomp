/* GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the position of one antenna of an active bot, or null when the bot is
 * not active.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct GadgetBotState {
    char pad_000[0x1E0];
    VEC3 antennas[2]; /* 0x1E0 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned char flags; /* 0x64 */
} Moby;

VEC3 *GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(Moby *self, int antenna)
{
    if (self->flags & 1) {
        return &self->state->antennas[antenna];
    }
    return 0;
}
