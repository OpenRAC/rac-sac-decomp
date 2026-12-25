/* ArenaMolotovLandingPoints_Init__FP4Moby -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks all landing points as free.
 */

typedef struct LandingPointsState {
    unsigned char taken[24];         /* 0x00 */
} LandingPointsState;

typedef struct Moby {
    char pad_00[0x58];
    LandingPointsState *state;       /* 0x58 */
} Moby;

int ArenaMolotovLandingPoints_Init__FP4Moby(Moby *self)
{
    LandingPointsState *state = self->state;
    unsigned int i;

    for (i = 0; i < 24; i++)
        state->taken[i] = 0;
    return 1;
}
