/* PLAYER_GetStandingOnMoby__FP6PLAYER -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the moby under the player while the distance to it is within 0.1,
 * and zero otherwise.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_04DC60.c.
 */
typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x22C];
    Moby *ground;           /* 0x22C */
    char pad_230[0x238 - 0x230];
    float groundDistance;   /* 0x238 */
} PLAYER;

extern float fabsf(float x);

static __inline__ int IsNearZero(float value)
{
    return fabsf(value) <= 0.1f;
}

Moby *PLAYER_GetStandingOnMoby__FP6PLAYER(PLAYER *self)
{
    Moby *ground = self->ground;

    if (ground == 0)
        return 0;
    if (!IsNearZero(self->groundDistance))
        ground = 0;
    return ground;
}
