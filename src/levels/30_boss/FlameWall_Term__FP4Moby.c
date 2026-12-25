/* FlameWall_Term__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes the fire cards of the wall, as many as its flame count says.
 */

typedef struct FlameCard {
    char pad_00[0x34];
} FlameCard;

typedef struct FlameWallState {
    FlameCard flames[8];                    /* 0x000 */
    float numFlames;                        /* 0x1A0 */
} FlameWallState;

typedef struct Moby {
    char pad_00[0x58];
    FlameWallState *state;                  /* 0x58 */
} Moby;

extern void AnimatedFire_Remove__FP16AnimatedFireCard(FlameCard *card);

void FlameWall_Term__FP4Moby(Moby *self)
{
    FlameWallState *state = self->state;
    int i;

    for (i = 0; i < (int)state->numFlames; i++)
        AnimatedFire_Remove__FP16AnimatedFireCard(&state->flames[i]);
}
