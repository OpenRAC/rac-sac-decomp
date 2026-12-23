/* ExplosiveBee_VerifyTarget__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the bee still has a valid target. A moby target is valid
 * while its low status nibble is one, a player target always is.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_171330.c.
 */

typedef struct BeeTarget {
    char pad_00[0x64];
    unsigned int flags; /* 0x64 */
} BeeTarget;

typedef struct BeeState {
    char pad_00[0x18];
    int targetType;    /* 0x18 */
    BeeTarget *target; /* 0x1C */
    char pad_20[0x34];
    int hasTarget; /* 0x54 */
} BeeState;

typedef struct Moby {
    char pad_00[0x58];
    BeeState *state; /* 0x58 */
} Moby;

int ExplosiveBee_VerifyTarget__FP4Moby(Moby *moby)
{
    BeeState *state = moby->state;

    if (state->hasTarget == 0)
        return 0;
    switch (state->targetType) {
    case 0:
        return (state->target->flags & 0xF) == 1;
    case 1:
        return 1;
    default:
        return 0;
    }
}
