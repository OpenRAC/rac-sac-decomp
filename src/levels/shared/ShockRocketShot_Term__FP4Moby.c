/* ShockRocketShot_Term__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates a shock rocket shot: frees the three bolt data handles held in the
 * shot state, then destroys the attached moby when there is one.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1ABD70.c.
 */
struct Moby;

typedef struct ShockRocketState {
    char pad_00[0x08];
    struct Moby *extra;      /* 0x08 */
    unsigned int handle[3];  /* 0x0C, 0x10, 0x14 */
} ShockRocketState;

typedef struct ShockRocketMoby {
    char pad_00[0x58];
    ShockRocketState *state; /* 0x58 */
} ShockRocketMoby;

extern void ShockBoltData_Free__FUi(unsigned int handle);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, unsigned char a, unsigned char b,
                                          unsigned char c);

void ShockRocketShot_Term__FP4Moby(ShockRocketMoby *self)
{
    ShockRocketState *state = self->state;
    unsigned int i;

    for (i = 0; i < 3; i++)
        ShockBoltData_Free__FUi(state->handle[i]);
    if (state->extra != 0)
        MOBY_DestroyMoby__FP4MobybN21(state->extra, 1, 1, 1);
}
