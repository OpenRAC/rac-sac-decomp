/* Arena3DodgeballCannon_SetFireRate__FP4Mobyf -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the time between two shots, up to 0.2 longer at random, and
 * restarts the timer of the cannon.
 */

typedef struct CannonState {
    char pad_00[0x18];
    float fireDelay;                /* 0x18 */
} CannonState;

typedef struct Moby {
    char pad_00[0x58];
    CannonState *state;             /* 0x58 */
    char pad_5C[0x14];
    float time;                     /* 0x70 */
} Moby;

extern int rand(void);

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

void Arena3DodgeballCannon_SetFireRate__FP4Mobyf(Moby *self, float delay)
{
    CannonState *state = self->state;

    state->fireDelay = delay + Random() * 0.2f;
    self->time = 0.0f;
}
